#!/usr/bin/env python3
"""Write together the functions of one source file of the game: a
function that calls a routine of its own file, and that routine, in one C
file that claims each of them by symbol.

A call to a function the compiler knows to be defined in the same file
has no `nop` after it, and a call last in the function becomes a jump:
the callee shares the file's TOC, so the linker never has to restore it.
The lifter's chain reproduces such a call by declaring the callee hidden
(`ppu_lift.HIDDEN`), and sets the function aside: the declaration gives
the bytes, but the file it stands for is not written.  This tool writes
that file.

The steps, in the order they are run (every path below is the default):

    python tools/unit_bodies.py drafts --from work/lift --from work/branch
    python tools/verify_bodies.py --disc-only --src work/units/f<k> \\
        --tsv work/units/f<k>.tsv           (f<k> and u<k>, for each set it lists)
    python tools/unit_bodies.py pick
    python tools/verify_bodies.py --disc-only --src work/units/chosen \\
        --tsv work/units/chosen.tsv
    python tools/verify_bodies.py --disc-only --src work/units/controls/<folder> \\
        --tsv work/units/controls/<folder>.tsv        (for each folder it lists)
    python tools/unit_bodies.py write

* `drafts` reads the matches of the lifter's chains (each `--from` work
  directory's `matches.json`) and the files of src/text.  The functions
  are joined by their calls to a routine of their own file, and by the
  file's own TOC they read (`-mminimal-toc`): the compiler writes its
  entries in the order of their first use, function after function, so
  the functions that read it are joined from the first on, in the order
  of their addresses, as far as each of them is available; a group is
  drafted when each of its functions is either matched by a chain or
  claimed alone by a C file of src/text, which it then replaces.  A group
  is set aside when a function of it is not available, is claimed in the
  package or by symbol, is placed by the package's table, names an
  address outside the writable data, has strings or takes a function's
  address, or when its functions have two TOC bases or two files' own
  TOCs.  When the file's TOC entries do not follow each other, or its
  code first reads them, function after function, in another order than
  the disc lays them, the draft gives each entry's slot (a `Slots` line,
  which the gate places each entry at; not with a file's own TOC).  The
  functions of one file share its flags, so the group is drafted once
  with each set of flags its functions were matched with, in `f<k>/`,
  `k` the set's index in `ppu_lift.ALL_FLAG_SETS`, and once more with
  `-fno-unit-at-a-time` added, in `u<k>/`: the compiler then sees the
  functions one after the other, as each chain saw the routine it
  declared, and does not use what it learns of a routine's code - that
  it only reads memory, so that its caller may read before the call.
* `pick` keeps, for each group, the first set of flags under which the
  gate matches every function, the sets of `f<k>/` before those of
  `u<k>/`, copies that draft to `chosen/`, and writes
  the negative controls: the relation of the first test reversed, the
  slot moved by one entry, the entries' contents changed, a callee moved
  by four bytes, at `-O2` for a file at `-O1` (`lift_bodies.controls_of`),
  and the same file without `-frename-registers`, `-fno-strict-aliasing`,
  `-ffast-math`, `-mminimal-toc` or `-fno-unit-at-a-time` when its flags
  have them.
* `write` checks that the gate matched every function of `chosen/` and
  refused each control file - a control is refused when the gate refuses
  one of its functions, and how many it refuses is printed - and writes
  the files of src/text, the rows of src/README.md in `rows.md`, and in
  `replaced.json` the files of src/text whose function a new file now
  claims: those are to be removed, with their rows, by whoever runs the
  tool.  It does not overwrite a file it did not write itself.

Everything but the files of src/text stays in the work directory, which
git ignores: the drafts name addresses of the game's executable.
"""

from __future__ import annotations

import argparse
import collections
import csv
import json
import os
import re
import shutil
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import body_text  # noqa: E402
import check_repository  # noqa: E402
import lift_bodies as lb  # noqa: E402
import ppu_cxx  # noqa: E402
import ppu_branch  # noqa: E402
import ppu_handles  # noqa: E402
import ppu_language  # noqa: E402
import ppu_lift  # noqa: E402
import verify_bodies as vb  # noqa: E402

DEFAULT_WORK = os.path.join(vb.ROOT, "work", "units")
HIDDEN_CALLEE = re.compile(r"\{callee:([0-9A-F]+)\}\([^)]*\)" + re.escape(ppu_lift.HIDDEN))
RENAME, ALIASING, FAST = "-frename-registers", ppu_lift.ALIASING, ppu_lift.FAST
NO_UNIT = ppu_lift.NO_UNIT
NO_EXCEPTIONS = "-fno-exceptions"
# a file with no class in its own right gives the same code with it or without
NO_RTTI = "-fno-rtti"
# the folders of the negative controls, each a change the gate must refuse
FOLDERS = ("test", "slot", "entries", "other", "strings", "rename", "alias", "fast", "minimal",
           "level", "tune", "nosum", "record", "index", "unit", "compiler")


# ---------------------------------------------------------------- the groups
def local_callees(code: str) -> list[int]:
    """The callees a lifted variant declares hidden: routines of its file."""
    return sorted({int(x, 16) for x in HIDDEN_CALLEE.findall(code)})


def groups(edges: dict[int, list[int]]) -> list[list[int]]:
    """The functions joined by their calls to a routine of their own file,
    one sorted list per group; `edges` maps a caller to its routines."""
    adj = collections.defaultdict(set)
    for a, cs in edges.items():
        for c in cs:
            adj[a].add(c)
            adj[c].add(a)
    seen, out = set(), []
    for a in sorted(adj):
        if a in seen:
            continue
        comp, stack = set(), [a]
        while stack:
            x = stack.pop()
            if x not in comp:
                comp.add(x)
                stack += adj[x]
        seen |= comp
        out.append(sorted(comp))
    return out


def reduced(group: list[int], needs: dict[int, list[int]], out: dict[int, str]) -> list[list[int]]:
    """The groups that are left of one without the functions of `out`
    (address -> why): a function that needs one of those - calls it, or
    reads the file's own TOC after it - leaves with it, and is added to
    `out`."""
    left = set(group) - set(out)
    while True:
        gone = {a for a in left if any(c in out for c in needs.get(a, []))}
        if not gone:
            break
        out.update((a, "a function that needs one set aside") for a in gone)
        left -= gone
    return groups({a: [c for c in needs.get(a, []) if c in left] for a in left
                   if any(c in left for c in needs.get(a, []))})


DEFINITION = r"^([A-Za-z_][^\n;{}=]*?\b%s\s*\([^)]*\))\s*\{"
# the first function a file defines, by its name; an inline one is a helper
DEFINED = r"^(?!static )[A-Za-z_][^\n;{}=]*?\b(\w+)\s*\([^)]*\)\s*\{"


def one_line(name: str, code: str) -> str:
    """The code with the prototype of the function `name` it defines on
    one line, as `definition` gives it and the other steps find it."""
    found = re.search(DEFINITION % re.escape(name), code, re.M)
    if not found:
        return code
    return code[:found.start(1)] + " ".join(found.group(1).split()) + code[found.end(1):]


def definition(name: str, code: str) -> str:
    """The prototype of the function `name` that `code` defines."""
    found = re.search(DEFINITION % re.escape(name), code, re.M)
    if not found:
        raise ValueError("no definition of %s" % name)
    return " ".join(found.group(1).split())


# the inline test of a routine's result, `static inline _Bool
# <routine>_valid(<type> h)`, and the inline function that hands the
# result on, `<routine>_get`, as the lifter writes them (ppu_lift.VALID
# and GOT)
INLINE = {"valid": "\n\nstatic inline _Bool %s_valid(%sh)\n{\n    return %s(h) != 0;\n}",
          "get": "\n\nstatic inline %s%s_get(%sh)\n{\n    return %s(h);\n}"}
HELPER = re.compile(r"^static inline [^\n(]*?\b(\w+)_(valid|get)\([^()]*\)\n\{\n"
                    r"    return \1\(h\)(?: != 0)?;\n\}\n\n?", re.M)


# the other inline functions a chain writes, each named for the function that
# uses it: `<routine>_find`, `<routine>_vec4`
INLINED = re.compile(r"static inline [^;{}=(]*?\b(\w+)\s*\([^()]*\) \{")


def with_helpers(protos: dict) -> dict:
    """The prototypes with those of the routines' inline functions, which
    take the same argument."""
    return dict(protos, **{"%s_%s" % (n, kind): p for n, p in protos.items() for kind in INLINE})


def pieces(code: str) -> list[tuple[str, str, str]]:
    """The declarations and definitions of a file's code in their order,
    (kind, name, text): a `struct` declared or defined, an `extern`, a
    `prototype`, an inline function (`test`), a `function`.  ValueError on another."""
    lines, out, i = code.strip("\n").splitlines(), [], 0
    while i < len(lines):
        first = lines[i]
        if not first.strip():
            i += 1
            continue
        j = i
        if re.match(r"struct \w+ \{$|static ", first) or not re.match(r"struct \w+;|extern ", first):
            # to the brace that closes it, or the end of a prototype
            while j < len(lines) and not re.match(r"\}", lines[j]) and not (
                    lines[j].endswith(";") and not any(x.endswith("{") or x == "{"
                                                       for x in lines[i:j + 1])):
                j += 1
        else:
            while j < len(lines) and not lines[j].endswith(";"):
                j += 1
        if j == len(lines):
            raise ValueError("an unfinished declaration")
        text = "\n".join(lines[i:j + 1])
        i = j + 1
        found = re.match(r"struct (\w+)(;| \{)", text)
        if found:
            out.append(("struct" if found[2] == " {" else "tag", found[1], text))
            continue
        flat = " ".join(text.split())
        if HELPER.fullmatch(text + "\n"):
            out.append(("test", "%s_%s" % HELPER.fullmatch(text + "\n").groups(), text))
        elif INLINED.match(flat) and text.endswith("}"):
            out.append(("test", INLINED.match(flat)[1], text))
        elif flat.startswith("extern "):
            found = re.match(r"extern [^;(\[]*?\b(\w+)\s*(?:\(|\[|;)", flat)
            if not found:
                raise ValueError("a declaration of another kind")
            out.append(("extern", found[1], text))
        elif text.endswith("}") and re.match(DEFINED, text, re.M) and "static" not in text[:7]:
            name = re.match(DEFINED, text, re.M)[1]
            out.append(("function", name, one_line(name, text)))
        elif re.match(r"[A-Za-z_][^;{}=]*?\b(\w+)\s*\([^()]*\);$", flat) and \
                not flat.startswith("static"):
            out.append(("prototype", re.match(r"[^(]*?\b(\w+)\s*\(", flat)[1], flat))
        else:
            raise ValueError("a declaration of another kind")
    return out


def parted(code: str) -> dict[str, str]:
    """The code of each function a file of several defines, as if it were
    alone: with the declarations it names - a structure with the first
    that names it, the file's other routines as `extern`, hidden."""
    items = pieces(code)
    functions = {n: t for k, n, t in items if k == "function"}
    protos = {n: definition(n, t) for n, t in functions.items()}
    out, given = {}, set()
    for name, text in functions.items():
        words, new = set(), set(re.findall(r"\w+", text))
        while new:
            words |= new
            new = {w for n in new for k, m, t in items if m == n and k in ("struct", "extern", "test")
                   for w in re.findall(r"\w+", t)} - words
        own = []
        for kind, n, t in items:
            if n not in words or kind in ("function", "prototype", "test"):
                continue
            if kind == "struct":
                if n in given:
                    continue
                given.add(n)
            # each function of the file declares the objects it names: once here
            if t not in own:
                own.append(t)
        for n in functions:
            if n in words and n != name:
                p = protos[n]
                types = ", ".join(t for t, _pn in params(p)) or "void"
                own.append("extern %s(%s)%s;" % (p[:p.index("(")], types, ppu_lift.HIDDEN))
        # the attributes and the plain declarations first, as a chain writes them
        head = [t for t in own if re.fullmatch(r"struct \w+;", t)] + [
            t for t in own if t.startswith("extern ") and not re.search(r"\bstruct\b", t)]
        rest = [t for t in own if t not in head]
        tests = [t for k, n, t in items if k == "test" and n in words]
        out[name] = "\n".join(head + rest) + ("\n\n" if own else "") + \
            "".join(t + "\n\n" for t in tests) + text + "\n"
    return out


def said_of(text: str, names: set[str]) -> dict[str, str]:
    """What a file's header says each of its functions does."""
    said = sections(text).get("What the code does", "")
    parts = re.split(r"(?:^|\* )`(\w+)`\. ", said)
    return {n: t.strip() for n, t in zip(parts[1::2], parts[2::2]) if n in names}


def params(proto: str) -> list[tuple[str, str]]:
    """(type, name) of each parameter of a prototype."""
    inner = proto[proto.index("(") + 1:proto.rindex(")")].strip()
    if inner in ("", "void"):
        return []
    out = []
    for p in inner.split(","):
        m = re.fullmatch(r"\s*(.*?)\s*\b(\w+)\s*", p)
        out.append((m.group(1), m.group(2)))
    return out


def handed_on(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with the type of a parameter a function hands unchanged to
    a routine of its file made that of the routine's parameter: the
    function's own chain could not see that type, and a pointer handed on
    as an integer would be extended at the call."""
    protos = {n: params(definition(n, c)) for n, c in members}
    protos = with_helpers(protos)
    out = []
    for name, code in members:
        own = definition(name, code)
        head, _, body = code.partition(own)
        syntax = body_text.outside_literals(body)
        mine = {pn: t for t, pn in protos[name]}
        forwards = collections.defaultdict(list)
        for call in re.finditer(r"\b(\w+)\(([^()]*)\)", syntax):
            callee = call[1]
            if callee not in protos or callee == name:
                continue
            pos = call.start(2)
            for raw, (t, _) in zip(call[2].split(","), protos[callee]):
                pn = raw.strip()
                if pn in mine and t.endswith("*"):
                    forwards[pn].append((pos + len(raw) - len(raw.lstrip()), t))
                pos += len(raw) + 1

        proto, casts = own, []
        for pn, sites in forwards.items():
            types = {t for _, t in sites}
            uses = len(re.findall(r"\b%s\b" % pn, syntax))
            if uses == len(sites) and not mine[pn].endswith("*"):
                # The register only passes on a pointer, so the first callee
                # gives its type, and a callee that takes another pointer
                # sees it through a cast, which costs nothing.  An integer
                # parameter would be extended at the call.
                t = sites[0][1]
                proto = re.sub(r"[^,(]*\b%s\s*(?=[,)])" % pn,
                               lambda m: (" " if m[0].startswith(" ") else "") + t + pn,
                               proto, count=1)
                casts.extend((pos, "(%s)" % u) for pos, u in sites if u != t)
            else:
                # Change the view at the call, keeping the scale of pointer
                # arithmetic and the types of all other uses in the caller.
                casts.extend((pos, "(%s)" % t) for pos, t in sites if mine[pn] != t)
        for pos, cast in sorted(casts, reverse=True):
            body = body[:pos] + cast + body[pos:]
        out.append((name, head + proto + body))
    return out


def is_float(t: str) -> bool:
    return t.strip() in ("float", "double")


def calls(syntax: str, names: set[str]) -> list[tuple[str, int, int]]:
    """(name, start of the arguments, their end) of each call in `syntax`
    to one of `names`, its parentheses balanced."""
    out = []
    for m in re.finditer(r"\b(\w+)\s*\(", syntax):
        if m.group(1) not in names:
            continue
        depth, i = 1, m.end()
        while i < len(syntax) and depth:
            depth += {"(": 1, ")": -1}.get(syntax[i], 0)
            i += 1
        if depth == 0:
            out.append((m.group(1), m.end(), i - 1))
    return out


def register_of(proto: list[tuple[str, str]], k: int) -> str:
    """The name the lifter gives the register of a routine's parameter k:
    `p<n>` for the n-th doubleword (r3 on), `f<j>` for the j-th float."""
    if is_float(proto[k][0]):
        return "f%d" % sum(1 for t, _ in proto[:k] if is_float(t))
    return "p%d" % k


def filled(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with each call to a routine of the file handing it every
    parameter it reads.  A register the routine reads and the caller does
    not set before the call holds the caller's own parameter, unchanged:
    the caller's chain saw no argument there, or a float it handed in its
    place, and the call now names the parameter; the caller's prototype
    takes it when it had not, at its register's place."""
    protos = {n: params(definition(n, c)) for n, c in members}
    protos = with_helpers(protos)
    out = []
    for name, code in members:
        own = definition(name, code)
        head, _, body = code.partition(own)
        mine = params(own)
        names = {pn for _t, pn in mine}
        kinds = {pn: t for t, pn in mine}
        need: dict[str, str] = {}
        dropped: set[str] = set()
        edits = []
        syntax = body_text.outside_literals(body)
        for callee, start, end in calls(syntax, set(protos) - {name}):
            want = protos[callee]
            args = body_text.call_args(body[start:end]) if body[start:end].strip() else []
            if len(args) > len(want):
                continue
            new = []
            for k, (t, _pn) in enumerate(want):
                given = args[k].strip() if k < len(args) else None
                reg = register_of(want, k)
                if given is not None and not (is_float(kinds.get(given, ""))
                                              and not is_float(t)):
                    new.append(given)
                    continue
                if given is not None:
                    dropped.add(given)
                new.append(reg)
                if reg not in names:
                    need[reg] = t
            if new != [a.strip() for a in args]:
                edits.append((start, end, ", ".join(new)))
        if not edits:
            out.append((name, code))
            continue
        layout = list(mine)
        for reg, t in sorted(need.items(), key=lambda kv: (kv[0][0] == "f", int(kv[0][1:]))):
            if reg.startswith("p"):
                k = int(reg[1:])
                if any(is_float(x) for x, _ in layout) or len(layout) > k:
                    break
                while len(layout) < k:
                    layout.append(("int", "p%d" % len(layout)))
                layout.append((t, reg))
            else:
                if sum(1 for x, _ in layout if is_float(x)) != int(reg[1:]):
                    break
                layout.append((t, reg))
        else:
            for start, end, new in sorted(edits, reverse=True):
                body = body[:start] + new + body[end:]
            # a float the chain handed in place of a register, last of the
            # parameters and read nowhere now, leaves the prototype
            rest = body_text.outside_literals(body)
            while layout and layout[-1][1] in dropped and \
                    not re.search(r"\b%s\b" % layout[-1][1], rest):
                layout.pop()
            inner = ", ".join("%s%s%s" % (t, "" if t.endswith("*") else " ", pn)
                              for t, pn in layout) or "void"
            proto = own[:own.index("(") + 1] + inner + ")"
            out.append((name, head + proto + body))
            continue
        out.append((name, code))
    return out


# a global the lifter declares as an object of one of its structs
STRUCT_ARRAY = re.compile(r"^extern struct (\w+) (g_[0-9A-F]{8})\[\];$", re.M)
STRUCT_FIELD = re.compile(r"(?:char pad_[0-9a-fA-F]+\[0x[0-9a-fA-F]+\]"
                          r"|[\w ]+?\s*\*?\s*\bf_[0-9a-fA-F]+);")


def struct_fields(code: str, name: str) -> dict[int, tuple[str, str]] | None:
    """offset -> (type, member) of a struct the lifter writes: its
    members after their padding, or None when it is of another form."""
    found = re.search(r"^struct %s \{\n(.*?)^\};\n" % re.escape(name), code, re.M | re.S)
    if not found:
        return None
    lines = [x.strip() for x in found.group(1).splitlines() if x.strip()]
    if not all(STRUCT_FIELD.fullmatch(x) for x in lines):
        return None
    fields = lb.members(found.group(0)).get(name, {})
    return {at: (" ".join(ty.split()), member) for member, (at, ty) in fields.items()}


def size_of(ty: str) -> int | None:
    return 4 if ty.endswith("*") else ppu_lift.SIZES.get(ty)


def struct_text(name: str, fields: dict[int, tuple[str, str]]) -> str:
    text, at = "struct %s {\n" % name, 0
    for off in sorted(fields):
        ty, member = fields[off]
        if off > at:
            text += "    char pad_%x[0x%x];\n" % (at, off - at)
        text += "    %s%s%s;\n" % (ty, "" if ty.endswith("*") else " ", member)
        at = off + size_of(ty)
    return text + "};\n"


def shared_objects(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with a global two functions declare as objects of two
    structs declared once: the struct of the first takes the members of
    the second's, at their offsets, and the second names it - C does not
    let one file declare an object with two types.  The codes as they
    are when the members overlap or the structs are of another form."""
    codes = [list(x) for x in members]
    first: dict[str, tuple[int, str]] = {}
    for i in range(len(codes)):
        for name, g in STRUCT_ARRAY.findall(codes[i][1]):
            if g not in first:
                first[g] = (i, name)
                continue
            j, kept = first[g]
            if kept == name:
                continue
            a, b = struct_fields(codes[j][1], kept), struct_fields(codes[i][1], name)
            if a is None or b is None:
                continue
            both = dict(a)
            if any(both.setdefault(off, f) != f for off, f in b.items()):
                continue
            ends = [(off, off + (size_of(ty) or 0)) for off, (ty, _m) in sorted(both.items())]
            if any(size_of(ty) is None for ty, _m in both.values()) or any(
                    e > nxt for (_o, e), (nxt, _e) in zip(ends, ends[1:])):
                continue
            codes[j][1] = re.sub(r"^struct %s \{\n.*?^\};\n" % re.escape(kept),
                                 lambda _m: struct_text(kept, both), codes[j][1],
                                 count=1, flags=re.M | re.S)
            code = re.sub(r"^struct %s \{\n.*?^\};\n" % re.escape(name), "", codes[i][1],
                          count=1, flags=re.M | re.S)
            code = re.sub(r"^struct %s;\n" % re.escape(name), "", code, flags=re.M)
            codes[i][1] = re.sub(r"\b%s\b" % re.escape(name), kept, code)
    return [tuple(x) for x in codes]


OBJECT = re.compile(r"^extern ([^;()]*?)\b(g_[0-9A-F]{8})(\[\])?;\n", re.M)


def one_object(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with a global two functions declare with two types
    declared once, as the first does: the second views it through a
    pointer to its own type, where the first's declaration has it."""
    first: dict[str, tuple[str, str]] = {}
    out = []
    for name, code in members:
        for found in list(OBJECT.finditer(code)):
            ty, g, array = found[1].strip(), found[2], found[3] or ""
            have = first.setdefault(g, (ty, array))
            if have == (ty, array):
                continue
            place = g if have[1] else "&" + g
            seen = "((%s%s*)%s)" % (ty, "" if ty.endswith("*") else " ", place)
            code = code.replace(found[0], "", 1)
            syntax = body_text.outside_literals(code)
            for use in sorted(re.finditer(r"\b%s\b" % g, syntax), key=lambda m: -m.start()):
                code = code[:use.start()] + (seen if array else "(*%s)" % seen) + code[use.end():]
        out.append((name, code))
    return out


# a use of a variable as a place: assigned, stepped, indexed or addressed
PLACE = r"\b%s\s*(?:\[|\+\+|--|[-+*/|&^]?=(?!=)|->)|(?:&|\+\+|--)\s*%s\b"
EXTERN_CALL = re.compile(r"^extern [^;(]*?\b(\w+)\s*\(([^)]*)\)[^;]*;", re.M)
# a parameter read through a cast to a pointer type
CAST_USE = r"\([^()]*\*\s*\)\s*%s\b"


def sole_field(code: str, t: str) -> str | None:
    """The type of the one field of the structure `t` points at, when the
    code declares it with that field alone, at offset 0, of a scalar type;
    else None."""
    found = re.fullmatch(r"struct (\w+) \*", " ".join(t.split()))
    fields = struct_fields(code, found.group(1)) if found else None
    if not fields or list(fields) != [0]:
        return None
    ty, member = fields[0]
    return ty if member == "f_0" and size_of(ty) and not ty.endswith("*") else None


def viewed(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with a routine's pointer parameter of the pointer type
    its callers' declarations give it, when they all give the same one
    and the routine reads the parameter only through a cast - or only as
    the one field of a structure, which is then the object it points at.
    A pointer converted to another pointer type at the call costs
    instructions - the compiler extends it again - where a caller that
    hands its pointer over as the routine takes it has none."""
    protos = {n: definition(n, c) for n, c in members}
    given: dict[str, dict[int, set[str]]] = collections.defaultdict(
        lambda: collections.defaultdict(set))
    for name, code in members:
        for found in EXTERN_CALL.finditer(code):
            callee, inner = found.group(1), found.group(2).strip()
            if callee not in protos or callee == name or inner in ("", "void"):
                continue
            for k, t in enumerate(inner.split(",")):
                given[callee][k].add(" ".join(t.split()))
    out = []
    for name, code in members:
        own = protos[name]
        head, _, body = code.partition(own)
        layout, changed = [], False
        for k, (t, pn) in enumerate(params(own)):
            want = given[name][k] if name in given else set()
            view = next(iter(want)) if len(want) == 1 else None
            uses = len(re.findall(r"\b%s\b" % pn, body))
            if view and view.endswith("*") and t.endswith("*") \
                    and view != " ".join(t.split()) \
                    and uses and uses == len(re.findall(CAST_USE % pn, body)):
                t, changed = view, True
            elif view and view.endswith("*") and uses \
                    and sole_field(code, t) == view[:-1].strip() \
                    and uses == len(re.findall(r"\b%s->f_0\b" % pn, body)):
                # the field read is the object: (*p), its own value
                body = re.sub(r"\b%s->f_0\b(\s*(?:\+\+|--|\[|\.|->))?" % pn,
                              lambda m: ("(*%s)%s" % (pn, m.group(1)) if m.group(1)
                                         else "*" + pn), body)
                # the structure, named nowhere else, leaves the code
                tag = re.fullmatch(r"struct (\w+) \*", " ".join(t.split())).group(1)
                rest = re.sub(r"^struct %s \{\n.*?^\};\n\n?" % tag, "", head, flags=re.M | re.S)
                rest = re.sub(r"^struct %s;\n" % tag, "", rest, flags=re.M)
                if not re.search(r"\bstruct %s\b" % tag, rest + body):
                    head = rest
                t, changed = view, True
            elif view and view.endswith("*") and " ".join(t.split()) == "char *" and uses \
                    and not re.search(PLACE % (pn, pn), body):
                # read as bytes: the routine converts the pointer, not its callers
                body = re.sub(r"\b%s\b" % pn, "(char *)" + pn, body)
                t, changed = view, True
            layout.append((t, pn))
        if changed:
            inner = ", ".join("%s%s%s" % (t, "" if t.endswith("*") else " ", pn)
                              for t, pn in layout)
            code = head + own[:own.index("(") + 1] + inner + ")" + body
        out.append((name, code))
    return out


EXTERN_RESULT = re.compile(r"^extern ([^;(]*?)\b(\w+)\s*\(", re.M)
# a routine with the types of its parameters, hidden or not
EXTERN_TYPES = re.compile(r"^extern ([^;(]*?)\b(\w+)\s*\(([^()]*)\)[^;]*;", re.M)


def returns(body: str) -> list[tuple[int, int]]:
    """Where the expression of each `return` of a code is: (start, end)."""
    syntax = body_text.outside_literals(body)
    out = []
    for found in re.finditer(r"\breturn\b\s*", syntax):
        depth, k = 0, found.end()
        while k < len(syntax) and not (syntax[k] == ";" and depth == 0):
            depth += {"(": 1, ")": -1}.get(syntax[k], 0)
            k += 1
        out.append((found.end(), k))
    return out


def pointed(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with a routine whose result is an integer of 32 bits,
    and that every caller of the file declares as returning a pointer,
    returning `void *`: its chain saw no use of the value, its callers
    did.  One that returns an `int` where a caller takes a `_Bool` returns
    a `_Bool`.  A pointer's value converted from an integer in each caller
    is compared as the integer, and the compiler lays out the branch
    on it otherwise than on a pointer."""
    protos = {n: definition(n, c) for n, c in members}
    results: dict[str, set[str]] = collections.defaultdict(set)
    for name, code in members:
        for found in EXTERN_RESULT.finditer(code):
            if found.group(2) in protos and found.group(2) != name:
                results[found.group(2)].add(" ".join(found.group(1).split()))
    out = []
    for name, code in members:
        own = protos[name]
        result = " ".join(own[:own.index(name + "(")].split())
        if result == "int" and "_Bool" in results.get(name, ()):
            # a caller converts the truth value to an `int`: the routine
            # returns the value, not the `int`
            out.append((name, code.replace(own, "_Bool " + own[own.index(name + "("):], 1)))
            continue
        if result not in ("int", "unsigned int") or not results.get(name) or \
                not all(r.endswith("*") for r in results[name]):
            out.append((name, code))
            continue
        head, _, body = code.partition(own)
        for start, end in sorted(returns(body), reverse=True):
            expr = body[start:end].strip()
            if expr and expr != "0":
                body = body[:start] + "(void *)(%s)" % expr + body[end:]
        out.append((name, head + "void *" + own[own.index(name + "("):] + body))
    return out


# a routine of another file, declared with no attribute
PLAIN_EXTERN = r"^extern ([^;(]*?)\b(\w+)\s*\(([^()]*)\);"


def registers(types: list[str]) -> list[str]:
    """The register of each parameter of these types: the k-th takes the
    doubleword k of the arguments, r3 on, and a float takes the next
    floating register, f1 on, in place of its doubleword's."""
    out, floats = [], 0
    for k, t in enumerate(types):
        if is_float(t):
            floats += 1
            out.append("f%d" % floats)
        else:
            out.append("r%d" % (3 + k))
    return out


def same_view(have: str, want: str) -> bool:
    """Whether a parameter of type `have` may stand for an argument the
    caller declares `want`: the same type, or a pointer for a pointer."""
    have, want = " ".join(have.split()), " ".join(want.split())
    return have == want or (have.endswith("*") and want.endswith("*"))


def ignored(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with a routine of the file that a caller hands more
    arguments than the routine's own code reads taking them all: its
    definition gains the parameters it ignores, of the types of the
    caller's declaration, and its code stays the same.  Each parameter
    it reads keeps its register, and must have the type the caller gives
    its argument there, or be a pointer where the caller hands one."""
    protos = {n: definition(n, c) for n, c in members}
    wanted: dict[str, list[str]] = {}
    for name, code in members:
        for found in re.finditer(r"^extern [^;(]*?\b(\w+)\s*\(([^)]*)\)[^;]*;", code, re.M):
            callee, inner = found.group(1), found.group(2).strip()
            if callee not in protos or callee == name:
                continue
            types = [] if inner in ("", "void") else [t.strip() for t in inner.split(",")]
            if len(types) > len(wanted.get(callee, [])):
                wanted[callee] = types
    out = []
    for name, code in members:
        types, own = wanted.get(name), protos[name]
        have = params(own)
        if not types or len(types) <= len(have):
            out.append((name, code))
            continue
        # each parameter it reads, at the caller's argument of its register
        at = {r: k for k, r in enumerate(registers(types))}
        place = {}
        for (t, pn), r in zip(have, registers([t for t, _pn in have])):
            k = at.get(r)
            if k is None or k in place or not same_view(t, types[k]):
                break
            place[k] = (t, pn)
        else:
            used = set(re.findall(r"\bp\d+\b", code))
            fresh = (n for n in ("p%d" % i for i in range(64)) if n not in used)
            layout = [place.get(k) or (t, next(fresh)) for k, t in enumerate(types)]
            inner = ", ".join("%s%s%s" % (t, "" if t.endswith("*") else " ", pn)
                              for t, pn in layout)
            code = code.replace(own, own[:own.index("(") + 1] + inner + ")", 1)
        out.append((name, code))
    return out


def arguments(syntax: str, start: int, end: int, text: str | None = None) -> list[str]:
    """The arguments between two positions of `syntax`, split at the commas
    no parenthesis holds; as `text` spells them, the code `syntax` is with
    its literals blanked, when it is given."""
    out, depth, at = [], 0, start
    text = syntax if text is None else text
    for i in range(start, end):
        depth += {"(": 1, ")": -1}.get(syntax[i], 0)
        if syntax[i] == "," and not depth:
            out.append(text[at:i].strip())
            at = i + 1
    last = text[at:end].strip()
    return out + [last] if out or last else []


def one_structure(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with the structure two functions hand one routine of
    another file, each by a name of its own and with the same members,
    declared once, by the first: the address of a local converted to
    another pointer type at the call would be extended again."""
    first: dict[tuple[str, int], str] = {}
    layouts: dict[str, str] = {}
    out = []
    for name, code in members:
        mine = {t: body for t, body in re.findall(r"^struct (\w+) (\{\n.*?^\});\n", code,
                                                 re.M | re.S)}
        for found in re.finditer(PLAIN_EXTERN, code, re.M):
            for k, t in enumerate(found[3].split(",")):
                tag = re.fullmatch(r"struct (\w+)(?: \*)?", t.strip())
                if tag is None or tag[1] not in mine:
                    continue
                other = first.setdefault((found[2], k), tag[1])
                if other in layouts and other not in mine and layouts[other] == mine[tag[1]]:
                    code = code.replace("struct %s %s;\n" % (tag[1], mine.pop(tag[1])), "", 1)
                    code = re.sub(r"\bstruct %s\b" % tag[1], "struct " + other, code)
        layouts.update(mine)
        out.append((name, code.lstrip("\n")))
    return out


LOCAL = re.compile(r"^ +((?:(?:struct|unsigned|signed|long) )*\w+(?: \*)?) ?(l\d+)(\[[^\]]*\])*(?: = .*)?;",
                   re.M)


def untyped(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with a parameter a caller hands the address of a local
    for, a local of another type than it points to, declared `void *`: the
    address converted to another pointer type would be extended again, and
    to `void *` it is not.  A routine of the file that names the fields of
    what the parameter points to does so through a pointer of its own."""
    names = {n for n, _c in members}
    protos = {n: definition(n, c) for n, c in members}
    takes = {n: [" ".join(t.split()) for t, _pn in params(own)] for n, own in protos.items()}
    loose: dict[str, set[int]] = collections.defaultdict(set)
    for name, code in members:
        declared = {m[2]: [t.strip() for t in m[3].split(",")]
                    for m in re.finditer(PLAIN_EXTERN, code, re.M) if m[2] not in names}
        body = code.partition(protos[name])[2]
        types = {pn: " ".join(t.split()) for t, pn in params(protos[name])}
        arrays = set()
        for m in LOCAL.finditer(body):
            types[m[2]] = m[1]
            if m[3]:
                arrays.add(m[2])
        syntax = body_text.outside_literals(body)
        for callee, lo, hi in calls(syntax, set(declared) | names):
            wants = declared.get(callee) or takes.get(callee, [])
            for k, arg in enumerate(arguments(syntax, lo, hi)[:len(wants)]):
                local = arg.lstrip("&")
                if local not in types or (local in arrays) == arg.startswith("&"):
                    continue
                if not arg.startswith("&") and local not in arrays:
                    continue
                have = " ".join(wants[k].split())
                if have.endswith("*") and have not in ("void *", types[local] + " *",
                                                       types[local] + "*"):
                    loose[callee].add(k)
    if not loose:
        return members
    out = []
    for name, code in members:
        for found in list(re.finditer(PLAIN_EXTERN, code, re.M)):
            if found[2] in loose and found[2] not in names:
                types = [t.strip() for t in found[3].split(",")]
                types = ["void *" if k in loose[found[2]] else t for k, t in enumerate(types)]
                code = code.replace(found[0], found[0].replace(
                    "(%s)" % found[3], "(%s)" % ", ".join(types)))
        if name in loose:
            own, layout, first = protos[name], [], ""
            head, _own, body = code.partition(own)
            for k, (t, pn) in enumerate(params(own)):
                if k in loose[name] and t.strip() != "void *":
                    uses = len(re.findall(r"\b%s\b" % pn, body))
                    if uses != len(re.findall(CAST_USE % pn, body)):
                        first += "    %s%s = v_%s;\n" % (t, pn if t.endswith("*") else " " + pn, pn)
                        pn = "v_" + pn
                    t = "void *"
                layout.append("%s%s%s" % (t, "" if t.endswith("*") else " ", pn))
            if first:
                body = body.replace("\n{\n", "\n{\n" + first, 1)
            code = head + own[:own.index("(") + 1] + ", ".join(layout) + ")" + body
        out.append((name, code))
    return out


def results_passed(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with a function that returns, of 64 bits, nothing but the
    result of a routine of the file, or 0, returning what the routine
    does: its chain saw the register go through, not the type.  Where
    every other caller takes the result of either as a pointer, both
    return `void *`."""
    codes = dict(members)
    names = set(codes)
    of: dict[str, str] = {}
    for name, code in members:
        own = definition(name, code)
        body = code.partition(own)[2]
        if " ".join(own[:own.index(name + "(")].split()) != "unsigned long long":
            continue
        given = {body[a:b].strip() for a, b in returns(body)} - {"0"}
        if len(given) != 1:
            continue
        found = re.findall(r"^ +unsigned long long %s = (\w+)\(" % re.escape(given.pop()), body, re.M)
        if len(found) == 1 and found[0] in names and found[0] != name:
            of[name] = found[0]
    of = {f: x for f, x in of.items() if x not in of}
    for x in sorted(set(of.values())):
        kin = [x] + [f for f in of if of[f] == x]
        own = definition(x, codes[x])
        result = " ".join(own[:own.index(x + "(")].split())
        taken = [" ".join(m[1].split()) for n, c in codes.items() if n not in kin
                 for m in EXTERN_RESULT.finditer(c) if m[2] in kin]
        if taken and all(t.endswith("*") for t in taken) and result in ("int", "unsigned int"):
            result = "void *"
            head, _, body = codes[x].partition(own)
            for start, end in sorted(returns(body), reverse=True):
                if body[start:end].strip() not in ("", "0"):
                    body = body[:start] + "(void *)(%s)" % body[start:end].strip() + body[end:]
            codes[x] = head + result + own[own.index(x + "("):] + body
        gap = "" if result.endswith("*") else " "
        for f in kin[1:]:
            own = definition(f, codes[f])
            head, _, body = codes[f].partition(own)
            head = re.sub(r"^extern [^;(]*?\b(?=%s\s*\()" % x, lambda _m: "extern " + result + gap,
                          head, flags=re.M)
            body = re.sub(r"^( +)unsigned long long (?=\w+ = %s\()" % x,
                          lambda m: m[1] + result + gap, body, flags=re.M)
            codes[f] = head + result + gap + own[own.index(f + "("):] + body
    return [(n, codes[n]) for n, _c in members]


WORD = ("int", "unsigned int")


def kin(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with an integer parameter a function does nothing with but
    hand it over, or compare it with 0, a pointer where a routine it goes
    to takes one; and one the function never reads `void *` where its
    callers all hand it a pointer.  The function's chain saw the register
    go through, not the type.  A routine of another file such a parameter
    goes to as an integer takes a pointer too."""
    codes = dict(members)
    names = set(codes)
    for _turn in range(8 * len(members)):
        protos = {n: definition(n, c) for n, c in codes.items()}
        takes = {n: [" ".join(t.split()) for t, _pn in params(own)] for n, own in protos.items()}
        given: dict[tuple[str, int], set[bool]] = collections.defaultdict(set)
        sites: dict[tuple[str, int], list[tuple[str, int, str]]] = collections.defaultdict(list)
        reads: dict[tuple[str, int], int] = {}
        for name, code in codes.items():
            body = body_text.outside_literals(code.partition(protos[name])[2])
            declared = {m[2]: [" ".join(t.split()) for t in m[3].split(",")]
                        for m in re.finditer(PLAIN_EXTERN, code, re.M) if m[2] not in names}
            mine = {pn: k for k, (_t, pn) in enumerate(params(protos[name]))}
            points = {pn for pn, k in mine.items() if takes[name][k].endswith("*")}
            points |= set(re.findall(r"^ +(?:struct )?\w+ \*(\w+)(?: =|;)", body, re.M))
            for callee, lo, hi in calls(body, set(declared) | names):
                wants = declared.get(callee) or takes.get(callee, [])
                for k, arg in enumerate(arguments(body, lo, hi)[:len(wants)]):
                    if callee in names and callee != name and (
                            arg not in mine or arg in points or takes[name][mine[arg]] not in WORD):
                        given[callee, k].add(arg in points or arg.startswith("&"))
                    if arg in mine:
                        sites[name, mine[arg]].append((callee, k, wants[k]))
            for pn, k in mine.items():
                reads[name, k] = len(re.findall(r"\b%s\b(?! [!=]= 0\b)" % pn, body))
        for (name, k), n in reads.items():
            if takes[name][k] not in WORD or n != len(sites[name, k]):
                continue
            ways = [t for _c, _k, t in sites[name, k]]
            pointers = [t for t in ways if t.endswith("*")]
            if any(t not in WORD for t in ways if not t.endswith("*")):
                continue
            if False in given[name, k] or not (pointers or given[name, k]):
                continue
            ty = pointers[0] if pointers else "void *"
            own, code = protos[name], codes[name]
            layout = ["%s%s%s" % ((ty, "", pn) if j == k else
                                  (t, "" if t.endswith("*") else " ", pn))
                      for j, (t, pn) in enumerate(params(own))]
            code = code.replace(own, own[:own.index("(") + 1] + ", ".join(layout) + ")", 1)
            for callee, j, t in sites[name, k]:
                if t.endswith("*") or callee in names:
                    continue
                for m in list(re.finditer(PLAIN_EXTERN, code, re.M)):
                    if m[2] == callee:
                        types = [x.strip() for x in m[3].split(",")]
                        types[j] = "void *"
                        code = code.replace(m[0], m[0].replace(
                            "(%s)" % m[3], "(%s)" % ", ".join(types)), 1)
            codes[name] = code
            break
        else:
            break
    return [(n, codes[n]) for n, _c in members]


def one_result(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with the structure a function takes a routine of the file's
    result in, one by a name of its own and with the same members, the
    routine's: C does not assign a structure to one of another type."""
    names = {n for n, _c in members}
    protos = {n: definition(n, c) for n, c in members}
    layouts = {t: body for _n, c in members
               for t, body in re.findall(r"^struct (\w+) (\{\n.*?^\}[^;\n]*);\n", c, re.M | re.S)}
    out = []
    for name, code in members:
        for found in list(EXTERN_RESULT.finditer(code)):
            if found[2] not in names or found[2] == name:
                continue
            own = protos[found[2]]
            mine = re.fullmatch(r"struct (\w+)", found[1].strip())
            its = re.fullmatch(r"struct (\w+)", own[:own.index(found[2] + "(")].strip())
            if mine and its and mine[1] != its[1] and layouts.get(mine[1]) is not None \
                    and layouts[mine[1]] == layouts.get(its[1]):
                code = code.replace("struct %s %s;\n" % (mine[1], layouts[mine[1]]), "", 1)
                code = re.sub(r"\bstruct %s\b" % mine[1], "struct " + its[1], code).lstrip("\n")
        out.append((name, code))
    return out


def handed(body: str, takes: dict[str, list[str]], names: set[str]) -> dict[str, list]:
    """Where a code hands a name on, as it is, to a routine whose arguments
    `takes` types: name -> [(routine, which argument, its type)]."""
    out = collections.defaultdict(list)
    for callee, lo, hi in calls(body, names):
        for k, arg in enumerate(arguments(body, lo, hi)[:len(takes[callee])]):
            if re.fullmatch(r"[A-Za-z_]\w*", arg):
                out[arg].append((callee, k, takes[callee][k]))
    return out


def retyped(own: str, pn: str, ty: str, result: str | None = None) -> str:
    """The prototype `own` with its parameter `pn` of the type `ty`, and
    with another result when one is given."""
    name = re.search(r"(\w+)\s*\(", own)[1]
    inner = ", ".join("%s%s%s" % (t, "" if t.endswith("*") else " ", n)
                      for t, n in [(ty if n == pn else t, n) for t, n in params(own)])
    head = own[:own.index("(") + 1]
    if result is not None:
        head = result + ("" if result.endswith("*") else " ") + name + "("
    return head + inner + ")"


def passed_on(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with a value a function only passes on, between routines
    of the file, of the type the other end gives it: its chain saw the
    register go through, and the type it wrote would be extended again.

    A parameter the function hands to a routine that takes a pointer, and
    returns, is that pointer, and so is the result, where no caller takes
    it as an integer.  One it only hands on is `unsigned int` or `int` as
    the routine takes it.  A routine's result a function only hands on, or
    compares with 0, is of the routine's own type there, and so is the
    parameter of the routine of another file it goes to."""
    codes, names = dict(members), {n for n, _c in members}
    for _turn in range(4 * len(members)):
        protos = {n: definition(n, c) for n, c in codes.items()}
        file_takes = {n: [" ".join(t.split()) for t, _pn in params(own)]
                      for n, own in protos.items()}
        results = {n: " ".join(own[:own.index(n + "(")].split()) for n, own in protos.items()}
        seen = collections.defaultdict(set)     # what the callers take each result as
        for name, code in codes.items():
            for found in EXTERN_RESULT.finditer(code):
                if found[2] in names and found[2] != name:
                    seen[found[2]].add(" ".join(found[1].split()))
        for name, code in codes.items():
            own = protos[name]
            head, _own, body = code.partition(own)
            syntax = body_text.outside_literals(body)
            takes = {m[2]: [" ".join(t.split()) for t in m[3].split(",")]
                     for m in re.finditer(PLAIN_EXTERN, code, re.M) if m[2] not in names}
            takes.update(file_takes)
            sites = handed(syntax, takes, set(takes) - {name})

            def uses(what: str) -> int:
                return len(re.findall(r"\b%s\b" % what, syntax))
            given = [syntax[a:b].strip() for a, b in returns(syntax)]
            changed = None
            for t, pn in params(own):
                t, at = " ".join(t.split()), sites.get(pn, [])
                ways = [ty for c, _k, ty in at if c in names]
                if t not in WORD or not ways or len(ways) != len(at):
                    continue
                pointers = [ty for ty in ways if ty.endswith("*")]
                if pointers and given and set(given) == {pn} and results[name] in WORD \
                        and uses(pn) == len(at) + len(given) \
                        and all(r.endswith("*") or r == "void" for r in seen[name]):
                    changed = head + retyped(own, pn, pointers[0], pointers[0]) + body
                elif uses(pn) == len(at) and set(ways) <= set(WORD) - {t}:
                    changed = head + retyped(own, pn, ways[0]) + body
                if changed:
                    break
            if changed is None:
                for m in re.finditer(r"^( +)((?:unsigned )?int) (\w+) = (\w+)\(", syntax, re.M):
                    ty, var, at = results.get(m[4]), m[3], sites.get(m[3], [])
                    if m[4] == name or ty not in WORD or ty == m[2] or not at:
                        continue
                    tests = len(re.findall(r"\b%s [!=]= 0\b" % var, syntax))
                    if uses(var) != 1 + len(at) + tests or any(w not in WORD for _c, _k, w in at):
                        continue
                    changed = code[:len(code) - len(body)] + body[:m.start(2)] + ty + body[m.end(2):]
                    for callee, k, _way in at:
                        for found in re.finditer(PLAIN_EXTERN, changed, re.M):
                            if found[2] == callee and callee not in names:
                                types = [x.strip() for x in found[3].split(",")]
                                types[k] = ty
                                changed = changed.replace(found[0], found[0].replace(
                                    "(%s)" % found[3], "(%s)" % ", ".join(types)), 1)
                                break
                    break
            if changed is not None and changed != code:
                codes[name] = changed
                break
        else:
            break
    return [(n, codes[n]) for n, _c in members]


def as_handed(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with an integer parameter of a routine of the file as its
    callers extend it: one that hands it a value it computes, or a
    pointer, shows whether the parameter has a sign, where the routine's
    own code may read either."""
    names = {n for n, _c in members}
    protos = {n: params(definition(n, c)) for n, c in members}
    shown: dict[tuple[str, int], set[str]] = collections.defaultdict(set)
    for name, code in members:
        syntax = body_text.outside_literals(code.partition(definition(name, code))[2])
        own = {pn for _t, pn in protos[name]}
        takes = {m[2]: [" ".join(t.split()) for t in m[3].split(",")]
                 for m in EXTERN_TYPES.finditer(code) if m[2] in names and m[2] != name}
        for callee, lo, hi in calls(syntax, set(takes)):
            for k, arg in enumerate(arguments(syntax, lo, hi)[:len(takes[callee])]):
                if arg not in own and not re.fullmatch(r"-?\d\w*|r\d+", arg):
                    shown[callee, k].add("unsigned int" if takes[callee][k].endswith("*")
                                         else takes[callee][k])
    out = []
    for name, code in members:
        for k, (t, pn) in enumerate(protos[name]):
            types = shown[name, k]
            if t.strip() in WORD and len(types) == 1 and types <= set(WORD) - {t.strip()}:
                own, new = definition(name, code), min(types)
                head, _own, body = code.partition(own)
                if re.search(r"^ +%s x\d+ = %s;" % (t.strip(), pn), body, re.M):
                    # the variable that starts at it, and those of its sums
                    body = re.sub(r"^( +)%s (?=x\d+(?: = [^;]*)?;)" % t.strip(),
                                  lambda m: m[1] + new + " ", body, flags=re.M)
                code = head + retyped(own, pn, new) + body
        out.append((name, code))
    return out


def joined(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes of one file's functions, each seen by the others as it is."""
    members = viewed(one_object(shared_objects(one_result(members))))
    return handed_on(passed_on(as_handed(kin(filled(ignored(pointed(
        results_passed(members))))))))


INTEGERS = ("signed char", "unsigned char", "_Bool", "short", "unsigned short", "int",
            "unsigned int")


def settled(seen: list[tuple[str, tuple, tuple, bool]]) -> tuple[str, tuple] | None:
    """The one prototype for declarations of a routine that differ, each
    (result, argument types, which are 0, whether each call hands a string
    last of the arguments all the declarations have), or None: by the rule
    the calls of one function follow (`ppu_lift.agreeing`); else with the
    arguments of the shortest one and `...` where that last one is a
    format, or where one of them has it; else with a pointer, or the type most of them have, for
    integers of 32 bits - a result narrower than an `int` is an `int`'s."""
    agreed = seen[0][:3]
    for new in seen[1:]:
        agreed = agreed and ppu_lift.agreeing(agreed, new[:3])
    if agreed:
        return agreed[0], tuple(agreed[1])
    # one that ends with `...` holds for those that name an argument there
    named = min((len(t) - 1 for _r, t, _z, _f in seen if t[-1:] == ("...",)), default=None)
    if named is not None:
        if any(len(t) < named or any(is_float(x) for x in t[named:]) for _r, t, _z, _f in seen):
            return None
        seen = [(r, t[:named], z[:named], f) for r, t, z, f in seen]
    shortest = min(len(t) for _r, t, _z, _f in seen)
    longer = any(len(t) > shortest for _r, t, _z, _f in seen)
    if longer and (not shortest or not all(f for _r, _t, _z, f in seen)
                   or any(is_float(x) for _r, t, _z, _f in seen for x in t[shortest:])):
        return None

    def common(types: list[str]) -> str | None:
        kinds = set(types)
        if len(kinds) == 1:
            return types[0]
        pointers = {t for t in kinds if t.endswith("*")}
        if any(t not in INTEGERS for t in kinds - pointers):
            return None
        if pointers:
            return pointers.pop() if len(pointers) == 1 else "char *"
        return max(sorted(kinds), key=types.count)
    results = [r for r, _t, _z, _f in seen if r != "void"]
    result = common(results) if results else "void"
    if result in INTEGERS and len(set(results)) > 1:
        result = "int"
    types = []
    for k in range(shortest):
        handed = [t[k] for _r, t, z, _f in seen if not z[k]] or [seen[0][1][k]]
        types.append(common(handed))
    if result is None or None in types:
        return None
    return result, tuple(types) + (("...",) if longer or named is not None else ())


def one_prototype(members: list[tuple[str, str]]) -> list[tuple[str, str]]:
    """The codes with a routine of another file that functions declare with
    several types declared once (`settled`), and each call whose result
    the function takes with another type - of such a routine, or of one
    of the file - converted to it.  The codes as they are where the
    declarations do not agree."""
    names = {n for n, _ in members}
    protos = {n: definition(n, c) for n, c in members}
    seen: dict[str, list[tuple]] = collections.defaultdict(list)
    lengths: dict[str, int] = {}
    for _name, code in members:
        for found in re.finditer(PLAIN_EXTERN, code, re.M):
            inner = found[3].strip()
            n = 0 if inner in ("", "void") else inner.count(",") + 1
            lengths[found[2]] = min(n, lengths.get(found[2], n))
    for _name, code in members:
        syntax = body_text.outside_literals(code)
        for found in re.finditer(PLAIN_EXTERN, code, re.M):
            result, callee, inner = found[1].strip(), found[2], found[3].strip()
            if callee in names:
                continue
            types = [] if inner in ("", "void") else [" ".join(t.split())
                                                      for t in inner.split(",")]
            handed = [arguments(syntax, lo, hi, code) for _c, lo, hi in calls(syntax, {callee})
                      if not found.start() <= lo < found.end()]
            zeros = tuple(bool(handed) and all(len(h) == len(types) and h[k] == "0"
                                               for h in handed) for k in range(len(types)))
            last = lengths[callee] - 1
            text = bool(handed) and last >= 0 and all(
                len(h) > last and h[last].startswith('"') for h in handed)
            seen[callee].append((found[0], (result, tuple(types), zeros, text)))
    agreed = {c: settled([new for _old, new in declared]) for c, declared in seen.items()
              if len({old for old, _new in declared}) > 1}
    out = []
    for name, code in members:
        views = []
        for callee, one in agreed.items():
            if one is None:
                continue
            text = "extern %s%s(%s);" % (one[0] + ("" if one[0].endswith("*") else " "), callee,
                                         ", ".join(one[1]) or "void")
            for found in re.finditer(PLAIN_EXTERN, code, re.M):
                if found[2] == callee:
                    views.append((callee, found[1].strip(), one[0]))
                    code = code.replace(found[0], text)
                    break
        for found in EXTERN_RESULT.finditer(code):
            if found[2] in names and found[2] != name:
                own = protos[found[2]]
                views.append((found[2], " ".join(found[1].split()),
                              " ".join(own[:own.index(found[2] + "(")].split())))
        for callee, mine, given in views:
            if mine != given and "void" not in (mine, given):
                code = converted(code, name, callee, mine)
        out.append((name, code))
    return out


def converted(code: str, name: str, callee: str, ty: str) -> str:
    """The code of `name` with each call of `callee` that is not all of a
    variable's value converted to the type `ty`."""
    head, own, body = code.partition(definition(name, code))
    syntax = body_text.outside_literals(body)
    for _c, lo, hi in reversed(calls(syntax, {callee})):
        at = syntax.rindex(callee, 0, lo)
        if re.search(r"[\w*] ?\w+ = $", syntax[:at]) and syntax[hi:hi + 2] == ");":
            continue
        call = "(%s)%s)" % (ty, body[at:hi])
        if re.match(r"\s*(?:->|\[|\.)", syntax[hi + 1:]):
            call = "(%s)" % call
        body = body[:at] + call + body[hi + 1:]
    return head + own + body


def clashing(members: list[tuple[str, str]]) -> set[str]:
    """The functions whose declaration of a routine of another file does
    not agree with that of most of the others."""
    members = one_prototype(one_structure(joined(
        [(n, HELPER.sub("", c)) for n, c in members])))
    seen: dict[str, dict[str, set[str]]] = collections.defaultdict(
        lambda: collections.defaultdict(set))
    names = {n for n, _ in members}
    for name, code in members:
        for found in re.finditer(PLAIN_EXTERN, code, re.M):
            if found[2] not in names:
                seen[found[2]][" ".join(found[0].split())].add(name)
    out = set()
    for ways in seen.values():
        kept = max(sorted(ways), key=lambda w: len(ways[w]))
        out |= {n for w, ns in ways.items() if w != kept for n in ns}
    return out


def compose(members: list[tuple[str, str]]) -> str:
    """The code of one file from its functions' codes, (name, code) in the
    order of their addresses: the structures declared first, each callee
    of another file declared once, the routines of the file declared from
    their definitions - without the hidden attribute: they are defined
    here -, then the inline tests of their results, then the functions."""
    inline = {found for _name, code in members for found in HELPER.findall(code)}
    members = [(n, HELPER.sub("", c)) for n, c in members]
    members = joined(members)
    members = untyped(one_prototype(one_structure(members)))
    names = {n for n, _ in members}
    fwd, decls, bodies = [], [], []

    def statements(code: str) -> list[str]:
        """The lines of a code, a declaration folded over several lines
        joined into one item."""
        lines, out, i = code.strip("\n").splitlines(), [], 0
        while i < len(lines):
            j = i
            if lines[i].startswith("extern "):
                while j + 1 < len(lines) and not lines[j].rstrip().endswith(";"):
                    j += 1
            out.append("\n".join(lines[i:j + 1]))
            i = j + 1
        return out

    def kept(code: str) -> list[str]:
        out = []
        for line in statements(code):
            callee = re.match(r"extern [^;(]*?\b(\w+)\s*\(", line)
            if callee and callee.group(1) in names:
                continue
            if re.fullmatch(r"struct \w+;", line):
                if line not in fwd:
                    fwd.append(line)
                continue
            out.append(line)
        return out
    codes = [kept(code) for _name, code in members]
    # the declarations each function's code begins with, once for the file
    for lines in codes:
        for line in lines:
            if line.strip() and not line.startswith("extern "):
                break
            # an object of a structure comes after it, where its function is
            if line.strip() and line not in decls and not re.match(
                    r"extern struct \w+ \w+(?:\[\])?;", line):
                decls.append(line)
    for lines in codes:
        body = [x for x in lines if x not in decls]
        bodies.append("\n".join(body).strip("\n"))
    protos = [definition(n, c) + ";" for n, c in members]
    # a prototype, a routine's or a callee's, comes before the structures
    # of the codes: each it names is declared first - a parameter may then
    # be of a structure not yet complete, the prototype being no definition
    for proto in decls + protos:
        for tag in re.findall(r"\bstruct (\w+)", proto):
            if "struct %s;" % tag not in fwd:
                fwd.append("struct %s;" % tag)
    tests = []
    for n, c in members:
        for kind in INLINE:
            if (n, kind) not in inline:
                continue
            own = definition(n, c)
            (t, _pn), *others = params(own) or [("void", "")]
            if others or t == "void":
                raise ValueError("an inline call of a routine that does not take one argument: " + own)
            t = t if t.endswith("*") else t + " "
            tests.append(INLINE[kind] % ((n, t, n) if kind == "valid" else
                                         (own[:own.index("(")][:-len(n)], n, t, n)))
    head = "\n".join(fwd + decls + protos) + "".join(tests)
    return head + "\n\n" + "\n\n".join(bodies) + "\n"


# ---------------------------------------------------------------- the members
class Member:
    """One function of a group: from a chain's match or from a file of
    src/text, whose text says what the function does (`does`)."""
    FIELDS = ("address", "name", "code", "size", "flags", "toc", "slots", "callees",
              "globals", "file", "match", "padding", "does", "file_toc", "literals", "compiler")

    def __init__(self, address: int, name: str, code: str, size: int, flags: str,
                 toc: int | None, slots: list[int], callees: list[tuple[str, int]],
                 globs: list[int], file: str | None = None, match: dict | None = None,
                 padding: int = 0, does: str = ""):
        self.address, self.name, self.code, self.size = address, name, code, size
        self.flags, self.toc, self.slots = flags, toc, slots
        self.callees, self.globals, self.file, self.match = callees, globs, file, match
        self.padding, self.does = padding, does
        self.file_toc = None    # the start of the file's own TOC it reads
        self.literals = {}      # its string literals: address -> text
        self.compiler = vb.MAIN_COMPILER    # the one that reproduces it

    def to_json(self) -> dict:
        return {k: getattr(self, k) for k in self.FIELDS}

    @classmethod
    def from_json(cls, d: dict) -> "Member":
        m = cls(d["address"], d["name"], d["code"], d["size"], d["flags"], d["toc"],
                d["slots"], [tuple(c) for c in d["callees"]], d["globals"])
        m.file, m.match, m.padding, m.does = d["file"], d["match"], d["padding"], d["does"]
        m.file_toc = d.get("file_toc")
        m.compiler = d.get("compiler", vb.MAIN_COMPILER)
        m.literals = {int(g): t for g, t in d.get("literals", {}).items()}
        return m


def flag_text(flags: list[str]) -> str:
    """The flags of a file's header, without the claim's own option, the one
    every file in C++ has, and the one only a vtable shows."""
    return " ".join(f for f in flags
                    if f not in (vb.FUNCTION_SECTIONS, NO_EXCEPTIONS, NO_RTTI))


def in_language(members: list[Member], text: str, in_c: set[int] = frozenset(),
                held: set[int] = frozenset(), reports: str = "") -> tuple[str, str]:
    """The suffix and the text of a file: in C++ where the game's own files
    are (ppu_language), unless `in_c` names its first function or a
    statement is not read.  `held` names those that keep a joined test in a
    `bool` before its `if`, and `reports` the routine whose call reports a
    failed check, each then an assertion (ppu_cxx.checks)."""
    first = members[0].address
    if first in in_c or not all(ppu_language.is_cplusplus(m.address) for m in members):
        return ".c", text
    head, sep, code = text.partition("*/")
    code = ppu_cxx.cplusplus(ppu_cxx.unfolded(code))
    if code is None:
        return ".c", text
    if first not in held:
        code = ppu_cxx.conditions(code)
    if reports:
        code = ppu_cxx.checks(code, reports)
    head = re.sub(r"(?<= )%s\b" % vb.FUNCTION_SECTIONS,
                  "%s %s" % (NO_EXCEPTIONS, vb.FUNCTION_SECTIONS), head, count=1)
    return ".cpp", head + sep + code


def addresses(path: str | None) -> set[int]:
    """A JSON list of addresses, or none."""
    if not path:
        return set()
    with open(path, encoding="utf-8") as handle:
        return {int(x, 16) for x in json.load(handle)}


class Inputs:
    """What `drafts` reads: the matches, the claims, the listing."""

    def __init__(self, args: argparse.Namespace):
        self.matches = {}
        self.dis = {}
        for work in args.sources:
            with open(os.path.join(work, "matches.json"), encoding="utf-8") as handle:
                for k, m in json.load(handle).items():
                    self.matches.setdefault(int(k, 16), m)
            with open(os.path.join(work, "disasm.json"), encoding="utf-8") as handle:
                self.dis.update(json.load(handle))
        self.sizes = {int(r["address"], 16): int(r["size"]) for r in lb.read_todo(args.todo)}
        self.elf = lb.load_elf(args.disc)
        self.target = ppu_lift.Target(self.elf)
        self.writable = lb.writable_data(self.elf, set(self.target.bases.values()))
        self.held = lb.toc_words(self.elf, set(self.target.bases.values()))
        self.table = lb.read_table()
        claims, _problems = vb.read_claims(args.src)
        self.claims = collections.defaultdict(list)
        for c in claims:
            self.claims[c.file].append(c)
        self.claimed = {c.disc: c for c in claims}
        self.units = {}
        self.src = args.src

    def alias(self, a: int) -> str:
        t = self.table.get(a)
        return t[1] if t and t[1] != "-" else "sub_%X" % a

    def member(self, a: int) -> tuple[Member | None, str]:
        """The function at `a` as a member of a group, or None and why."""
        if a in self.claimed:
            c = self.claimed[a]
            if c.package is not None:
                return None, "a function claimed in the package"
            if len(self.claims[c.file]) > 1 or c.symbol and not c.file.endswith(".cpp"):
                return self.of_unit(c)
            text = lb.read_as_c(os.path.join(self.src, c.file))
            if text is None:
                return None, "a function in C++ that C does not have"
            code = text.partition("*/")[2]
            found = re.search(DEFINED, code, re.M)
            if not found:
                return None, "a file whose definition the tool does not read"
            name = found.group(1)
            code = one_line(name, code)
            callees = sorted(((k, v[0]) for k, v in c.callees.items()
                              if not k.startswith("g_")), key=lambda kv: kv[1])
            globs = sorted(v[0] for k, v in c.callees.items() if k.startswith("g_"))
            does = sections(text).get("What the code does", "")
            if c.strings or c.descriptors:
                return None, "a function with strings or a function's address"
            member = Member(a, name, code, c.size, flag_text(c.flags), c.toc.get("disc"),
                            self.read_slots(a, c.size, c.toc["disc"]) if "disc" in c.slot else [],
                            callees, globs, file=c.file, does=does)
            member.file_toc, member.compiler = c.file_toc.get("disc"), c.compiler
            return member, ""
        m = self.matches.get(a)
        if m is None:
            return None, "a routine no chain matched"
        if a in self.table:
            return None, "a function the package table places"
        if ppu_language.is_cplusplus(a):
            # its file is in C++ whole
            m = dict(m, code=m["code"].removeprefix(ppu_cxx.MARK))
        if ppu_handles.is_cplusplus(m["code"]):
            return None, "a function in C++"
        name = self.alias(a)
        code = m["code"].replace("{fn}", name)
        code = re.sub(r"\{callee:([0-9A-F]+)\}", lambda x: self.alias(int(x.group(1), 16)), code)
        globs = sorted({int(g, 16) for g in re.findall(r"\bg_([0-9A-F]{8})\b", code)})
        # a string the code hands over is a literal of the file (lift_bodies)
        texts = {g: lb.literal(self.elf, g) for g in globs
                 if not any(lo <= g < hi for lo, hi in self.writable)}
        texts = {g: t for g, t in texts.items() if t is not None}
        texts.update((g, b"") for g in globs
                     if g not in texts and lb.empty_string(self.elf, g, code))
        if texts:
            code = lb.with_literals(code, texts)
            if code is None:
                return None, "a reference outside a single string literal"
            if any(lb.names_a_machine(t.decode()) for t in texts.values()):
                return None, "a string that names a path of one machine"
            globs = [g for g in globs if g not in texts]
        if any(not any(lo <= g < hi for lo, hi in self.writable)
               and lb.constant_object(self.elf, g, code, self.held) is None for g in globs):
            return None, "an address outside the writable data segment"
        pad = lb.padding(m, self.dis["%X" % a], a, self.sizes[a], self.elf)
        if pad is None:
            return None, "a section padding the disc does not have"
        callees = [(self.alias(x), x) for x in ppu_lift.callees(m["code"])]
        member = Member(a, name, code, self.sizes[a] + pad, m["flags"], m["toc"], m["slots"],
                        callees, globs, match=m, padding=pad)
        member.file_toc = m.get("file_toc")
        member.compiler = m.get("compiler", vb.MAIN_COMPILER)
        member.literals = {g: t.decode() for g, t in texts.items()}
        return member, ""

    def of_unit(self, c) -> tuple[Member | None, str]:
        """A function of a file of several that this tool wrote."""
        if not c.file.startswith("unit_"):
            return None, "a function claimed by symbol"
        if c.strings or c.descriptors or c.bss:
            return None, "a function with strings or a function's address"
        if c.file not in self.units:
            text = lb.read_as_c(os.path.join(self.src, c.file))
            try:
                if text is None:
                    raise ValueError(c.file)
                self.units[c.file] = parted(text.partition("*/")[2]), said_of(
                    text, {x.symbol for x in self.claims[c.file]})
            except ValueError:
                self.units[c.file] = {}, {}
        codes, said = self.units[c.file]
        if c.symbol not in codes:
            return None, "a file whose definition the tool does not read"
        code = codes[c.symbol]
        words = set(re.findall(r"\w+", code))
        callees = sorted(((k, v[0]) for k, v in c.callees.items()
                          if not k.startswith("g_") and k in words), key=lambda kv: kv[1])
        globs = sorted(v[0] for k, v in c.callees.items() if k.startswith("g_") and k in words)
        flags = [f for f in c.flags if f != NO_UNIT]
        member = Member(c.disc, c.symbol, code, c.size, flag_text(flags), c.toc.get("disc"),
                        self.read_slots(c.disc, c.size, c.toc["disc"])
                        if "disc" in c.slot or "disc" in c.slots else [],
                        callees, globs, file=c.file, does=said.get(c.symbol, ""))
        member.file_toc, member.compiler = c.file_toc.get("disc"), c.compiler
        return member, ""

    def read_slots(self, a: int, size: int, toc: int) -> list[int]:
        """The slots of the TOC entries the code at `a` reads (`lwz` or
        `lfs` from r2), in the order the code first reads them.  The words
        are the disc's: a claimed function need not be in a listing."""
        out = []
        code = self.elf.read_vaddr(a, size)
        for (word,) in struct.iter_unpack(">I", code[:size - size % 4]):
            if word >> 26 in (32, 48) and (word >> 16) & 31 == 2:
                slot = toc + (word & 0xFFFF) - ((word & 0x8000) << 1)
                if slot not in out:
                    out.append(slot)
        return out

    def file_runs(self) -> dict[int, list[int]]:
        """For each file's own TOC, its functions joined from the first on,
        in the order of their addresses, as far as each is available."""
        files = collections.defaultdict(list)
        for k, rows in self.dis.items():
            start = ppu_lift.file_toc_of(rows, int(k, 16), self.target)
            if start is not None:
                files[start].append(int(k, 16))
        runs = {}
        for start, fs in files.items():
            run = []
            for a in sorted(fs):
                m, _why = self.member(a)
                if m is None or m.file_toc != start:
                    break
                run.append(a)
            runs[start] = run
        return runs


def forward_tail_calls(members: list[Member], elf: PpuElf) -> None:
    """A lone relative branch forwards every argument and the return value.
    Recover its prototype from the local destination, including through a
    chain of such wrappers. A cycle supplies no independent prototype."""
    by_address = {m.address: m for m in members}
    targets = {}
    for m in members:
        if m.size != 4:
            continue
        word = int.from_bytes(elf.read_vaddr(m.address, 4), "big")
        dest = ppu_lift.branch_target(word, m.address)
        if word >> 26 == 18 and word & 3 == 0 and dest in by_address:
            targets[m.address] = dest
    for address, dest in targets.items():
        visited = {address}
        end = dest
        while end in targets and end not in visited:
            visited.add(end)
            end = targets[end]
        if end in visited:
            continue
        wrapper, callee = by_address[address], by_address[end]
        proto = definition(callee.name, callee.code)
        symbol = re.search(r"\b%s(?=\()" % re.escape(callee.name), proto)
        result = "" if proto[:symbol.start()].strip() == "void" else "return "
        signature = proto[:symbol.start()] + wrapper.name + proto[symbol.end():]
        args = ", ".join(name for _, name in params(proto))
        wrapper.does = ("It forwards its arguments and return value to `%s` "
                        "with a single relative branch." % by_address[dest].name)
        wrapper.code = "%s\n{\n    %s%s(%s);\n}\n" % (
            signature, result, by_address[dest].name, args)


def file_compiler(members: list[Member]) -> str:
    """The compiler of the file: the second when a member needs it - the
    gate then says whether it reproduces the others too."""
    return (vb.SECOND_COMPILER if any(m.compiler == vb.SECOND_COMPILER for m in members)
            else vb.MAIN_COMPILER)


def draft_text(members: list[Member], flags: str) -> str:
    """A draft: the claim of each function, the fields of the file once."""
    names = {m.name for m in members}
    lines = ["/*"]
    for m in members:
        lines += [" * Symbol   : `%s`" % m.name, " * Address  : 0x%08X" % m.address,
                  " * Extent   : 0x%08X .. 0x%08X (%d bytes, %d instructions)"
                  % (m.address, m.address + m.size, m.size, m.size // 4)]
    toc, slots = file_toc(members)
    if slots and entries_apart(members):
        listed = body_text.slot_list(slots, len(" * Slots    : "))
        lines += [" * TOC      : 0x%08X (disc)" % toc, " * Slots    : " + listed[0]] + listed[1:]
        lines[-1] += " (disc)"
    elif slots:
        lines += [" * TOC      : 0x%08X (disc)" % toc, " * Slot     : 0x%08X (disc)" % slots[0]]
    for alias, x in file_callees(members, names):
        lines.append(" * Callee   : `%s`, at 0x%08X (disc)" % (alias, x))
    for g in sorted({g for m in members for g in m.globals}):
        lines.append(" * Global   : `g_%08X`, at 0x%08X (disc)" % (g, g))
    if file_strings(members) is not None:
        lines.append(" * Strings  : 0x%08X (disc)" % file_strings(members))
    start = file_toc_start(members)
    if start is not None:
        lines.append(" * File TOC : 0x%08X (disc)" % start)
    if file_compiler(members) != vb.MAIN_COMPILER:
        lines += body_text.compiler_lines(file_compiler(members))
    lines += [" * Flags    : %s %s" % (flags, vb.FUNCTION_SECTIONS), " */", ""]
    return "\n".join(lines) + "\n" + compose([(m.name, m.code) for m in members])


def file_toc(members: list[Member]) -> tuple[int | None, list[int]]:
    slots = sorted({s for m in members for s in m.slots})
    toc = next((m.toc for m in members if m.slots), None)
    return toc, slots


def file_literals(members: list[Member]) -> list[int]:
    """The addresses of the file's string literals."""
    return sorted({g for m in members for g in m.literals})


def file_strings(members: list[Member]) -> int | None:
    """Where the file's string literals start - the gate places its
    read-only data there and compares it -, or None when it has none, or
    when its TOC entries are placed each at its slot: then each string is
    placed at the address its entry holds (verify_bodies)."""
    found = file_literals(members)
    return min(found) if found and not entries_apart(members) else None


def entries_apart(members: list[Member]) -> bool:
    """Whether the gate places each TOC entry of the file at its own slot:
    when the entries do not follow each other, or when the code first
    reads them, function after function, in another order than the disc
    lays them (verify_bodies, the `Slots` line)."""
    order = list(dict.fromkeys(s for m in members for s in m.slots))
    return bool(order) and order != list(range(order[0], order[0] + 4 * len(order), 4))


def entries_gapped(members: list[Member]) -> bool:
    """Whether the TOC entries of the file do not follow each other."""
    slots = file_toc(members)[1]
    return any(b - a != 4 for a, b in zip(slots, slots[1:]))


def file_toc_start(members: list[Member]) -> int | None:
    """The start of the file's own TOC its functions read, or None."""
    return next((m.file_toc for m in members if m.file_toc is not None), None)


def file_callees(members: list[Member], names: set[str]) -> list[tuple[str, int]]:
    out = {}
    for m in members:
        for alias, x in m.callees:
            if alias not in names:
                out[alias] = x
    return sorted(out.items(), key=lambda kv: kv[1])


# the pair GCC writes for the static objects of a file: a routine that
# constructs them when its arguments are 1 and 0xFFFF (initialise, at the
# default priority), and a function that calls it with those values
STATIC_ROUTINE = re.compile(r"if \(p0 == 1 && p1 == 0xFFFF\)")
STATIC_CALL = re.compile(r"\(1, \(unsigned short\)-1\);")


def static_pair(members: list[Member]) -> bool:
    return len(members) == 2 and bool(STATIC_ROUTINE.search(members[0].code)) and \
        bool(STATIC_CALL.search(members[1].code))


def kind_of(members: list[Member]) -> str:
    """What the file is, for its row of src/README.md."""
    if static_pair(members):
        return "the construction of a file's static objects"
    return "%s functions of one source file" % body_text.num(len(members))


def unit_name(members: list[Member]) -> str:
    return "unit_%X" % members[0].address


# ---------------------------------------------------------------- drafts
def cmd_drafts(args: argparse.Namespace) -> int:
    inp = Inputs(args)
    in_c, held = addresses(args.in_c), addresses(args.held)
    edges = {a: local_callees(m["code"]) for a, m in inp.matches.items()
             if a not in inp.claimed}
    edges = {a: cs for a, cs in edges.items() if cs}
    # a function that joins a file already written joins all its functions
    joined = {inp.claimed[c].file for cs in edges.values() for c in cs if c in inp.claimed}
    whole = [[c.disc for c in inp.claims[f]] for f in joined if len(inp.claims[f]) > 1]
    left_out = {}
    if args.without:
        with open(args.without, encoding="utf-8") as handle:
            left_out = {int(a, 16): "a function the file's code does not reproduce"
                        for a in json.load(handle)}
    # the functions of a file that keeps its own TOC, each joined to the next
    for run in inp.file_runs().values():
        for a, b in zip(run, run[1:]):
            edges.setdefault(b, []).append(a)
    for file in whole:
        for a, b in zip(file, file[1:]):
            edges.setdefault(a, []).append(b)
            edges.setdefault(b, []).append(a)
    why, index = collections.Counter(), {}
    for k in range(len(ppu_lift.ALL_FLAG_SETS)):
        lb.clear(os.path.join(args.work, "f%d" % k))
        lb.clear(os.path.join(args.work, "u%d" % k))
    found, out = {}, {}
    for a in {x for e in edges.items() for x in (e[0], *e[1])}:
        found[a], reason = inp.member(a)
        if a in left_out or found[a] is None:
            out[a] = left_out.get(a, reason)
    for reason in out.values():
        why[reason] += 1
    left, todo = [], groups(edges)
    while todo:
        group = todo.pop()
        if any(a in out for a in group):
            todo += reduced(group, edges, out)
            continue
        by_name = {found[a].name: a for a in group}
        try:
            clash = clashing([(found[a].name, found[a].code) for a in group])
        except ValueError:
            clash = set()
        new = {by_name[n] for n in clash if not found[by_name[n]].file}
        if new:
            why["two declarations of one routine"] += len(new)
            out.update((a, "two declarations of one routine") for a in new)
            todo.append(group)
        else:
            left.append(group)
    for group in left:
        members = [found[a] for a in group]
        if all(m.file for m in members):
            continue
        if len({m.toc for m in members if m.slots}) > 1:
            why["two TOC bases"] += 1
            continue
        if len({m.file_toc for m in members if m.file_toc is not None}) > 1:
            why["two files' own TOCs"] += 1
            continue
        if entries_apart(members) and any(m.file_toc is not None for m in members):
            why["TOC entries placed each at its slot, with a file's own TOC"] += 1
            continue
        forward_tail_calls(members, inp.elf)
        name = unit_name(members)
        sets = {m.flags for m in members}
        # one function that needs the aliasing rule off has the file's flags
        sets |= {f + " " + ppu_lift.ALIASING for f in sets
                 if f + " " + ppu_lift.ALIASING in ppu_lift.ALL_FLAG_SETS}
        sets = sorted(sets, key=ppu_lift.ALL_FLAG_SETS.index)
        for flags in sets:
            k = ppu_lift.ALL_FLAG_SETS.index(flags)
            try:
                text = draft_text(members, flags)
                apart = draft_text(members, flags + " " + NO_UNIT)
            except ValueError:
                why["a definition the tool does not read"] += 1
                break
            for d, draft in (("f", text), ("u", apart)):
                suffix, draft = in_language(members, draft, in_c, held, args.reports)
                with open(os.path.join(args.work, "%s%d" % (d, k), name + suffix), "w",
                          encoding="utf-8", newline="\n") as handle:
                    handle.write(draft)
        else:
            index[name] = {"suffix": suffix, "in_c": members[0].address in in_c,
                           "held": members[0].address in held,
                           "reports": args.reports,
                           "members": [m.to_json() for m in members],
                           "sets": [ppu_lift.ALL_FLAG_SETS.index(f) for f in sets],
                           "replaces": sorted({m.file for m in members if m.file})}
            why["drafted"] += 1
    with open(os.path.join(args.work, "index.json"), "w", encoding="utf-8") as handle:
        json.dump(index, handle, indent=1)
    used = sorted({k for u in index.values() for k in u["sets"]})
    print("%d groups drafted, %d functions, %d of them claimed alone now; %s"
          % (len(index), sum(len(u["members"]) for u in index.values()),
             sum(len(u["replaces"]) for u in index.values()), dict(why)))
    for d in ["f%d" % k for k in used] + ["u%d" % k for k in used]:
        print("next: python tools/verify_bodies.py --disc-only --src %s --tsv %s"
              % (os.path.join(args.work, d), os.path.join(args.work, d + ".tsv")))
    return 0 if index else 1


# ---------------------------------------------------------------- pick
def read_gate(path: str) -> dict[str, list[dict]]:
    """file -> its rows of a gate TSV."""
    out = collections.defaultdict(list)
    if os.path.exists(path):
        with open(path, encoding="utf-8") as handle:
            for r in csv.DictReader(handle, delimiter="\t"):
                out[r["file"]].append(r)
    return out


def all_match(rows: list[dict], n: int) -> bool:
    return len(rows) == n and all(r["disc_result"].startswith("match") for r in rows)


def without_flag(text: str, flag: str) -> str | None:
    """The same file without one of its flags, or None when it has not."""
    head, sep, code = text.partition("*/")
    line = re.search(r"^ \* Flags    : (.*)$", head, re.M)
    if not line or flag not in line.group(1).split():
        return None
    kept = " ".join(f for f in line.group(1).split() if f != flag)
    return head[:line.start(1)] + kept + head[line.end(1):] + sep + code


def cmd_pick(args: argparse.Namespace) -> int:
    with open(os.path.join(args.work, "index.json"), encoding="utf-8") as handle:
        index = json.load(handle)
    gates = {(d, k): read_gate(os.path.join(args.work, "%s%d.tsv" % (d, k)))
             for d in "fu" for k in range(len(ppu_lift.ALL_FLAG_SETS))}
    chosen = os.path.join(args.work, "chosen")
    lb.clear(chosen)
    for f in FOLDERS + ("language",):
        lb.clear(os.path.join(args.work, "controls", f))
    picks, counts = {}, collections.Counter()
    for name, u in sorted(index.items()):
        file = name + u.get("suffix", ".c")
        # each set as it is, then each with the file's functions seen apart
        d, k = next(((d, k) for d in "fu" for k in u["sets"]
                     if all_match(gates[d, k].get(file, []), len(u["members"]))),
                    (None, None))
        if k is None:
            counts["no set of flags matches every function"] += 1
            continue
        shutil.copy(os.path.join(args.work, "%s%d" % (d, k), file), chosen)
        with open(os.path.join(chosen, file), encoding="utf-8") as handle:
            text = handle.read()
        if file.endswith(".cpp"):
            # the same statements compiled as C: a measure, not a control
            with open(os.path.join(args.work, "controls", "language", name + ".c"), "w",
                      encoding="utf-8", newline="\n") as handle:
                handle.write(lb.as_c(text))
            counts["language"] += 1
        found = lb.controls_of(text)
        for flag, folder in ((RENAME, "rename"), (ALIASING, "alias"), (FAST, "fast"),
                             (ppu_lift.MINIMAL_TOC, "minimal"), (NO_UNIT, "unit")):
            other = without_flag(text, flag)
            if other:
                found[folder] = other
        for folder, control in found.items():
            with open(os.path.join(args.work, "controls", folder, file), "w",
                      encoding="utf-8", newline="\n") as handle:
                handle.write(control)
            counts[folder] += 1
        picks[name] = dict(u, set=k, apart=d == "u")
    with open(os.path.join(args.work, "picks.json"), "w", encoding="utf-8") as handle:
        json.dump(picks, handle, indent=1)
    print("%d groups chosen; controls: %s" % (len(picks), dict(counts)))
    print("next: python tools/verify_bodies.py --disc-only --src %s --tsv %s" % (
        chosen, os.path.join(args.work, "chosen.tsv")))
    print("and each folder of %s, with --tsv <folder>.tsv" % os.path.join(args.work, "controls"))
    if counts["language"]:
        print("each must be refused but language, which only says what `write` writes of it")
    return 0 if picks else 1


# ---------------------------------------------------------------- write
FIELD_LINE = re.compile(r"(Target|Package|Symbol|Address|Extent|Callee|TOC|Slots?|Global|"
                        r"Compiler|Flags|Result) *: ")


def sections(text: str) -> dict[str, str]:
    """The sections of a file's header, by title, as plain text; the
    title paragraph is under ""."""
    head = text.partition("*/")[0]
    lines = [re.sub(r"^ \* ?", "", x) for x in head.splitlines()[1:]]
    out, title, buf = {}, "", []
    i = 2                                       # after the game's line and a blank
    while i < len(lines):
        if i + 1 < len(lines) and re.fullmatch(r"-+", lines[i + 1]) and lines[i]:
            out[title] = " ".join(" ".join(buf).split())
            title, buf = lines[i], []
            i += 2
            continue
        if not title and FIELD_LINE.match(lines[i]):
            out[""] = " ".join(" ".join(buf).split())
            title, buf = None, []
        elif title is not None:
            buf.append(lines[i])
        i += 1
    if title:
        out[title] = " ".join(" ".join(buf).split())
    return out


def describe(m: Member, inp: Inputs, code: str | None = None) -> tuple[str, str]:
    """(title, what it does) of one member, from its code in the file
    (`code`) or its own."""
    code = code or m.code
    if (m.file or m.does) and code == m.code:
        return "", m.does
    # a claimed file's header lists the callees out of the file alone
    named = {c[0] for c in m.callees}
    callees = list(m.callees) + [[n, int(n[4:], 16)] for n in dict.fromkeys(
        re.findall(r"^extern [^;(]*?\b(sub_[0-9A-F]+)\(", code, re.M)) if n not in named]
    meta = {"disc": m.address, "size": m.size, "code": code, "callees": callees,
            "globals": m.globals, "slots": m.slots, "flags": m.flags}
    # a claimed function the file changes is described again, from its code
    if m.match.get("branches") if m.match else re.search(r"\b(?:if|while|for|do)\b", code):
        title, does, _info = body_text.describe_branches(m.name, meta)
    else:
        lifted = ppu_lift.lift(inp.dis["%X" % m.address], m.address, inp.target)
        title, does, _info = body_text.describe(m.name, meta, lifted)
    return title, does


def differ(bad: int, n: int) -> str:
    """How many functions of a file a control changes, in words."""
    if bad == n:
        return "each of its functions differs" if n > 2 else "both its functions differ"
    return "%s of its %s functions differ%s" % (body_text.num(bad), body_text.num(n),
                                                 "s" if bad == 1 else "")


# a file of more functions than this says of its calls, and of what the
# gate prints, the sum and not each
MANY = 12


def routines_of(m: Member, names: set[str]) -> list[str]:
    """The routines of the file, `names`, that the function calls, or an
    inline function of the file calls for it."""
    body = body_text.outside_literals(m.code.partition(definition(m.name, m.code))[2])
    found = re.findall(r"\b(\w+?)(?:_valid|_get)?\s*\(", body)
    return sorted({n for n in found if n in names and n != m.name})


def called_most(members: list[Member]) -> str:
    """Which routines of the file its functions call, those with the most
    callers first, in words."""
    names = {m.name for m in members}
    count = collections.Counter(n for m in members for n in routines_of(m, names))
    most = sorted(count, key=lambda n: (-count[n], n))
    said = ["`%s`, which %s of them call%s" % (n, body_text.num(count[n]),
                                               "s" if count[n] == 1 else "") for n in most[:3]]
    others = len(most) - len(said)
    if others:
        said.append("%s other%s" % (body_text.num(others), "" if others == 1 else "s"))
    return "; ".join(said)


def unit_header(name: str, members: list[Member], flags: str, inp: Inputs,
                refused: dict[str, tuple[int, int]], language: str = "", tests: str = "") -> str:
    """The header comment of a written file; `language` is "" for one in C
    (body_text.language_said), `tests` what joins the tests its `if`s hold
    whole (ppu_cxx.joined), with "?" when its checks are assertions.  A
    `language` of "c" says why a file of the game's is not in C++."""
    stays = language == "c"
    language = "" if stays else language
    W = body_text.wrap
    names = {m.name for m in members}
    calls = ["`%s` calls `%s`" % (m.name, n) for m in members for n in routines_of(m, names)]
    start = file_toc_start(members)
    many = len(members) > MANY
    if calls and many:
        title = ("%s functions of one source file: routines of the file and the functions that "
                 "call them.  %s." % (body_text.num(len(members)).capitalize(),
                                      called_most(members)))
    elif calls:
        title = ("%s functions of one source file: %s, a routine of its own file."
                 % (body_text.num(len(members)).capitalize(), "; ".join(calls)))
    else:
        title = ("%s functions of one source file, which keeps a TOC of its own: "
                 "they read its first entries." % body_text.num(len(members)).capitalize())
    total = sum(m.size for m in members)
    lines = ["/*", " * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)", " *",
             " * " + W(title, 3), " *",
             " * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,",
             " *            rebuilt PPU ELF",
             " * Package  : not claimed.  " + W(
                 "The package is not run for these sources, and a match there is not claimed",
                 len(" * Package  : not claimed.  "), rest=" *            ")]
    for m in members:
        lines += [" * Symbol   : `%s`" % m.name, " * Address  : 0x%08X" % m.address,
                  " * Extent   : 0x%08X .. 0x%08X (%d bytes, %d instructions)"
                  % (m.address, m.address + m.size, m.size, m.size // 4)]
    for alias, x in file_callees(members, names):
        lines.append(" * Callee   : `%s`, at 0x%08X (disc)" % (alias, x))
    toc, slots = file_toc(members)
    apart = bool(slots) and entries_apart(members)
    if apart:
        listed = body_text.slot_list(slots, len(" * Slots    : "))
        listed[0] = " * Slots    : " + listed[0]
        listed[-1] += " (disc),"
        lines += [" * TOC      : 0x%08X (disc), the base the module descriptor" % toc,
                  " *            gives the functions"] + listed + [
                  " *            the slots of the %s TOC entries the file reads"
                  % body_text.num(len(slots))]
    elif slots:
        lines += [" * TOC      : 0x%08X (disc), the base the module descriptor" % toc,
                  " *            gives the functions",
                  " * Slot     : 0x%08X (disc), the first of the TOC entries the file"
                  % slots[0], " *            reads"]
    for g in sorted({g for m in members for g in m.globals}):
        lines.append(" * Global   : `g_%08X`, at 0x%08X (disc)" % (g, g))
    strings = file_strings(members)
    if strings is not None:
        lines.append(" * Strings  : 0x%08X (disc), the file's string literals" % strings)
    if start is not None:
        lines.append(" * File TOC : 0x%08X (disc), the file's own TOC (-mminimal-toc)" % start)
    lines += body_text.compiler_lines(file_compiler(members)) + [
              " * Flags    : " + W("%s %s%s" % (flags, NO_EXCEPTIONS + " " if language else "",
                                                vb.FUNCTION_SECTIONS),
                                   len(" * Flags    : "), rest=" *            ")]
    literals = file_literals(members)
    res = ("**byte-exact on the disc**, the target.  The %d bytes of the %s functions are "
           "reproduced at their addresses%s%s." % (
               total, body_text.num(len(members)),
               ", the linked TOC entries hold what the disc's hold at their slots and the "
               "linked strings are the disc's bytes at the addresses the entries hold"
               if apart and literals else
               ", and the linked TOC entries hold what the disc's hold at their slots"
               if apart else
               (", the linked TOC entry holds what the disc's holds at 0x%08X" if start
                is not None else ", and the linked TOC entries hold what the disc's hold "
                "from 0x%08X") % slots[0] if slots else "",
               " and the linked file's TOC is the disc's bytes at 0x%08X" % start
               if start is not None else ""))
    if strings is not None:
        res = res[:-1] + (" and the linked strings are the disc's bytes at 0x%08X." % strings
                          if start is None and not slots else
                          ", and the linked strings are the disc's bytes at 0x%08X." % strings)
    lines.append(" * Result   : " + W(res, len(" * Result   : "), rest=" *            "))
    lines += [" *", " * The proof", " * ---------", " * " + body_text.para(
        "The file is compiled once, each function in a section of its own, and linked once "
        "with each claimed function's section at its address, the callees and the globals "
        "at theirs%s; each function is compared with the disc's bytes%s:" % (
            ", the TOC entries at their slots and the TOC base at the disc's" if apart else
            ", the TOC entries from the slot and the TOC base at the disc's" if slots else "",
            ", and so are the entries" if slots else "")), " *",
        " *     python tools/verify_bodies.py --disc-only --tsv gate.tsv %s%s" % (
            name, ".cpp" if language else ".c")]
    for m in members[:2] if many else members:
        if apart:
            said = "disc: match: %d bytes at 0x%X, and its TOC entries at %s" % (
                m.size, m.address, ", ".join("0x%X" % x for x in slots))
            if literals:
                said += ", and its strings at " + ", ".join("0x%X" % x for x in literals)
            out, line = [], ""
            for word in said.split(" "):
                if line and len(line) + 1 + len(word) > 79:
                    out.append(line)
                    line = " *       " + word
                else:
                    line = (line + " " + word) if line else " *     " + word
            lines += out + [line]
            continue
        lines.append(" *     disc: match: %d bytes at 0x%X%s" % (
            m.size, m.address, ", and its TOC entries at 0x%X" % slots[0] if slots else ""))
        if start is not None:
            lines[-1] += ","
            lines.append(" *       and its file's TOC at 0x%X" % start)
        if strings is not None:
            lines[-1] += ","
            lines.append(" *       and its strings at 0x%X" % strings)
    if many:
        lines += [" *", " * " + body_text.para("and a line like these for each of the others.")]
    file_text = ("The call has no `nop` after it, and a call last in a function is a jump: "
                 "the compiler knew that the callee binds locally, which it does for a "
                 "function defined in the same file, and then never leaves the linker a TOC "
                 "to restore.  So the functions are written in one file, in the order of their "
                 "addresses, each routine declared before the first function that calls it; "
                 "`-ffunction-sections` puts each in a section of its own, which the gate "
                 "links at its address.  With the routine declared apart, in a file of its "
                 "own, the call is followed by a `nop`, and the function is longer.")
    if start is not None and not calls:
        file_text = ("The functions read their entries through a pointer to the file's own "
                     "TOC (`-mminimal-toc`, docs/ABI.md): the compiler writes the entries in "
                     "the order of their first use, function after function, and a function's "
                     "displacements count from the first.  So the functions are written in "
                     "one file, in the order of their addresses, from the first that reads "
                     "the file's TOC on, with every one that reads it between them; "
                     "`-ffunction-sections` puts each in a section of its own, which the gate "
                     "links at its address.  Written alone, a function after the first reads "
                     "its entries from the start of the file's TOC, and its displacements are "
                     "not the disc's.")
    elif start is not None:
        file_text += ("  The functions read their entries through a pointer to the file's "
                      "own TOC (`-mminimal-toc`, docs/ABI.md), whose entries the compiler "
                      "writes in the order of their first use, function after function: the "
                      "file holds every function that reads it from the first on, in the "
                      "order of their addresses.")
    if static_pair(members):
        file_text += ("  The pair is the one GCC writes for the static objects of a file: "
                      "`%s` constructs them when its arguments are 1 and `0xFFFF` - "
                      "initialise, at the default priority -, and `%s` calls it with those "
                      "values." % (members[0].name, members[1].name))
    lines += [" *", " * The file", " * --------", " * " + body_text.para(file_text)]
    lines += [" *", " * What the code does", " * ------------------"]
    in_file = dict(joined([(m.name, m.code) for m in members]))
    lines.append(body_text.bullets(["`%s`.  %s" % (m.name, describe(m, inp, in_file[m.name])[1])
                                    for m in members]))
    if slots and start is not None:
        lines += [" *", " * The TOC", " * -------", " * " + body_text.para(
            "The functions read one entry of the TOC, at 0x%08X: the pointer to the file's "
            "own TOC, 0x8000 past its start.  The compiler writes the file's entries in a "
            "section of the file's own (`.toc1`), a global's address on four bytes and a "
            "float on eight, its bits then four bytes of zeros; the link places it at "
            "0x%08X, the `File TOC` line, and the gate compares the linked bytes of the "
            "entry and of the file's TOC with the disc's." % (slots[0], start))]
    elif apart:
        lines += [" *", " * The TOC", " * -------", " * " + body_text.para(
            "The functions read %s entries of the TOC; %s.  The compiler writes a file's "
            "entries in the order of their first use, function after function, so %s.  "
            "The gate compiles the file to the compiler's assembly, gives each entry a "
            "section of its own and places it at the slot whose entry holds the same value "
            "on the disc, and compares the linked entries with the disc's; each one holds "
            "the address of what the code names." % (
                body_text.num(len(slots)),
                "they do not follow each other" if entries_gapped(members) else
                "they follow each other, but the code first reads them in another order "
                "than the disc lays them",
                "other functions of the game's file read the entries between them first"
                if entries_gapped(members) else "another function of the game's file reads "
                "one of them first, or the compiler's order of their first use is not the "
                "code's"))]
    elif slots:
        lines += [" *", " * The TOC", " * -------", " * " + body_text.para(
            "The functions read the TOC from the entry at 0x%08X on.  The compiler writes "
            "the entries of a file in the order of their first use, and the link lays them "
            "one after the other from the slot; the disc's entries follow each other the "
            "same way, and each one holds the address of what the code names." % slots[0])]
    hyp = []
    other = refused.get("compiler")
    if other:
        hyp.append("The compiler.  GCC %s, the compiler of the SDK's previous generation, is "
                   "the file's: the same file compiled with GCC 4.1.1, the one of the game's "
                   "own files, fails (docs/COMPILER.md, the second compiler; %s)."
                   % (vb.SECOND_COMPILER, differ(*other)))
    rename = refused.get("rename")
    if rename:
        hyp.append("The flag.  `-frename-registers` is the file's: the same file without it "
                   "fails (%s)." % differ(*rename))
    fast = refused.get("fast")
    if fast:
        hyp.append("The math.  `-ffast-math` is the file's: the same file without it fails "
                   "(%s)." % differ(*fast))
    level = refused.get("level")
    if level:
        hyp.append("The level.  `-O1` is the file's: the same file at `-O2` fails (%s)."
                   % differ(*level))
    minimal = refused.get("minimal")
    if minimal:
        hyp.append("The TOC.  `-mminimal-toc` is the file's: the same file without it fails "
                   "(%s)." % differ(*minimal))
    alias = refused.get("alias")
    if alias:
        hyp.append("The aliasing rule.  `-fno-strict-aliasing` is the file's: the same file "
                   "without it fails (%s)." % differ(*alias))
    unit = refused.get("unit")
    if unit:
        hyp.append("The functions one after the other.  `-fno-unit-at-a-time` is the "
                   "file's: the compiler then compiles each function of the file in turn and "
                   "does not use what it learns of a routine's code; the same file without it "
                   "fails (%s): there the compiler knows that a routine only reads memory, "
                   "and its caller reads before the call what the disc reads after it."
                   % differ(*unit))
    if language:
        hyp += [body_text.language_said(language, True), body_text.linkage_said(True)]
        hyp += [body_text.TESTS_JOINED] if "&&" in tests else []
        hyp += [body_text.CHECKS_JOINED] if "||" in tests else []
        hyp += [body_text.REPORTS] if "?" in tests else []
    elif stays:
        hyp.append(body_text.language_said("c", True))
    hyp.append("The file.  It holds the functions that show they share it; the game's file "
               "held others too, whose calls to these do not show it.  The order of the "
               "functions in it is their order on the disc.%s" % (
                   "  Those other functions read first the TOC entries that lie between "
                   "these functions'; the gate places the file's own entries at their slots."
                   if apart and entries_gapped(members) else
                   "  The disc lays the file's TOC entries in another order than the one in "
                   "which its code first reads them; what put them in that order - another "
                   "function of the game's file, or the compiler's order of their first use "
                   "- is not known, and the gate places each at its slot." if apart else ""))
    ordered = [m.name for m in members if m.match and "|order:" in m.match.get("key", "")]
    if ordered:
        hyp.append("The order of the stores.  %s writes stores in another order than the "
                   "code: the compiler's scheduler moves stores, and the source writes them in "
                   "an order that gives the retail one, which need not be the authors' order."
                   % body_text.listed(["`%s`" % n for n in ordered]))
    pairs = [(m.name, m.code) for m in members]
    shared = sorted(g for g in {g for _n, c in pairs for _s, g in STRUCT_ARRAY.findall(c)}
                    if len({s for _n, c in shared_objects(pairs)
                            for s, g2 in STRUCT_ARRAY.findall(c) if g2 == g})
                    < len({s for _n, c in pairs for s, g2 in STRUCT_ARRAY.findall(c)
                           if g2 == g}))
    pairs = shared_objects(one_result(pairs))
    seen = viewed(pairs)
    views = [n for (n, c), (_n, c2) in zip(pairs, seen)
             if definition(n, c) != definition(n, c2)]
    taken = pointed(seen)
    results = [n for (n, c), (_n, c2) in zip(seen, taken)
               if definition(n, c) != definition(n, c2)]
    wide = ignored(taken)
    widened = [n for (n, c), (_n, c2) in zip(taken, wide)
               if definition(n, c) != definition(n, c2)]
    full = filled(wide)
    named = [n for (n, c), (_n, c2) in zip(wide, full) if c != c2]
    handed = [n for (n, c), (_n, c2) in zip(full, handed_on(kin(full)))
              if definition(n, c) != definition(n, c2)]
    hyp.append("The types and the prototypes.  The widths of the loads and stores are the "
               "code's, and a pointer and a 32-bit integer often give the same bytes; the "
               "callees' prototypes are read from what the code hands over and uses.%s"
               % ("  A parameter %s hands unchanged to a routine of the file has the type "
                  "of the routine's parameter: as an integer, the compiler would extend it "
                  "at the call, which the disc does not do." % body_text.listed(
                      ["`%s`" % n for n in handed]) if handed else "")
               + ("  A routine of the file a caller hands more arguments than it reads - "
                  "%s - takes them all: a parameter the code does not read changes none of "
                  "its bytes, and %s does not let a call hand more arguments than the "
                  "definition takes." % (body_text.listed(["`%s`" % n for n in widened]),
                                         "C++" if language else "C")
                  if widened else "")
               + ("  A register a routine of the file reads and its caller does not set "
                  "before the call holds the caller's own parameter, unchanged: the calls "
                  "of %s name it, and the caller takes it when its own chain had not seen "
                  "it." % body_text.listed(["`%s`" % n for n in named]) if named else "")
               + ("  A pointer parameter of %s has the type its callers give it, which its "
                  "code reads only through a cast, as bytes or as the one field of a "
                  "structure: converted to another pointer type at the call, the address "
                  "of a local would be extended again, which the disc does not do."
                  % body_text.listed(["`%s`" % n for n in views]) if views else "")
               + ("  %s returns `void *`: each caller of the file takes its result as a "
                  "pointer, and an integer converted to a pointer in the caller is tested "
                  "as the integer, on which the compiler lays out the branch otherwise than "
                  "the disc." % body_text.listed(["`%s`" % n for n in results])
                  if results else "")
               + ("  The functions view %s through two structs; one file declares an "
                  "object once, so its struct has the members of both, at their offsets."
                  % body_text.listed(["`%s`" % g for g in shared]) if shared else ""))
    hyp.append("The names.  Each is an alias: it says the place on the disc, the target, "
               "where the function was found.")
    lines += [" *", " * What is still a hypothesis", " * --------------------------",
              body_text.bullets(hyp)]
    lines += [" *", " * Reopening condition", " * -------------------",
              " * The source is a match; it is promoted.  If the build's compiler or its",
              " * flags ever change, the comparison has to be run again before the bodies",
              " * are counted.", " */", ""]
    return "\n".join(lines)


def cmd_write(args: argparse.Namespace) -> int:
    with open(os.path.join(args.work, "picks.json"), encoding="utf-8") as handle:
        picks = json.load(handle)
    gate = read_gate(os.path.join(args.work, "chosen.tsv"))
    controls = {f: read_gate(os.path.join(args.work, "controls", f + ".tsv"))
                for f in FOLDERS}
    inp = Inputs(args)
    in_c = read_gate(os.path.join(args.work, "controls", "language.tsv"))
    mine_path = os.path.join(args.work, "written.json")
    mine = set()
    if os.path.exists(mine_path):
        with open(mine_path, encoding="utf-8") as handle:
            mine = set(json.load(handle))
    files, problems = [], []
    for name, u in sorted(picks.items()):
        n, file = len(u["members"]), name + u.get("suffix", ".c")
        if not all_match(gate.get(file, []), n):
            problems.append("%s: the gate does not match every function" % name)
            continue
        refused, kept = {}, True
        for folder, rows in controls.items():
            if not os.path.exists(os.path.join(args.work, "controls", folder, file)):
                continue
            got = rows.get(file, [])
            bad = sum(1 for r in got if not r["disc_result"].startswith("match"))
            if not got or not bad:
                problems.append("%s: the %s control is not refused" % (name, folder))
                kept = False
            refused[folder] = (bad, n)
        if not kept:
            continue
        members = [Member.from_json(d) for d in u["members"]]
        flags = ppu_lift.ALL_FLAG_SETS[u["set"]] + (" " + NO_UNIT if u.get("apart") else "")
        code, tests = compose([(m.name, m.code) for m in members]), ""
        language = "c" if u.get("in_c") else ""
        if file.endswith(".cpp"):
            if name + ".c" not in in_c:
                problems.append("%s: controls/language.tsv does not say what C gives" % name)
                continue
            language = "file" if all_match(in_c[name + ".c"], n) else "other"
            code = ppu_cxx.cplusplus(ppu_cxx.unfolded(code))
            if not u.get("held"):
                code, tests = ppu_cxx.conditions(code), ppu_cxx.joined(code)
            if u.get("reports"):
                plain, code = code, ppu_cxx.checks(code, u["reports"])
                tests += "?" if code != plain else ""
        text = unit_header(name, members, flags, inp, refused, language, tests) + "\n" + \
            body_text.style(code)
        long_lines = [line for line in text.splitlines() if len(line) > 79]
        if long_lines:
            problems.append("%s: a line over 79 columns" % name)
            continue
        files.append((file, members, text, refused))
    for p in problems:
        print("set aside: " + p)
    taken = [f for f, ms, *_ in files if os.path.exists(os.path.join(args.src, f))
             and os.path.splitext(f)[0] not in mine and f not in {m.file for m in ms}]
    if taken:
        print("error: %d files exist in %s, and this tool did not write them: %s"
              % (len(taken), args.src, ", ".join(taken[:5])), file=sys.stderr)
        return 2
    if args.dry:
        for _n, _m, text, _r in files[:2]:
            print(text)
        print("%d checked" % len(files))
        return 0
    rows, replaced, report = [], [], collections.Counter()
    for file, members, text, refused in files:
        with open(os.path.join(args.src, file), "w", encoding="utf-8",
                  newline="\n") as handle:
            handle.write(text)
        rows.append("| [`text/%s`](text/%s) | %s | %s | - "
                    "| %d | **byte-exact on the disc** |" % (
                        file, file, kind_of(members),
                        ", ".join("`0x%X`" % m.address for m in members),
                        sum(m.size for m in members)))
        replaced += {m.file for m in members if m.file} - {file}
        for folder, (bad, n) in refused.items():
            report[folder + " files"] += 1
            report[folder + " functions refused"] += bad
            report[folder + " functions"] += n
    with open(mine_path, "w", encoding="utf-8") as handle:
        json.dump(sorted(mine | {os.path.splitext(f)[0] for f, *_ in files}), handle, indent=0)
    with open(os.path.join(args.work, "rows.md"), "w", encoding="utf-8", newline="\n") as handle:
        handle.write("\n".join(rows) + "\n")
    with open(os.path.join(args.work, "replaced.json"), "w", encoding="utf-8") as handle:
        json.dump(sorted(replaced), handle, indent=0)
    print("%d written, %d functions, %d of them new; %d files of src/text are replaced "
          "(replaced.json); controls: %s" % (
              len(files), sum(len(m) for _n, m, *_ in files),
              sum(1 for _n, m, *_ in files for x in m if not x.file), len(replaced),
              dict(report)))
    return 0


# ---------------------------------------------------------------- main
def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    sub = parser.add_subparsers(dest="cmd", required=True)
    common = argparse.ArgumentParser(add_help=False)
    common.add_argument("--work", default=DEFAULT_WORK, help="the work directory")
    common.add_argument("--from", dest="sources", action="append", default=[],
                        help="a work directory of the lifter's chain, with matches.json")
    common.add_argument("--todo", default=lb.DEFAULT_TODO, help="the list tools/todo.py writes")
    common.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    common.add_argument("--src", default=vb.SRC, help="the directory of the accepted sources")
    sub.add_parser("drafts", parents=[common])
    sub.add_parser("pick", parents=[common])
    sub.choices["drafts"].add_argument(
        "--without", help="a JSON list of addresses to leave out, in hexadecimal")
    write = sub.add_parser("write", parents=[common])
    sub.choices["drafts"].add_argument(
        "--in-c", help="a JSON list of first functions whose files to write in C, for what the "
        "gate refuses in C++ (docs/COMPILER.md, the language of the game's files)")
    sub.choices["drafts"].add_argument(
        "--held", help="a JSON list of first functions whose files keep joined tests in a "
        "`bool` before the `if` (docs/COMPILER.md, a test and a call as one truth value)")
    sub.choices["drafts"].add_argument(
        "--reports", default="", help="the routine whose call reports a failed check: a C++ file "
        "writes each check as an assertion (docs/COMPILER.md, checks that report)")
    write.add_argument("--dry", action="store_true", help="print two files, write nothing")
    args = parser.parse_args(argv)
    if args.cmd in ("drafts", "write") and not args.sources:
        parser.error("give the chain's work directories with --from")
    os.makedirs(args.work, exist_ok=True)
    return {"drafts": cmd_drafts, "pick": cmd_pick, "write": cmd_write}[args.cmd](args)


if __name__ == "__main__":
    raise SystemExit(main())
