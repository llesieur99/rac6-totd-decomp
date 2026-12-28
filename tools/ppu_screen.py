"""The batch screen: many candidate sources compiled at once and compared
with the retail bytes.

The lifter (`ppu_lift.py`) writes tens of variants per function; compiling
and linking each one through the gate would take hours.  The screen puts
hundreds of candidates in one translation unit, compiles a few units per
run of the compiler, and compares each function's object code with the
retail bytes at its address:

* a call (`R_PPC64_REL24`) matches when the retail `bl` goes to the
  address the callee's name says - the candidates name a callee
  `sub_XXXXXX_<tag>`, after its address; a tail call, a `b`, the same
  way, when the retail word is a `b` too;
* a TOC access (`R_PPC64_TOC16`, `R_PPC64_TOC16_DS`) matches on the rest
  of the instruction: the displacement is the link's, and the screen does
  not link;
* the `nop` after a call matches the TOC restore the link step writes
  there (docs/ABI.md);
* a load through the pointer to the file's own TOC (`-mminimal-toc`,
  `r30`) matches when the entry it reads holds what the retail entry
  holds - the global the assembler relocates it to, or the constant's
  bytes: the candidates of a unit share one `.toc1`, so their
  displacements are the unit's, and the gate checks the file's;
* every other word must be equal, and the length must be the function's.

The callees and the globals of a candidate are renamed after it, so that
candidates that declare them differently share a unit, and each function
is compiled in a section of its own (`-ffunction-sections`): a label the
compiler aligns falls where it falls when the function is alone in its
file, whatever comes before it in the unit.

A candidate to compile as C++ (`ppu_handles.is_cplusplus`) is written so
(ppu_cxx.py) in a unit of C++ files.

It is a screen, not the gate: what it keeps still goes through
`verify_bodies.py`, which links each candidate at its address with its
callees, its globals and its TOC entries placed, and compares every byte.
A candidate that fails to compile only drops out of its unit.
"""
from __future__ import annotations

import os
import re
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
from collections import defaultdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import ppu_handles  # noqa: E402
import verify_bodies as vb  # noqa: E402
from ppu_elf import PpuElf  # noqa: E402

R_PPC64_REL24 = 10
R_PPC64_TOC16 = 47
R_PPC64_TOC16_DS = 63
NOP = 0x60000000
TOC_RESTORE = 0xE8410028
# the options of the gate's compile step, with the candidate's flags after
# each function in a section of its own, as alone in its file at the gate:
# the alignment of a label inside it does not depend on where the function
# falls in the unit
COMPILE = ["-c", "-nostdinc", "-fno-builtin", "-ffunction-sections"]


def elf_functions(data: bytes, pads: dict | None = None, toc1: dict | None = None
                  ) -> dict[str, tuple[bytes, list[tuple[int, int, str]]]]:
    """{symbol name: (bytes, relocations)} for the functions of the `.text`
    sections of a relocatable ELF64 - `.text`, and the `.text.<name>` of
    `-ffunction-sections`; a relocation is (offset in the function, type,
    symbol name).  `pads`, when given, gets the bytes the assembler adds
    after each function to round its section's size to its alignment;
    `toc1`, the file's own TOC (`-mminimal-toc`): its bytes ("data"), and
    {offset: (symbol name, addend)} of its relocations ("relocs")."""
    shoff = struct.unpack_from(">Q", data, 0x28)[0]
    shentsize, shnum, shstrndx = struct.unpack_from(">3H", data, 0x3A)
    secs = []
    for i in range(shnum):
        name, typ, _flags, _addr, off, size, link, info, _align, _entsize = struct.unpack_from(
            ">IIQQQQIIQQ", data, shoff + i * shentsize)
        secs.append((name, typ, off, size, link, info))

    def cstr(off):
        return data[off:data.index(bytes(1), off)].decode()

    def sname(i):
        return cstr(secs[shstrndx][2] + secs[i][0])

    texts = {i for i in range(shnum) if sname(i) == ".text" or sname(i).startswith(".text.")}
    symtab = [i for i, s in enumerate(secs) if s[1] == 2][0]
    strs = secs[secs[symtab][4]]
    symbols = []
    for k in range(secs[symtab][3] // 24):
        st_name, st_info, _other, st_shndx, st_value, st_size = struct.unpack_from(
            ">IBBHQQ", data, secs[symtab][2] + 24 * k)
        symbols.append((cstr(strs[2] + st_name), st_info, st_shndx, st_value, st_size))

    def symbols_of(r_info):
        return symbols[r_info >> 32][0]
    relocs = defaultdict(list)
    if toc1 is not None:
        own = [i for i in range(shnum) if sname(i) == ".toc1"]
        toc1["data"] = data[secs[own[0]][2]:secs[own[0]][2] + secs[own[0]][3]] if own else b""
        toc1["relocs"] = {}
        for s in secs:
            if s[1] == 4 and own and s[5] == own[0]:
                for k in range(s[3] // 24):
                    r_off, r_info, addend = struct.unpack_from(">QQq", data, s[2] + 24 * k)
                    toc1["relocs"][r_off] = (symbols_of(r_info), addend)
    for s in secs:
        if s[1] == 4 and s[5] in texts:
            for k in range(s[3] // 24):
                r_off, r_info, _addend = struct.unpack_from(">QQq", data, s[2] + 24 * k)
                relocs[s[5]].append((r_off, r_info & 0xFFFFFFFF, symbols[r_info >> 32][0]))
    out = {}
    for name, info, shndx, value, size in symbols:
        if shndx not in texts or (info & 15) != 2:
            continue
        base = secs[shndx][2]
        body = data[base + value: base + value + size]
        rel = [(r - value, t, n) for r, t, n in relocs[shndx] if value <= r < value + size]
        out[name.lstrip(".")] = (body, rel)
        if pads is not None:
            pads[name.lstrip(".")] = max(0, secs[shndx][3] - value - size)
    return out


def word_matches(address: int, i: int, w: int, r: int, rel_at: dict) -> bool:
    """Whether the candidate's word `w` at offset `i` stands for the
    retail word `r`, under the screen's rules."""
    if i in rel_at:
        t, n = rel_at[i]
        if t == R_PPC64_REL24:
            # a `bl`, or a `b` for a tail call: the link bit as the candidate's
            if (r & 0xFC000002) != 0x48000000 or (r & 1) != (w & 1):
                return False
            d = r & 0x03FFFFFC
            if d & 0x02000000:
                d -= 0x04000000
            m = re.match(r"\.?sub_([0-9A-Fa-f]+)", n)
            return bool(m) and int(m.group(1), 16) == address + i + d
        if t == R_PPC64_TOC16:
            return (w & 0xFFFF0000) == (r & 0xFFFF0000)
        if t == R_PPC64_TOC16_DS:
            return (w & 0xFFFF0003) == (r & 0xFFFF0003)
        return False
    return w == r or (w == NOP and r == TOC_RESTORE and i - 4 in rel_at)


def same_entry(w: int, r: int, toc1: dict, pointer: int, elf: PpuElf) -> bool:
    """Whether the candidate's load `w` and the retail load `r` read, through
    the pointer to the file's own TOC (`r30`), entries that hold the same:
    the global the candidate's entry is relocated to is the address the
    retail entry holds, or a constant's bytes are the retail's.  `pointer`
    is the retail pointer, 0x8000 past the start of the file's TOC."""
    op = w >> 26
    if op not in (32, 48) or w >> 16 != r >> 16 or (w >> 16) & 31 != 30:
        return False
    def disp(x):
        return (x & 0xFFFF) - ((x & 0x8000) << 1)
    at, there = disp(w) + 0x8000, pointer + disp(r)
    if at in toc1["relocs"]:
        name, addend = toc1["relocs"][at]
        m = re.match(r"\.?g_([0-9A-F]{8})", name)
        return bool(m) and addend == 0 and \
            int(m.group(1), 16) == int.from_bytes(elf.read_vaddr(there, 4), "big")
    n = 8 if op == 48 else 4
    return len(toc1["data"]) >= at + n and toc1["data"][at:at + n] == elf.read_vaddr(there, n)


def differences(address: int, body: bytes, rel: list[tuple[int, int, str]],
                retail: bytes, entry=None) -> list[int]:
    """The offsets of the words that differ, over the shorter of the two
    (the lengths are compared apart).  `entry(w, r)`, when given, tells
    whether two loads through the pointer to the file's own TOC read the
    same entry (`same_entry`)."""
    # a TOC16 relocation applies to the instruction's low half-word (+2)
    rel_at = {o & ~3: (t, n) for o, t, n in rel}
    out = []
    for i in range(0, min(len(body), len(retail)) - 3, 4):
        w = int.from_bytes(body[i:i + 4], "big")
        r = int.from_bytes(retail[i:i + 4], "big")
        if not word_matches(address, i, w, r, rel_at) and not (
                entry is not None and i not in rel_at and entry(w, r)):
            out.append(i)
    return out


def compare(address: int, body: bytes, rel: list[tuple[int, int, str]], retail: bytes,
            entry=None) -> bool:
    """True when the object code is the retail code, under the screen's
    rules (see the module's description)."""
    return len(body) == len(retail) and not differences(address, body, rel, retail, entry)


def unit_text(chunk: list[tuple[int, str, str, str]], name: str,
              index: dict) -> dict[str, str]:
    """The functions of one translation unit, by their name in the unit."""
    parts = {}
    for j, (address, key, _flags, code) in enumerate(chunk):
        fn = "c_%X_%d" % (address, j)
        index[(name, fn)] = (address, key)
        tag = "%X_%d" % (address, j)
        code = re.sub(r"\{callee:([0-9A-F]+)\}", r"sub_\1_{tag}", code)
        # a global, too, is the candidate's own: two candidates may declare
        # it with two types
        code = re.sub(r"\bg_([0-9A-F]{8})\b", r"g_\1_{tag}", code)
        parts[fn] = code.replace("{fn}", fn).replace("{tag}", tag)
    return parts


def failing_functions(err: str) -> set[str]:
    """The functions gcc names in front of its errors."""
    bad, current = set(), None
    for line in err.splitlines():
        match = re.search(r"In function ['‘](\w+)['’]", line)
        if match:
            current = match.group(1)
        elif "At top level:" in line:
            current = None
        elif "error:" in line and current:
            bad.add(current)
    return bad


JOBS = 8                # the compilers one screening runs at once in its container


CXX = "x"               # what the name of a unit of C++ files starts with


def file_of(unit: str) -> str:
    """The name of a unit's file."""
    return unit + (".cpp" if unit.startswith(CXX) else ".c")


def refused(err: str, parts: dict[str, str]) -> set[str]:
    """The functions of a C++ unit with an error in their lines: g++ names
    a declaration by its line only."""
    bad = {int(n) for n in re.findall(r"\.cpp:(\d+):(?:\d+:)? error:", err)}
    out, line = set(), 1
    for fn, code in parts.items():
        after = line + code.count("\n") + 1
        if any(line <= n < after for n in bad):
            out.add(fn)
        line = after
    return out


def past_the_reach(err: str) -> bool:
    """Whether the assembler refused a unit for a displacement out of the
    reach of its 16 bits: the TOC of a unit of many candidates grows past
    the 64 KiB a base reaches, though no candidate is at fault."""
    return "Error: operand out of range" in err


def compile_units(units: list[tuple[str, str]], run: str, cell: str, image: str | None) -> None:
    """Compile each unit's file (`file_of`) in `run` to run/<name>.o with
    its flags."""
    if image:
        gcc = "%s/%s/ppu-lv2-gcc" % (vb.CELL_IN_IMAGE, vb.BIN)
        # the commands go in scripts in the run folder - on Windows, a
        # command line of many units passes the length the system takes -,
        # one for each of JOBS compilers the container runs at once
        jobs = min(JOBS, len(units))
        for j in range(jobs):
            script = "".join("%s %s %s -o /w/%s.o /w/%s 2>/w/%s.err\n"
                             % (gcc, " ".join(COMPILE), flags, n, file_of(n), n)
                             for n, flags in units[j::jobs])
            with open(os.path.join(run, "compile%d.sh" % j), "w", encoding="utf-8",
                      newline="\n") as handle:
                handle.write("export LC_ALL=C\n" + script)
        main = "".join("sh /w/compile%d.sh &\n" % j for j in range(jobs)) + "wait\n"
        with open(os.path.join(run, "compile.sh"), "w", encoding="utf-8", newline="\n") as handle:
            handle.write(main)
        subprocess.run(["docker", "run", "--rm", "-v", "%s:/w" % os.path.abspath(run),
                        "-v", "%s:%s:ro" % (os.path.abspath(cell), vb.CELL_IN_IMAGE),
                        image, "sh", "/w/compile.sh"], capture_output=True, text=True)
        return
    gcc = os.path.join(cell, *vb.BIN.split("/"), "ppu-lv2-gcc")
    for n, flags in units:
        with open(os.path.join(run, n + ".err"), "w", encoding="utf-8") as err:
            subprocess.run([gcc] + COMPILE + shlex.split(flags)
                           + ["-o", os.path.join(run, n + ".o"), os.path.join(run, file_of(n))],
                           stdout=subprocess.DEVNULL, stderr=err, env={**os.environ, "LC_ALL": "C"})


def screen(cands: list[tuple[int, str, str, str]], elf: PpuElf, sizes: dict[int, int],
           work: str, cell: str, image: str | None, batch: int = 400,
           keep: bool = False, detail: bool = False, pads: dict | None = None,
           file_tocs: dict | None = None, prefix: str = "") -> dict:
    """{(address, key): True or False} for every candidate (address, key,
    flags, code): True when its object code is the retail code at the
    address and as long as the function (`sizes`).  With `detail`, the
    value is (that answer, the object code, its relocations), or None when
    the candidate did not compile.  `pads`, when given, gets for each
    candidate the bytes of padding after it in its section (see
    `elf_functions`).  `file_tocs` gives, for a function that reads its
    file's own TOC, the retail pointer to it (`same_entry`).  The units
    are compiled in a directory of `work`, removed at the end unless
    `keep`. With `prefix`, compile the definitions of a known C unit
    before each set of candidates, including retries. Only the candidate
    functions are scored. The linked gate must recheck the whole file."""
    os.makedirs(work, exist_ok=True)
    run = tempfile.mkdtemp(prefix="screen-", dir=work)
    groups = defaultdict(list)
    for c in cands:
        groups[c[2]].append(c)
    units, index, texts = [], {}, {}
    for g, (flags, items) in enumerate(groups.items()):
        plain = [c for c in items if not ppu_handles.is_cplusplus(c[3])]
        # the known unit is in C: a candidate in C++ does not go after it
        cxx = [(a, key, f, text) for a, key, f, code in items if not prefix
               and ppu_handles.is_cplusplus(code)
               and (text := ppu_handles.source(code)) is not None]
        for start, some, more in (("t", plain, ""), (CXX, cxx, " " + ppu_handles.NO_EXCEPTIONS)):
            for b in range(0, len(some), batch):
                name = "%s%d_%d" % (start, g, b // batch)
                texts[name] = unit_text(some[b:b + batch], name, index)
                units.append((name, flags + more))
    pending = units
    compiled = []
    result = {(address, key): None if detail else False for address, key, _, _ in cands}
    while pending:
        for name, _flags in pending:
            with open(os.path.join(run, file_of(name)), "w", encoding="utf-8", newline="\n") as h:
                if prefix:
                    h.write(prefix + "\n")
                h.write("\n".join(texts[name].values()))
        compile_units(pending, run, cell, image)
        failed = []
        for name, flags in pending:
            if os.path.exists(os.path.join(run, name + ".o")):
                compiled.append(name)
                continue
            with open(os.path.join(run, name + ".err"), encoding="utf-8") as h:
                err = h.read()
            parts = texts[name]
            bad = failing_functions(err).intersection(parts)
            if name.startswith(CXX):
                bad |= refused(err, parts)
            # a unit too large for its TOC is compiled again in halves
            too_large = not bad and len(parts) > 1 and past_the_reach(err)
            if not bad and not too_large:
                raise RuntimeError("unit %s failed: %s" % (name, err[-2000:]))
            for fn in bad:
                del parts[fn]
            if not parts:
                continue
            if ("internal compiler error" in err or too_large) and len(parts) > 1:
                # GCC stopped early, or the TOC outgrew the unit. Keep the
                # surviving variants, including others of the same retail
                # function, in smaller units.
                items = list(parts.items())
                middle = len(items) // 2
                for suffix, subset in (("a", items[:middle]), ("b", items[middle:])):
                    child = name + suffix
                    texts[child] = dict(subset)
                    for fn, _ in subset:
                        index[(child, fn)] = index[(name, fn)]
                    failed.append((child, flags))
            else:
                failed.append((name, flags))
        pending = failed
    for name in compiled:
        path = os.path.join(run, name + ".o")
        unit_pads, toc1 = {}, {}
        with open(path, "rb") as h:
            funcs = elf_functions(h.read(), unit_pads, toc1)
        for fn in texts[name]:
            a, key = index[(name, fn)]
            if fn not in funcs:
                result[(a, key)] = None if detail else False
                continue
            if pads is not None:
                pads[(a, key)] = unit_pads[fn]
            body, rel = funcs[fn]
            retail = elf.read_vaddr(a, len(body))
            entry = None
            if file_tocs and a in file_tocs:
                def entry(w, r, pointer=file_tocs[a]):
                    return same_entry(w, r, toc1, pointer, elf)
            ok = len(body) == sizes[a] and compare(a, body, rel, retail, entry)
            result[(a, key)] = (ok, body, rel) if detail else ok
    if not keep:
        shutil.rmtree(run, ignore_errors=True)
    return result
