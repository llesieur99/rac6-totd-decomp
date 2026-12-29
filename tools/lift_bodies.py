#!/usr/bin/env python3
"""Lift functions to C, screen them, and write the drafts, the negative
controls and the files of src/text, for the functions whose code runs
straight through, and - with `lift --branches` - for those with a few
forward branches (`ppu_branch.py`).

The steps, in the order they are run (every path below is the default):

    python tools/todo.py --tsv work/todo-disc.tsv
    python tools/lift_bodies.py lift --class toc --class ready
    python tools/lift_bodies.py drafts
    python tools/verify_bodies.py --disc-only --src work/lift/drafts \\
        --tsv work/lift/gate.tsv
    python tools/lift_bodies.py controls
    python tools/verify_bodies.py --disc-only --src work/lift/controls/slot
    python tools/verify_bodies.py --disc-only --src work/lift/controls/entries
    python tools/verify_bodies.py --disc-only --src work/lift/controls/other
    python tools/verify_bodies.py --disc-only --src work/lift/controls/test
    python tools/lift_bodies.py write

* `lift` reads the functions of the chosen classes from the list
  `tools/todo.py` writes, decodes them with the toolchain's objdump
  (`ppu_disasm.py`), lifts each one to C variants (`ppu_lift.py`), and
  screens the variants against the retail bytes (`ppu_screen.py`).  With
  `--branches`, it takes only the functions with a conditional branch,
  and lifts them with `ppu_branch.py`; with `--fields`, the functions
  without one, which `ppu_branch.py` lifts for the fields of structs they
  name, where `ppu_lift.py` casts a pointer plus an offset (a field of
  a global, or one read and written back, keeps its offset in the access
  only so - docs/GATES.md); with `--orders`, the functions with a
  conditional branch again, for the variants alone that put a run of
  stores in another order than the code's, one run at a time (the
  scheduler moves a store past a store to another field); give it a
  work directory of its
  own (`--work work/branch`), since the two steps keep the same file
  names.  The lifter tries first, for each call, the arity the callee's
  own code reads (`ppu_arity.py`), measured over the work directory's
  listing - a callee it does not hold is not measured.  The
  functions go in chunks; a chunk's result is kept, so a run that stops
  starts again where it was.  The best match of each function - the
  plainest flags, then the first variant - goes to `matches.json`.
* `drafts` sets aside what this chain does not claim, and says why: TOC
  entries that do not follow each other in a file that keeps its own TOC
  (the gate lays a file's entries from one slot; entries apart - other
  functions of the file read the ones between them first - and entries
  the code first reads in another order than the disc lays them are
  claimed with a `Slots` line, which the gate places each at); a global
  outside the writable data, except a constant object of the read-only
  data that several files name or that a variable indexes (a function's
  descriptor is written as the function, which the header's `Function`
  line places by its descriptor; a string literal is written as the
  literal, and the header's `Strings` line places the file's strings,
  whose bytes the gate compares); a string or a descriptor the code reads
  as a structure; entries of the file's own TOC (`-mminimal-toc`) beside
  entries of the TOC that do not follow each other; a function the
  package table places (its claim must name the package, which this chain
  does not measure); a callee declared hidden,
  which stands for a routine of the function's own file (docs/STATE.md,
  what is left); a function src/text already claims; a function with
  branches whose section the assembler pads (`ppu_branch.section_padding`)
  where the disc has no `nop` after it.  The others become drafts the
  gate reads, the padding in the extent of those that have it.
* the gate decides: only a draft it matches on the disc is written.
* `controls` writes the folders the gate must refuse on every file: the
  slot moved by one entry; every TOC entry's content changed - a global's
  address by four bytes, a float by one unit in the last place, a
  function's descriptor and the strings by eight bytes; for the functions without a TOC read, one
  callee or one field offset moved by four bytes; for the functions with
  branches, the relation of their first test reversed; and, for the
  functions with strings, one character of a string changed - the same
  code and the same entries, so only the comparison of the strings can
  refuse it; for a match at
  `-O1`, the same source at `-O2`; for a record copied whole, the record without its alignment; and, for an
  element of an array member, the element reached through a pointer: the
  base as a byte pointer plus the array's offset, cast to a pointer to
  the element and indexed.
  A body in C++ has the same statements in C too, in `language`: the gate
  says there whether the code shows the language, which its text states,
  and refuses nothing.
* `write` writes the files of src/text, with their header and
  explanations (`body_text.py`), and the rows of the table of
  src/README.md in `rows.md`.  It does not overwrite a file it did not
  write itself.

Everything this tool writes but the files of src/text stays in the work
directory: the decoded instructions and the drafts are derived from the
game's executable, and `work/lift/` is ignored by git.

The claims are on the disc only.  With `--pairs`, a TSV of the pairing of
the two builds (columns: package, disc, evidence), the header says where
the pairing places the function in the package, and why a match there is
not claimed.

Exit status: 0, 1 when a step finds nothing to do, 2 on a usage error.
"""
from __future__ import annotations

import argparse
import collections
import csv
import json
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import verify_bodies as vb  # noqa: E402
import body_text  # noqa: E402
import check_repository  # noqa: E402
import ppu_branch  # noqa: E402
import ppu_cxx  # noqa: E402
import ppu_language  # noqa: E402
import ppu_disasm  # noqa: E402
import ppu_handles  # noqa: E402
import ppu_lift  # noqa: E402
import ppu_near  # noqa: E402
import ppu_screen  # noqa: E402
import ppu_stubs  # noqa: E402
import ppu_tables  # noqa: E402
import todo  # noqa: E402
from ppu_elf import PpuElf, SHF_EXECINSTR  # noqa: E402

DEFAULT_WORK = os.path.join(vb.ROOT, "work", "lift")
DEFAULT_TODO = os.path.join(vb.ROOT, "work", "todo-disc.tsv")
PF_W = 2
NOP_BYTES = struct.pack(">I", ppu_lift.NOP_WORD)
SHF_WRITE = 1
SHF_ALLOC = 2
SHT_PROGBITS = 1


# ---------------------------------------------------------------- inputs
def load_elf(path: str) -> PpuElf:
    with open(path, "rb") as handle:
        return PpuElf(handle.read(), path)


def read_todo(path: str) -> list[dict]:
    with open(path, encoding="utf-8") as handle:
        return list(csv.DictReader(handle, delimiter="\t"))


def read_table(path: str = vb.TABLE) -> dict[int, tuple[int, str]]:
    """disc address -> (package address, alias) from the table of the two
    builds, for the rows that place a function on the disc."""
    out = {}
    with open(path, encoding="utf-8") as handle:
        for line in handle:
            if line.startswith("0x"):
                package, disc, alias, _role, _evidence = line.rstrip("\n").split("\t")
                if disc != "-":
                    out[int(disc, 16)] = (int(package, 16), alias)
    return out


def read_pairs(path: str | None) -> dict[int, tuple[int, str]]:
    """disc address -> (package address, evidence) from a pairing TSV."""
    out = {}
    if path:
        with open(path, encoding="utf-8") as handle:
            for line in handle:
                if line.startswith("0x"):
                    f = line.rstrip("\n").split("\t")
                    out[int(f[1], 16)] = (int(f[0], 16), f[2])
    return out


def claimed(src: str) -> set[int]:
    """The disc addresses the files of `src` claim."""
    claims, _problems = vb.read_claims(src)
    return {claim.disc for claim in claims}


def writable_data(elf: PpuElf, bases: set[int]) -> list[tuple[int, int]]:
    """Where the globals the chain names may lie: the writable segments
    that hold no TOC base, and in the segment that holds them its data
    section - the writable section aligned on more than eight bytes, the
    compiler's.  The others of that segment are the linker's and the
    loader's tables: the constructors and the destructors, the
    descriptors, the TOC, the files' own TOCs (`ppu_lift.Target`) and
    the tables of the imports."""
    out = []
    for ph in elf.program_headers():
        if ph.is_load and ph.flags & PF_W and ph.memsz:
            lo, hi = ph.vaddr, ph.vaddr + ph.memsz
            if not any(lo <= b < hi for b in bases):
                out.append((lo, hi))
                continue
            for sh in elf.sections():
                end = sh.addr + sh.size
                if (lo <= sh.addr < hi and sh.size and sh.flags & SHF_WRITE
                        and sh.addralign > 8 and not any(sh.addr <= b < end for b in bases)):
                    out.append((sh.addr, end))
    return out


def stub_sets(elf: PpuElf) -> tuple[set[int], set[int]]:
    """The stubs the linker put between the functions, and the import
    stubs; the table before the first function is not counted in."""
    first = vb.first_catalogue_address(vb.CATALOGUES["disc"])
    every = vb.stub_set(elf, first)
    imports = {a for a in every if ppu_stubs.is_import_stub(
        [int.from_bytes(elf.read_vaddr(a + 4 * k, 4), "big") for k in range(8)], 0)}
    return {a for a in every if a >= first}, imports


def first_toc_text(rows: list) -> str | None:
    return next((t for _, t in rows if "(r2)" in t and not t.startswith(("ld r2", "std r2"))),
                None)


# ---------------------------------------------------------------- lift
def cmd_lift(args: argparse.Namespace) -> int:
    if not os.path.exists(args.todo):
        print("error: no list at %s: run tools/todo.py --tsv %s first" % (args.todo, args.todo),
              file=sys.stderr)
        return 2
    elf = load_elf(args.disc)
    target = ppu_lift.Target(elf)
    target.returns_twice = set(args.returns_twice or ())
    target.compiler = args.compiler
    if target.returns_twice and not args.branches:
        print("error: --returns-twice requires --branches", file=sys.stderr)
        return 2
    rows = read_todo(args.todo)
    sizes = {int(r["address"], 16): int(r["size"]) for r in rows}
    if args.address:
        chosen = sorted(set(args.address))
        unknown = [a for a in chosen if a not in sizes]
        if unknown:
            print("error: not in the list: %s" % ", ".join("0x%X" % a for a in unknown),
                  file=sys.stderr)
            return 2
    else:
        kinds = set(args.kind or ["toc", "ready"] + ["table"] * args.branches)
        chosen = sorted(int(r["address"], 16) for r in rows if r["class"] in kinds)
    if args.limit:
        chosen = chosen[:args.limit]
    if not chosen:
        print("nothing to lift")
        return 1
    os.makedirs(args.work, exist_ok=True)
    dis_path = os.path.join(args.work, "disasm.json")
    dis = {}
    if os.path.exists(dis_path):
        with open(dis_path, encoding="utf-8") as handle:
            dis = json.load(handle)
    # and every routine they reach, which the list leaves out when a file
    # claims it: the callee's own code says how many arguments it takes
    every = todo.every_size(elf)
    wanted = {a: every[a] for a in todo.reached(elf, every, chosen)}
    wanted.update((a, sizes[a]) for a in chosen)
    missing = sorted(a for a in wanted if "%X" % a not in dis)
    if missing:
        decoded = ppu_disasm.decode(elf, [(a, wanted[a]) for a in missing], args.work,
                                    args.cell, args.docker)
        dis.update({"%X" % a: rows_ for a, rows_ in decoded.items()})
        with open(dis_path, "w", encoding="utf-8") as handle:
            json.dump(dis, handle)
        print("%d functions decoded" % len(decoded), flush=True)
    if args.branches or args.orders:
        chosen = [a for a in chosen if ppu_branch.has_branch(dis["%X" % a])]
        print("%d functions with a conditional branch" % len(chosen), flush=True)
    elif args.fields:
        chosen = [a for a in chosen if not ppu_branch.has_branch(dis["%X" % a])]
        print("%d functions without a conditional branch" % len(chosen), flush=True)
    # the arity of each routine of the listing, from its own code
    target.measure(dis)
    parts = os.path.join(args.work, "screen")
    os.makedirs(parts, exist_ok=True)
    matches, lifted_count = {}, 0
    for start in range(0, len(chosen), args.chunk):
        chunk = chosen[start:start + args.chunk]
        suffix = "".join("-rt%X" % a for a in sorted(target.returns_twice))
        path = os.path.join(parts, "%X-%d%s.json" % (chunk[0], len(chunk), suffix))
        if not os.path.exists(path):
            part = screen_chunk(chunk, dis, target, elf, sizes, args)
            with open(path, "w", encoding="utf-8") as handle:
                json.dump(part, handle, indent=1)
        with open(path, encoding="utf-8") as handle:
            part = json.load(handle)
        lifted_count += part["lifted"]
        matches.update(part["matches"])
        print("0x%X: %d functions, %d lifted, %d variants, %d match" % (
            chunk[0], len(chunk), part["lifted"], part["variants"], len(part["matches"])),
            flush=True)
    with open(os.path.join(args.work, "matches.json"), "w", encoding="utf-8") as handle:
        json.dump(matches, handle, indent=1)
    flags = collections.Counter(m["flags"] for m in matches.values())
    print("%d functions, %d lifted, %d match: %s" % (len(chosen), lifted_count, len(matches),
                                                     dict(flags)))
    return 0


def screen_chunk(chunk: list[int], dis: dict, target: ppu_lift.Target, elf: PpuElf,
                 sizes: dict[int, int], args: argparse.Namespace) -> dict:
    cands, info, lifted_count = [], {}, 0
    lifter = ppu_branch if args.branches or args.fields or args.orders else ppu_lift
    for a in chunk:
        if args.orders:
            lifted, vs = ppu_branch.lift_variants(dis.get("%X" % a, []), a, target, orders=True)
        else:
            lifted, vs = lifter.lift_variants(dis.get("%X" % a, []), a, target)
        if lifted is None or not vs:
            continue
        lifted_count += 1
        for i, (key, flags, code) in enumerate(vs):
            k = "%03d|%s" % (i, key)
            info[(a, k)] = (flags, code, lifted)
            cands.append((a, k, flags, code))
    pads = {}
    # the retail pointer to the file's own TOC, of a function that reads one
    file_tocs = {a: lifted.file_toc + ppu_lift.FILE_TOC_REACH
                 for (a, _k), (_f, _c, lifted) in info.items() if lifted.file_toc is not None}
    objects = {}

    def screened(some):
        got = ppu_screen.screen(some, elf, sizes, args.work, args.cell, args.docker, pads=pads,
                                file_tocs=file_tocs, detail=args.near) if some else {}
        if args.near:
            objects.update((k, v[1]) for k, v in got.items() if v)
            got = {k: bool(v and v[0]) for k, v in got.items()}
        return got
    result = screened(cands)
    compare_fields = {a for a in chunk if any(text.startswith("mfocrf ")
                                               for _, text in dis.get("%X" % a, []))}
    second = second_candidates(info, result, compare_fields)
    if second:
        cands += second
        result.update(screened(second))
    if args.near:
        steps = near_candidates(info, result, objects, elf, sizes, screened)
        cands += steps
        result.update(screened(steps))

    def rank(a, key):
        return (ppu_lift.ALL_FLAG_SETS.index(info[(a, key)][0]), key)
    best = {}
    for (a, key), ok in result.items():
        if ok is True and (a not in best or rank(a, key) < rank(a, best[a])):
            best[a] = key
    matches = {}
    for a, key in best.items():
        flags, code, lifted = info[(a, key)]
        matches["%X" % a] = {"key": key, "flags": flags, "code": code,
                             "toc": lifted.base, "slots": lifted.slots,
                             "padding": pads.get((a, key), 0)}
        if args.compiler != vb.MAIN_COMPILER:
            matches["%X" % a]["compiler"] = args.compiler
        if lifted.file_toc is not None:
            matches["%X" % a].update(file_toc=lifted.file_toc, file_slots=lifted.file_slots)
        if args.branches or args.fields or args.orders:
            matches["%X" % a]["branches"] = True
    return {"lifted": lifted_count, "variants": len(cands), "matches": matches}


def near_candidates(info: dict, result: dict, objects: dict, elf: PpuElf,
                    sizes: dict[int, int], screened) -> list[tuple[int, str, str, str]]:
    """For the functions none of whose variants matched, the code some
    steps away from the closest one that gives the retail code
    (`ppu_near.near`), with each set of flags; `info` is updated with
    them."""
    matched = {a for (a, _key), ok in result.items() if ok is True}
    wants, best = {}, collections.defaultdict(list)
    for (a, key), body in objects.items():
        if a not in matched:
            if a not in wants:
                wants[a] = ppu_near.shapes(elf.read_vaddr(a, sizes[a]))
            flags, code, _lifted = info[(a, key)]
            best[a].append((ppu_near.closeness(ppu_near.shapes(body[:sizes[a]]), wants[a]),
                            flags, code))

    def compare(cands):
        got = screened([(a, str(n), flags, code) for a, n, flags, code in cands])
        return {(a, int(n)): 1 if ok else min(0.9999, ppu_near.closeness(
                    ppu_near.shapes(objects[a, n][:sizes[a]]), wants[a]))
                for (a, n), ok in got.items() if (a, n) in objects}
    out = []
    for a, (steps, flags, code) in sorted(ppu_near.near(best, compare).items()):
        lifted = next(x[2] for (b, _key), x in info.items() if b == a)
        sets = [f for f in ppu_lift.ALL_FLAG_SETS if (ppu_lift.MINIMAL_TOC in f)
                == (ppu_lift.MINIMAL_TOC in flags)]
        for i, f in enumerate(sets):
            key = "%03d|near|%s" % (i, "+".join(steps))
            info[(a, key)] = (f, code, lifted)
            out.append((a, key, f, code))
    return out


def second_candidates(info: dict, result: dict, compare_fields=()) -> list[tuple[int, str, str, str]]:
    """The variants of the functions none of whose variants matched, again
    with the second flag sets: each `-O2` variant with the strict aliasing
    rule off, and with POWER4 tuning for a copied condition field.
    `info` is updated with them."""
    matched = {a for (a, _key), ok in result.items() if ok is True}
    second = []
    for (a, key), (flags, code, lifted) in list(info.items()):
        minimal = flags.endswith(" " + ppu_lift.MINIMAL_TOC)
        if minimal:
            flags = flags[:-len(ppu_lift.MINIMAL_TOC) - 1]
        if a in matched or flags not in ppu_lift.FLAG_SETS[:2]:
            continue
        options = [("a", ppu_lift.ALIASING)]
        if a in compare_fields:
            options.append(("t", ppu_lift.COMPARE_TUNE))
        if not minimal and re.search(r"\bg_[0-9A-F]{8} [+-] (?:0x[0-9a-fA-F]+|[1-9][0-9]*)\b", code):
            options.append(("s", ppu_lift.NO_SUM))
        for prefix, option in options:
            profile = flags + " " + option + (" " + ppu_lift.MINIMAL_TOC if minimal else "")
            info[(a, prefix + key)] = (profile, code, lifted)
            second.append((a, prefix + key, profile, code))
    return second


# ---------------------------------------------------------------- drafts
def literal(elf: PpuElf, address: int) -> bytes | None:
    """The text of the string literal at `address`, or None.  A literal of
    the compiler is in a read-only section, on eight bytes - its strings
    are aligned so, the room after each filled with NULs - and printable
    up to its NUL; an empty string is not taken for one (`empty_string`).
    A constant on four bytes can follow a string of four characters or
    more: the NULs then go up to it."""
    if address % 8:
        return None
    section = next((s for s in elf.sections()
                    if s.addr <= address < s.addr + s.size), None)
    if (section is None or section.type != SHT_PROGBITS or section.flags & SHF_WRITE
            or not section.flags & SHF_ALLOC):
        return None
    data = elf.read_vaddr(address, min(section.addr + section.size - address, 4096))
    end = data.find(b"\0")
    if end < 1 or not all(32 <= c < 127 or c in (9, 10) for c in data[:end]):
        return None
    if data[end:end + 8 - end % 8].strip(b"\0") and (
            end < 4 or data[end:end + 4 - end % 4].strip(b"\0")):
        return None
    return data[:end]


def empty_string(elf: PpuElf, address: int, code: str) -> bool:
    """Whether the object at `address`, which `code` names, is the empty
    string: eight NULs on eight bytes of the read-only data, a string
    literal right after them, and code that hands the address on and
    never reads the object."""
    if address % 8 or read_only(elf, address, 8) is None:
        return False
    uses = re.findall(r"(\(unsigned int\)|.?)\bg_%08X\b(?!\[\];)\s*(.?)" % address,
                      body_text.outside_literals(code))
    return (elf.read_vaddr(address, 8) == bytes(8) and literal(elf, address + 8) is not None
            and bool(uses) and all(before in ("(", " ", "(unsigned int)") and after in (",", ")", ";")
                              for before, after in uses))


def read_only(elf: PpuElf, address: int, width: int = 1):
    """The section of the read-only data that holds `width` bytes at
    `address`, or None."""
    return next((sh for sh in elf.sections()
                 if sh.type == SHT_PROGBITS and sh.flags & SHF_ALLOC
                 and not sh.flags & (SHF_WRITE | SHF_EXECINSTR)
                 and sh.addr <= address and address + width <= sh.addr + sh.size), None)


def toc_words(elf: PpuElf, bases: set[int]) -> collections.Counter:
    """How many entries of the TOC hold each word.  The compiler writes
    one entry for a name in a file: an address in several entries is an
    object several files name."""
    out: collections.Counter = collections.Counter()
    for sh in elf.sections():
        if sh.size and any(sh.addr <= b < sh.addr + sh.size for b in bases):
            data = elf.read_vaddr(sh.addr, sh.size & ~3)
            out.update(struct.unpack(">%dI" % (len(data) // 4), data))
    return out


def constant_object(elf: PpuElf, address: int, code: str, held: collections.Counter) -> str | None:
    """Why the object at `address` of the read-only data is one the
    source names, or None.  "shared": several entries of the TOC hold its
    address, so that several files name it, and it is an external one.
    "table": the code adds a variable to its address.  A constant one
    file alone names and reads whole can be the value the source gives
    a structure, which has no name."""
    if read_only(elf, address) is None:
        return None
    if held[address] > 1:
        return "shared"
    symbol = "g_%08X" % address
    uses = [line for line in body_text.outside_literals(code).split("\n")
            if re.search(r"\b%s\b" % symbol, line) and not line.startswith("extern ")]
    value = r"\b[a-z]+\d+\b"
    if uses and all(re.search(r"\b%s\.a\[[^\]]*%s" % (symbol, value), line)
                    or re.search(r"%s[^;,]*\) \+ %s\b" % (value, symbol), line) for line in uses):
        return "table"
    return None


def function_at(elf: PpuElf, bases: set[int], address: int) -> int | None:
    """The code of the function whose descriptor is at `address`, or None:
    a descriptor is the code's address, then a TOC base."""
    try:
        words = elf.read_vaddr(address, 8)
    except Exception:  # noqa: BLE001 - an address outside the image
        return None
    code, base = int.from_bytes(words[:4], "big"), int.from_bytes(words[4:], "big")
    return code if base in bases and elf.segment_for(code) is not None else None


def with_functions(code: str, functions: dict[int, int]) -> str | None:
    """The code with each global that is a function's descriptor written as
    the function, declared unless the code calls it; None when the code
    reads one as a structure or reaches into it: then the entry is not a
    function's address."""
    for g, fn in functions.items():
        decl = "extern char g_%08X[];\n" % g
        if decl not in code or re.search(r"\bg_%08X\s*(?:[-+\[]|->)" % g,
                                         code.replace(decl, "")):
            return None
        called = re.search(r"^extern [^\n]*\{callee:%X\}\(" % fn, code, re.M)
        code = code.replace(decl, "" if called else "extern void {callee:%X}(void);\n" % fn)
        code = re.sub(r"\bg_%08X\b" % g, "{callee:%X}" % fn, code)
    return code


def c_string(text: bytes) -> str:
    """A string literal of C for `text`."""
    escapes = {34: '\\"', 92: "\\\\", 10: "\\n", 9: "\\t"}
    return '"' + "".join(escapes.get(c, chr(c)) for c in text) + '"'


def with_literals(code: str, literals: dict[int, bytes]) -> str | None:
    """The code with each global that is a string literal written as the
    literal; None when the code reads one as a structure."""
    replacements = {}
    for g, text in literals.items():
        symbol = "g_%08X" % g
        decl = "extern char %s[];\n" % symbol
        if decl not in code:
            return None
        code = code.replace(decl, "")
        replacements[symbol] = text
    # A TOC entry can point at the first string in a pool. Its literal
    # does not hold later strings. Keep the original spelling inside quotes.
    parts, start = [], 0
    syntax = body_text.outside_literals(code)
    for match in re.finditer(r"\bg_[0-9A-F]{8}\b", syntax):
        text = replacements.get(match[0])
        if text is None:
            continue
        after = syntax[match.end():]
        arithmetic = re.match(r"\s*([+-])\s*", after)
        if arithmetic:
            amount = re.match(r"(0[xX][0-9a-fA-F]+|0|[1-9][0-9]*)\b", after[arithmetic.end():])
            if amount is None or not 0 <= int(arithmetic[1] + amount[1], 0) <= len(text):
                return None
        parts.extend((code[start:match.start()], c_string(text)))
        start = match.end()
    parts.append(code[start:])
    return "".join(parts)


def draft_text(name: str, a: int, size: int, m: dict, callee_names: list[tuple[str, int]],
               globs: list[int], code: str, strings: int | None = None,
               functions: list[tuple[str, int, int]] = ()) -> str:
    lines = ["/*"] + ([" * Symbol   : `%s`" % name] if m.get("cplusplus") else [])
    lines += [" * Address  : 0x%08X" % a,
             " * Extent   : 0x%08X .. 0x%08X (%d bytes, %d instructions)"
             % (a, a + size, size, size // 4)]
    slots = sorted(m["slots"])
    if body_text.apart(m):
        lines += [" * TOC      : 0x%08X (disc)" % m["toc"]]
        listed = body_text.slot_list(slots, len(" * Slots    : "))
        lines += [" * Slots    : " + listed[0]] + listed[1:]
        lines[-1] += " (disc)"
    elif m["slots"]:
        lines += [" * TOC      : 0x%08X (disc)" % m["toc"],
                  " * Slot     : 0x%08X (disc)" % m["slots"][0]]
    for alias, x in callee_names:
        lines.append(" * Callee   : `%s`, at 0x%08X (disc)" % (alias, x))
    for g in globs:
        lines.append(" * Global   : `g_%08X`, at 0x%08X (disc)" % (g, g))
    for name, fn, desc in functions:
        lines.append(" * Function : `%s`, at 0x%08X (disc), its descriptor at 0x%08X"
                     % (name, fn, desc))
    if strings is not None:
        lines.append(" * Strings  : 0x%08X (disc)" % strings)
    if m.get("file_toc") is not None:
        lines.append(" * File TOC : 0x%08X (disc)" % m["file_toc"])
        if body_text.laid(m):
            listed = body_text.slot_list(sorted(e for e, _k in m["file_slots"]),
                                         len(" * File slots : "))
            lines += [" * File slots : " + listed[0]] + listed[1:]
            lines[-1] += " (disc)"
    if m.get("compiler", vb.MAIN_COMPILER) != vb.MAIN_COMPILER:
        lines += body_text.compiler_lines(m["compiler"])
    lines += body_text.flag_lines(m) + [" */", ""]
    return "\n".join(lines) + "\n" + code


def clear(folder: str) -> None:
    """Empty a folder of the drafts this tool wrote there before."""
    os.makedirs(folder, exist_ok=True)
    for name in os.listdir(folder):
        if vb.is_source(name):
            os.remove(os.path.join(folder, name))


def padding(m: dict, rows: list, address: int, size: int, elf) -> int | None:
    """The padding of the function's section that its extent takes in: the
    `nop`s the assembler adds - as the screen measured them in the object
    it compiled, or as `ppu_branch.section_padding` foresees them -, or
    None when the disc does not have them after the function."""
    if "padding" in m:
        pad = m["padding"]
    elif not m.get("branches"):
        return 0
    else:
        pad = ppu_branch.section_padding(rows, address, m["flags"])
    if pad and elf.read_vaddr(address + size, pad) != NOP_BYTES * (pad // 4):
        return None
    return pad


def names_a_machine(text: str) -> bool:
    """Whether a string literal holds a path the repository does not take:
    a source file of the game's own build tree is not one."""
    return bool(check_repository.personal_path('"%s"' % text, check_repository.BODIES))


def readonly_indexed_table(match, rows, address, target, elf):
    """Identify an indexed read from an allocated, non-executable constant
    array. Only the observed element type and address are claimed."""
    if not match["key"].endswith("|indexed-table"):
        return None
    try:
        candidate = ppu_lift.indexed_table(ppu_lift.lift(rows, address, target))
    except (ppu_lift.Unknown, ValueError, KeyError, IndexError):
        return None
    if candidate is None:
        return None
    g, width, code = candidate
    if g is None or code != match["code"]:
        return None
    return g if read_only(elf, g, width) is not None else None


def cmd_drafts(args: argparse.Namespace) -> int:
    with open(os.path.join(args.work, "matches.json"), encoding="utf-8") as handle:
        matches = json.load(handle)
    with open(os.path.join(args.work, "disasm.json"), encoding="utf-8") as handle:
        dis = json.load(handle)
    elf = load_elf(args.disc)
    target = ppu_lift.Target(elf)
    sizes = {int(r["address"], 16): int(r["size"]) for r in read_todo(args.todo)}
    bases = set(target.bases.values())
    writable = writable_data(elf, bases)
    held = toc_words(elf, bases)
    table = read_table()
    pairs = read_pairs(args.pairs)
    taken = set() if args.include_claimed else claimed(args.src)
    in_c, held_first = set(), set()
    for path, found in ((args.in_c, in_c), (args.held, held_first)):
        if path:
            with open(path, encoding="utf-8") as handle:
                found.update(int(x, 16) for x in json.load(handle))

    def alias(a):
        t = table.get(a)
        return t[1] if t and t[1] != "-" else "sub_%X" % a

    keep, why = {}, collections.Counter()
    for k, m in sorted(matches.items(), key=lambda kv: int(kv[0], 16)):
        a = int(k, 16)
        globs = {int(g, 16) for g in re.findall(r"\bg_([0-9A-F]{8})\b", m["code"])}
        functions = {g: function_at(elf, bases, g) for g in globs}
        functions = {g: f for g, f in functions.items() if f is not None}
        if functions:
            code = with_functions(m["code"], functions)
            if code is None:
                why["a function's descriptor read as a structure"] += 1
                continue
            m = dict(m, code=code, functions={"%X" % g: f for g, f in functions.items()})
            globs -= set(functions)
        readonly = readonly_indexed_table(m, dis[k], a, target, elf)
        texts = {g: literal(elf, g) for g in globs if g != readonly}
        texts = {g: t for g, t in texts.items() if t is not None}
        texts.update((g, b"") for g in globs - set(texts) if empty_string(elf, g, m["code"]))
        if texts:
            code = with_literals(m["code"], texts)
            if code is None:
                why["a reference outside a single string literal"] += 1
                continue
            m = dict(m, code=code, literals={"%X" % g: t.decode() for g, t in texts.items()})
            globs -= set(texts)
        constants = {g: constant_object(elf, g, m["code"], held) for g in sorted(globs)
                     if g != readonly}
        constants = {g: held[g] if how == "shared" else 0
                     for g, how in constants.items() if how is not None}
        if ppu_handles.is_cplusplus(m["code"]):
            code = ppu_handles.source(m["code"])
            if code is None:
                why["a statement not read as C++"] += 1
                continue
            m = dict(m, plain=m["code"].removeprefix(ppu_cxx.MARK), code=code, cplusplus=True,
                     language="code")
        elif ppu_language.is_cplusplus(a) and a not in in_c:
            # a file of the game's, in its language where the statements are read
            code = ppu_cxx.cplusplus(m["code"])
            if code is not None:
                m = dict(m, plain=m["code"], code=code, cplusplus=True, language="file")
                if a not in held_first:
                    m = dict(m, code=ppu_cxx.conditions(code), joined=ppu_cxx.joined(code))
        elif ppu_language.is_cplusplus(a):
            m = dict(m, language="c")
        # the slots in the order the code first reads them: in another order
        # than the disc lays them, each entry is placed at its own too
        m = dict(m, reordered=m["slots"] != sorted(m["slots"]))
        apart = body_text.apart(m)
        if apart and m.get("file_toc") is not None:
            why["TOC entries that do not follow each other, with a file's own TOC"] += 1
        elif any(names_a_machine(t) for t in m.get("literals", {}).values()):
            # the repository's text takes no path of one machine
            why["a string that names a path of one machine"] += 1
        elif a in taken:
            why["already claimed"] += 1
        elif any(g != readonly and g not in constants
                 and not any(lo <= g < hi for lo, hi in writable) for g in globs):
            why["an address outside the writable data segment"] += 1
        elif a in table:
            why["a function the package table places"] += 1
        elif ppu_lift.HIDDEN in m["code"]:
            why["a callee of its own file"] += 1
        elif padding(m, dis["%X" % a], a, sizes[a], elf) is None:
            why["a section padding the disc does not have"] += 1
        else:
            # the entries in the order the TOC lays them
            keep[a] = dict(m, slots=sorted(m["slots"]), readonly=readonly, constants=constants)
    out = os.path.join(args.work, "drafts")
    clear(out)
    meta = {}
    for a, m in keep.items():
        name = alias(a)
        cs = ppu_lift.callees(m["code"])
        # a function whose address the code takes and does not call is no callee
        taken = set(m.get("functions", {}).values())
        cs = [x for x in cs if x not in taken or m["code"].count("{callee:%X}(" % x) > 1]

        def named(code):
            return re.sub(r"\{callee:([0-9A-F]+)\}", lambda x: alias(int(x.group(1), 16)),
                          code.replace("{fn}", name))
        code = named(m["code"])
        globs = sorted({int(g, 16) for g in re.findall(r"\bg_([0-9A-F]{8})\b", code)})
        callee_names = [(alias(x), x) for x in cs]
        pad = padding(m, dis["%X" % a], a, sizes[a], elf)
        literals = {int(g, 16): t for g, t in m.get("literals", {}).items()}
        # with entries apart, each string is placed at the address its entry holds
        strings = min(literals) if literals and not body_text.apart(m) and \
            not body_text.laid(m) else None
        functions = sorted((alias(f), f, int(g, 16)) for g, f in m.get("functions", {}).items())
        with open(os.path.join(out, body_text.file_name(name, m)), "w", encoding="utf-8",
                  newline="\n") as handle:
            handle.write(draft_text(name, a, sizes[a] + pad, m, callee_names, globs, code,
                                    strings, functions))
        rows = dis["%X" % a]
        kinds = sorted({"KF" if t.startswith("lfs") else "KD" if t.startswith("lfd") else "G"
                        for _, t in rows if "(r2)" in t and t.startswith(("lfs", "lfd", "lwz"))})
        if m.get("file_toc") is not None:
            # the TOC entry is the pointer to the file's own TOC
            kinds = sorted({k for _e, k in m["file_slots"]})
        paired = pairs.get(a)
        meta[name] = dict(disc=a, size=sizes[a] + pad, padding=pad, paired=paired[0] if paired else None,
                          pair=paired[1] if paired else None, kinds=kinds,
                          callees=callee_names, globals=globs, toc=m["toc"], slots=m["slots"],
                          reordered=m["reordered"],
                          strings=strings, literals={"%X" % g: t for g, t in literals.items()},
                          functions=functions, file_toc=m.get("file_toc"),
                          file_slots=m.get("file_slots", []),
                          flags=m["flags"], key=m["key"], code=code, readonly=m.get("readonly"),
                          constants={"%X" % g: n for g, n in m.get("constants", {}).items()},
                          branches=m.get("branches", False),
                          cplusplus=m.get("cplusplus", False),
                          plain=named(m["plain"]) if m.get("cplusplus") else None,
                          joined=m.get("joined", ""),
                          language=m.get("language"),
                          compiler=m.get("compiler", vb.MAIN_COMPILER))
    with open(os.path.join(args.work, "drafts.json"), "w", encoding="utf-8") as handle:
        json.dump(meta, handle, indent=1)
    print("%d drafts in %s; set aside: %s" % (len(meta), out, dict(why) or "none"))
    print("next: python tools/verify_bodies.py --disc-only --src %s --tsv %s"
          % (out, os.path.join(args.work, "gate.tsv")))
    return 0 if meta else 1


# ---------------------------------------------------------------- controls
def ulp(match) -> str:
    bits = struct.unpack(">I", struct.pack(">f", float(match.group(1))))[0] + 1
    return "%.9gf" % struct.unpack(">f", struct.pack(">I", bits))[0]


FLOAT_LITERAL = re.compile(r"(?<![\w.])(-?\d+(?:\.\d*(?:e[+-]?\d+)?|e[+-]?\d+))f\b")


REVERSED = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}
FIRST_TEST = re.compile(r"^(\s*(?:if|while|\} while|for) \(.*?) (==|!=|<=|>=|<|>) ", re.M)


# Consume an entire escape before looking for a plain byte to change.
STRING_CHARACTER = re.compile(r"\\(?:x[0-9a-fA-F]+|[0-7]{1,3}|u[0-9a-fA-F]{4}|U[0-9a-fA-F]{8}|.)|[A-Za-z0-9]")


def changed_string(code: str) -> str:
    for literal in body_text.QUOTED_TOKEN.finditer(code):
        if not literal[0].startswith('"'):
            continue
        plain = [m for m in STRING_CHARACTER.finditer(literal[0][1:-1]) if len(m[0]) == 1]
        if plain:
            pos = literal.start() + 1 + plain[-1].start()
            return code[:pos] + chr(ord(code[pos]) ^ 1) + code[pos + 1:]
    empty = next((m for m in body_text.QUOTED_TOKEN.finditer(code) if m[0] == '""'), None)
    return code if empty is None else code[:empty.start()] + '" "' + code[empty.end():]


STRUCT_DEFINITION = re.compile(r"^struct (\S+) \{\n(.*?)^\};", re.M | re.S)
STRUCT_OBJECT = re.compile(r"^extern struct (\S+) (g_[0-9A-F]{8});$", re.M)


def members(code: str) -> dict[str, dict[str, tuple[int, str]]]:
    """struct -> member -> (offset, type) of the structs the lifter writes
    for the arrays: padding, then the array `a` or the struct `s`."""
    out = {}
    for m in STRUCT_DEFINITION.finditer(code):
        at, fields = 0, {}
        for line in m.group(2).splitlines():
            line = line.strip().rstrip(";")
            pad = re.fullmatch(r"char pad_\w+\[0x([0-9a-fA-F]+)\]", line)
            if pad:
                at += int(pad.group(1), 16)
                continue
            field = re.fullmatch(r"(.*?)\s*\b(\w+)(\[1\])?", line)
            if field:
                fields[field.group(2)] = (at, field.group(1))
        out[m.group(1)] = fields
    return out


def closing(code: str, at: int) -> int:
    """The index of the bracket that closes the one at `at`."""
    pairs = {"(": ")", "[": "]"}
    stack = []
    for i in range(at, len(code)):
        if code[i] in pairs:
            stack.append(pairs[code[i]])
        elif stack and code[i] == stack[-1]:
            stack.pop()
            if not stack:
                return i
    raise ValueError("unbalanced")


def as_pointer_index(code: str) -> str:
    """The code with each element of an array member reached through a
    pointer instead: the base as a byte pointer plus the array's offset,
    cast to a pointer to the element and indexed - a pointer plus an
    integer, which GCC sums on 32 bits and extends again
    (docs/COMPILER.md, an element of an array member).  The code as it is
    when an access is not one the lifter writes."""
    layout = members(code)
    objects = {sym: name for name, sym in STRUCT_OBJECT.findall(code)}
    access = re.compile(r"\(\(struct (\S+) \*\)|\b(g_[0-9A-F]{8})\.(?=(?:s\.)?a\[)")
    out, at = [], 0
    for m in access.finditer(code):
        if m.start() < at:
            continue
        if m.group(1):
            name = m.group(1)
            group_end = closing(code, m.start())
            base = "(char *)%s" % code[m.end():group_end]
            rest = group_end + 1
            if not code.startswith("->", rest):
                continue
            rest += 2
        else:
            name = objects.get(m.group(2))
            base = "(char *)&%s" % m.group(2)
            rest = m.end()
        fields = layout.get(name)
        if not fields:
            continue
        offset = 0
        if code.startswith("s.a[", rest) and "s" in fields:
            outer_at, inner = fields["s"]
            inner_fields = layout.get(inner.replace("struct ", "", 1))
            if not inner_fields or "a" not in inner_fields:
                continue
            offset, element = outer_at + inner_fields["a"][0], inner_fields["a"][1]
            rest += 2
        elif code.startswith("a[", rest) and "a" in fields:
            offset, element = fields["a"]
        else:
            continue
        index_end = closing(code, rest + 1)
        index = code[rest + 2:index_end]
        address = "(%s + 0x%x)" % (base, offset) if offset else base
        out.append(code[at:m.start()] + "((%s *)%s)[%s]" % (element, address, index))
        at = index_end + 1
    return "".join(out) + code[at:]


def as_c(text: str) -> str | None:
    """A C++ draft as the C file of the same statements; None when it holds
    a class C does not have, or a constructor."""
    head, sep, code = text.partition("*/")
    if re.search(r"~\w+\(\) \{\}|^ +\w+\([^;{]*\)\s*: [^;{]*\{\}$", code, re.M):
        return None
    dropped = "-fno-exceptions"
    if len(re.findall(r"^ \* Symbol   : ", head, re.M)) == 1:
        # one function: its file names no symbol, nor a section, in C
        head = re.sub(r"^ \* Symbol   : [^\n]*\n", "", head, flags=re.M)
        dropped = "(?:-fno-exceptions|-ffunction-sections)"
    head = re.sub(r" %s(?= |$)" % dropped, "", head, flags=re.M)
    code = re.sub(r'^extern "C" \{\n(.*?)^\}\n', r"\1", code, flags=re.M | re.S)
    code = re.sub(r'^extern "C" ', "", code, flags=re.M)
    return head + sep + re.sub(r"\bbool\b", "_Bool", code)


def read_as_c(path: str) -> str | None:
    """A file of src/text, a C++ one as the C of the same statements; None
    when it holds what C does not have."""
    with open(path, encoding="utf-8") as handle:
        text = handle.read()
    if not path.endswith(".cpp"):
        return text
    if re.search(r"\b(?:class|virtual|operator|template|this)\b|::|_Z", text.partition("*/")[2]):
        return None
    return as_c(text)


def controls_of(text: str) -> dict[str, str]:
    """The negative controls of one draft, by folder."""
    head, sep, code = text.partition("*/")
    out = {}
    reversed_code = FIRST_TEST.sub(lambda m: "%s %s " % (m.group(1), REVERSED[m.group(2)]),
                                   code, count=1)
    if reversed_code != code:
        out["test"] = head + sep + reversed_code
    if "_ivec4 {" in code or re.search(r"^extern struct \w+_vec[34] ", code, re.M):
        # a record copied whole, or returned by a callee: without its
        # alignment it is no 128-bit value, and the slot no 16 bytes
        out["record"] = head + sep + code.replace("} __attribute__((aligned(16)));", "};")
    if re.search(r"^struct \{fn\}_a\d+ \{$|^struct \w+_a\d+ \{$", code, re.M):
        # an element of an array member: through a pointer plus an integer
        pointer = as_pointer_index(code)
        if pointer != code:
            out["index"] = head + sep + pointer
    if " * Slot     :" in head or " * Slots    :" in head:
        out["slot"] = re.sub(r"(\* Slot     : 0x)([0-9A-F]+)",
                             lambda m: m.group(1) + "%08X" % (int(m.group(2), 16) + 4), head) \
            + sep + code
        listed = vb.TOC_SLOTS.search(head)
        if listed:
            moved = re.sub(r"0x([0-9A-F]+)", lambda m: "0x%08X" % (int(m.group(1), 16) + 4),
                           listed.group(1))
            out["slot"] = head[:listed.start(1)] + moved + head[listed.end(1):] + sep + code
        listed = vb.FILE_SLOTS.search(head)
        if listed:
            # the entries of the file's own TOC, each four bytes further
            moved = re.sub(r"0x([0-9A-F]+)", lambda m: "0x%08X" % (int(m.group(1), 16) + 4),
                           listed.group(1))
            out["own"] = head[:listed.start(1)] + moved + head[listed.end(1):] + sep + code
        b_head = re.sub(r"(\* Global   : `g_[0-9A-F]+`, at 0x)([0-9A-F]+)",
                        lambda m: m.group(1) + "%08X" % (int(m.group(2), 16) + 4), head)
        b_head = re.sub(r"(its descriptor at 0x)([0-9A-F]+)",
                        lambda m: m.group(1) + "%08X" % (int(m.group(2), 16) + 8), b_head)
        b_head = re.sub(r"(\* Strings  : 0x)([0-9A-F]+)",
                        lambda m: m.group(1) + "%08X" % (int(m.group(2), 16) + 8), b_head)
        b_head = re.sub(r"(\* File TOC : 0x)([0-9A-F]+)",
                        lambda m: m.group(1) + "%08X" % (int(m.group(2), 16) + 8), b_head)
        b_code = FLOAT_LITERAL.sub(ulp, code)
        if b_head != head or b_code != code:
            out["entries"] = b_head + sep + b_code
    else:
        c_head = re.sub(r"(\* Callee   : `\w+`, at 0x)([0-9A-F]+)",
                        lambda m: m.group(1) + "%08X" % (int(m.group(2), 16) + 4), head, count=1)
        c_code = code
        if c_head == head:
            c_code = re.sub(r"\+ 0x([0-9a-fA-F]+)\)",
                            lambda m: "+ %#x)" % (int(m.group(1), 16) + 4), code, count=1)
        if c_head == head and c_code == code:
            # a structure's first field four bytes further
            c_code = re.sub(r"(char pad_\w+\[0x)([0-9a-fA-F]+)\]",
                            lambda m: m.group(1) + "%x]" % (int(m.group(2), 16) + 4), code,
                            count=1)
        if c_head != head or c_code != code:
            out["other"] = c_head + sep + c_code
    indexed = re.sub(r"(return (?:g_[0-9A-F]{8}|p\d+(?:->table)?)\[p\d+)\];", r"\1 + 1];", code, count=1)
    if indexed != code:
        out["other"] = head + sep + indexed
    if '"' in code and re.search(r"^ \* (?:Strings|Slots|File slots)\s*:", head, re.M):
        # the same entries, the same code: only the bytes of a string differ
        changed = changed_string(code)
        if changed != code:
            out["strings"] = head + sep + changed
    for flag, folder in ((ppu_lift.COMPARE_TUNE, "tune"), (ppu_lift.NO_SUM, "nosum")):
        without = re.sub(r"^( \* Flags    : [^\n]*?) " + re.escape(flag) + r"(?= |$)",
                         r"\1", head, count=1, flags=re.M)
        if without != head:
            out[folder] = without + sep + code
    at_o2 = re.sub(r"^( \* Flags    : -O)1 ", r"\g<1>2 ", head, count=1, flags=re.M)
    if at_o2 != head:
        # the level is the file's: the same source at -O2 is refused
        out["level"] = at_o2 + sep + code
    named = vb.COMPILER.search(head)
    if named and named.group(1) != vb.MAIN_COMPILER:
        # the second compiler is claimed for what the first does not write
        out["compiler"] = head[:named.start(1)] + vb.MAIN_COMPILER + head[named.end(1):] \
            + sep + code
    return out


def cmd_controls(args: argparse.Namespace) -> int:
    src = os.path.join(args.work, "drafts")
    counts = {"slot": 0, "entries": 0, "other": 0, "test": 0, "strings": 0, "level": 0, "tune": 0,
              "nosum": 0, "record": 0, "index": 0, "compiler": 0, "own": 0, "language": 0}
    for folder in counts:
        clear(os.path.join(args.work, "controls", folder))
    without = []
    for name in sorted(os.listdir(src)):
        if not vb.is_source(name):
            continue
        with open(os.path.join(src, name), encoding="utf-8") as handle:
            text = handle.read()
        found = controls_of(text)
        plain = as_c(text) if name.endswith(".cpp") else None
        if plain is not None:
            # the same statements compiled as C
            with open(os.path.join(args.work, "controls", "language", name[:-4] + ".c"), "w",
                      encoding="utf-8", newline="\n") as handle:
                handle.write(plain)
            counts["language"] += 1
        if not found:
            without.append(name)
        for folder, text in found.items():
            with open(os.path.join(args.work, "controls", folder, name), "w",
                      encoding="utf-8", newline="\n") as handle:
                handle.write(text)
            counts[folder] += 1
    print("controls: %s; without a control: %s" % (counts, without or "none"))
    print("each must fail on every file: python tools/verify_bodies.py --disc-only --src %s"
          % os.path.join(args.work, "controls", "<folder>"))
    if counts["language"]:
        print("but language, which only says what `write` writes of it: with --tsv %s"
              % os.path.join(args.work, "controls", "language.tsv"))
    return 0


# ---------------------------------------------------------------- write
def cmd_write(args: argparse.Namespace) -> int:
    with open(os.path.join(args.work, "drafts.json"), encoding="utf-8") as handle:
        meta = json.load(handle)
    with open(os.path.join(args.work, "disasm.json"), encoding="utf-8") as handle:
        dis = json.load(handle)
    gate_path = args.gate or os.path.join(args.work, "gate.tsv")
    with open(gate_path, encoding="utf-8") as handle:
        gate = {os.path.splitext(r["file"])[0]: r for r in csv.DictReader(handle, delimiter="\t")}
    same_in_c = set()
    in_c_path = os.path.join(args.work, "controls", "language.tsv")
    if os.path.exists(in_c_path):
        with open(in_c_path, encoding="utf-8") as handle:
            same_in_c = {os.path.splitext(r["file"])[0] for r in csv.DictReader(handle, delimiter="\t")
                         if r["disc_result"].startswith("match")}
    elif any(m.get("cplusplus") for m in meta.values()):
        print("error: %s is not there: the gate of controls/language says whether C gives the "
              "same bytes" % in_c_path, file=sys.stderr)
        return 2
    elf = load_elf(args.disc)
    target = ppu_lift.Target(elf)
    target.measure(dis)
    stubs, imports = stub_sets(elf)
    ctx = body_text.Context(stubs, imports, len(set(target.bases.values())), target.arity,
                            target.returns)
    mine_path = os.path.join(args.work, "written.json")
    mine = set()
    if os.path.exists(mine_path):
        with open(mine_path, encoding="utf-8") as handle:
            mine = set(json.load(handle))
    files, left = [], []
    for name in sorted(meta, key=lambda n: meta[n]["disc"]):
        if not gate.get(name, {}).get("disc_result", "").startswith("match"):
            continue
        listing = dis["%X" % meta[name]["disc"]]
        m = dict(meta[name], tables=ppu_tables.count(listing))
        if m.get("cplusplus") and name in same_in_c:
            m["language"] = "file"
        elif m.get("language") == "file":
            m["language"] = "other"
        if m.get("branches"):
            lifted = ppu_branch.function(listing, m["disc"], target)
        else:
            lifted = ppu_lift.lift(listing, m["disc"], target)
        try:
            text, title = body_text.body_file(name, m, lifted, first_toc_text(listing), ctx)
        except ValueError:
            left.append(name)           # a line the text cannot fold within 79 columns
            continue
        files.append((name, m, text, title))
    if left:
        print("set aside, a line over 79 columns: %s" % ", ".join(left))
    if not files:
        print("the gate matched none of the drafts in %s" % gate_path)
        return 1
    if args.dry:
        for _name, _m, text, _title in files[:3]:
            print(text)
        print("%d checked" % len(files))
        return 0
    taken = [n for n, *_ in files if n not in mine and any(
        os.path.exists(os.path.join(args.src, n + suffix)) for suffix in vb.SOURCE_SUFFIXES)]
    if taken:
        print("error: %d files exist in %s, and this tool did not write them: %s"
              % (len(taken), args.src, ", ".join(taken[:5])), file=sys.stderr)
        return 2
    rows = []
    for name, m, text, title in files:
        file = body_text.file_name(name, m)
        with open(os.path.join(args.src, file), "w", encoding="utf-8", newline="\n") as handle:
            handle.write(text)
        rows.append("| [`text/%s`](text/%s) | %s | `0x%X` | - | %d | **byte-exact on the disc** |"
                    % (file, file, body_text.kind_of(title), m["disc"], m["size"]))
    with open(mine_path, "w", encoding="utf-8") as handle:
        json.dump(sorted(mine | {n for n, *_ in files}), handle, indent=0)
    with open(os.path.join(args.work, "rows.md"), "w", encoding="utf-8", newline="\n") as handle:
        handle.write("\n".join(rows) + "\n")
    print("%d written; the rows of src/README.md are in %s"
          % (len(files), os.path.join(args.work, "rows.md")))
    return 0


# ---------------------------------------------------------------- main
def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    common = argparse.ArgumentParser(add_help=False)
    common.add_argument("--work", default=DEFAULT_WORK, help="the work directory")
    common.add_argument("--todo", default=DEFAULT_TODO, help="the list tools/todo.py writes")
    common.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    common.add_argument("--src", default=vb.SRC, help="the directory of the accepted sources")
    steps = parser.add_subparsers(dest="step", required=True)
    lift = steps.add_parser("lift", parents=[common], help="decode, lift and screen")
    lift.add_argument("--class", dest="kind", action="append", choices=("toc", "ready", "table"),
                      help="a class of the list (default: toc and ready, and with --branches "
                      "table, the functions with a jump table)")
    lift.add_argument("--address", action="append", type=lambda s: int(s, 16),
                      help="a function to lift, instead of the classes")
    lift.add_argument("--returns-twice", action="append", type=lambda s: int(s, 16),
                      help="verified returns-twice callee or stub in hex (with --branches)")
    lift.add_argument("--limit", type=int, default=0, help="lift the first N only")
    lift.add_argument("--branches", action="store_true",
                      help="the functions with a conditional branch, with ppu_branch.py")
    lift.add_argument("--fields", action="store_true",
                      help="the functions without one, with ppu_branch.py, for the fields "
                      "they name")
    lift.add_argument("--orders", action="store_true",
                      help="the functions with one, with ppu_branch.py, for the orders of "
                      "their stores alone")
    lift.add_argument("--near", action="store_true",
                      help="for the functions none of whose variants matches, the closest one "
                      "written another way, a step at a time (ppu_near.py)")
    lift.add_argument("--chunk", type=int, default=300, help="functions screened at once")
    lift.add_argument("--cell", default=os.environ.get("RAC6_CELL"))
    lift.add_argument("--compiler", choices=tuple(vb.ROOTS), default=vb.MAIN_COMPILER,
                      help="the version of the compiler --cell holds (docs/COMPILER.md, the "
                      "second compiler)")
    lift.add_argument("--docker", default=os.environ.get("RAC6_DOCKER_IMAGE"))
    drafts = steps.add_parser("drafts", parents=[common], help="filter the matches, write drafts")
    drafts.add_argument("--pairs", help="the pairing of the two builds (package, disc, evidence)")
    drafts.add_argument("--include-claimed", action="store_true",
                        help="keep the functions src/text claims already (to write them again)")
    drafts.add_argument("--in-c", help="a JSON list of addresses to write in C, for what the "
                        "gate refuses in C++ (docs/COMPILER.md, the language of the game's files)")
    drafts.add_argument("--held", help="a JSON list of addresses whose joined tests stay in a "
                        "`bool` before the `if`, for what the gate refuses with the tests in "
                        "the `if` (docs/COMPILER.md, a test and a call as one truth value)")
    steps.add_parser("controls", parents=[common], help="write the negative controls")
    write = steps.add_parser("write", parents=[common], help="write the files of src/text")
    write.add_argument("--gate", help="the gate's TSV for the drafts (default: WORK/gate.tsv)")
    write.add_argument("--dry", action="store_true", help="print three files, write nothing")
    args = parser.parse_args(argv)
    if args.step == "lift" and not args.cell:
        print("error: --cell (or RAC6_CELL) names the compiler's root", file=sys.stderr)
        return 2
    return {"lift": cmd_lift, "drafts": cmd_drafts, "controls": cmd_controls,
            "write": cmd_write}[args.step](args)


if __name__ == "__main__":
    sys.exit(main())
