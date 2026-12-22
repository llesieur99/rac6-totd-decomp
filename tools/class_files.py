#!/usr/bin/env python3
"""Write the file of a C++ class: a method of its own the repository has
already, and the two destructors the compiler emits with it.

A class whose destructor is inline has its vtable and its destructors
emitted by the file that defines its key function, the first virtual
method that is not inline.  tools/class_bodies.py writes the classes
below such a class, and leaves that file unwritten; it also leaves a
class whose members have destructors.  This tool writes both.

The steps, in the order they are run (every path below is the default):

    python tools/class_files.py drafts
    python tools/verify_bodies.py --disc-only --src work/class_files/drafts/<k> \\
        --tsv work/class_files/drafts/<k>.tsv         (for each folder it lists)
    python tools/class_files.py pick
    python tools/verify_bodies.py --disc-only --src work/class_files/chosen \\
        --tsv work/class_files/chosen.tsv
    python tools/verify_bodies.py --disc-only --src work/class_files/controls/<folder> \\
        --tsv work/class_files/controls/<folder>.tsv  (for each folder it lists)
    python tools/class_files.py write

* `drafts` reads every destructor of the disc's vtables: the vtable
  pointers it stores, each at an offset of the object, and the
  destructors it calls (`events`).  They say what the class is made of:
  - its parent: of the two pointers stored at the start of the object,
    the one that is not the root's.  A class whose destructor stores the
    root's alone is directly below it, or below classes whose stores the
    compiler drops (`<class>_base`);
  - its members: a pointer stored at another offset is a member's, of the
    class named or of one below it (`<class>_member`), and a call with
    the address of a field destroys an object of a class known by its
    destructor only (`object_<address>`).
  The methods a class defines are those of its vtable its parent's does
  not hold, and that no nearer class's destructors follow in the code.
  One of them that a C file of src/text claims alone becomes the class's
  method: its body is the file's, its first parameter the object.  The
  new file replaces the C file.  A class with no such method is drafted
  with a destructor that is not inline, unless other classes derive from
  it.  What the code does not say - how many classes there are above a
  root's direct pointer, how deep a member's class is - is drafted each
  way, one folder of `drafts/` per way.
* `pick` keeps the first draft of each class the gate matched, declares
  the classes in `classes.h` once, with the parent the disc shows, and
  writes in `chosen/` the files with that header, and the files of
  src/text whose classes it declares anew.  The negative controls: the
  slots moved by one entry, the vtable an entry holds moved by four
  bytes, `operator delete` moved by four bytes, and, measured rather
  than required to fail, the flags without `-frename-registers` and
  without `-fno-strict-aliasing`.
* `write` checks the gate's results and writes the files of src/text,
  `classes.h`, the rows of src/README.md in `rows.md`, and in
  `replaced.json` the C files whose function a class file now claims:
  those are to be removed, with their rows, by whoever runs the tool.

Everything but the files of src/text stays in the work directory, which
git ignores: the drafts name addresses of the game's executable.

Exit status: 0, 1 when a step finds nothing to do, 2 on an error.
"""
from __future__ import annotations

import argparse
import collections
import itertools
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import body_text  # noqa: E402
import class_bodies as cb  # noqa: E402
import class_text  # noqa: E402
import todo  # noqa: E402
import verify_bodies as vb  # noqa: E402
from ppu_elf import PpuElf  # noqa: E402

DEFAULT_WORK = os.path.join(vb.ROOT, "work", "class_files")
BASE_FLAGS = ("-O2", "-falign-functions=4")
CLASS_FLAGS = ("-fno-rtti", "-fno-exceptions", "-ffunction-sections")
RENAME, ALIASING = "-frename-registers", "-fno-strict-aliasing"
CONTROLS = ("slot", "entries", "callee", "rename", "alias")
REQUIRED = ("slot", "entries", "callee")
MAX_WORDS = 256                 # the longest destructor read
MAX_WAYS = 96                   # the most drafts of one class
REAL = re.compile(r"class_[0-9A-F]+$")
VOLATILE = ["r0"] + ["r%d" % n for n in range(3, 13)]


# ---------------------------------------------------------------- the code
def events(mem, address: int, words: list[int]) -> list[tuple] | None:
    """What a destructor does, in order: ("store", offset, vtable), a
    vtable pointer stored at an offset of the object, and ("call", target,
    offset), a call whose first argument is the object's address plus an
    offset, None for another one.  None when the code does anything else."""
    toc = mem.toc.get(address)
    if toc is None:
        return None
    regs: list = [None] * 32
    regs[3] = ("this", 0)
    out: list[tuple] = []
    for i, w in enumerate(words):
        op, rt, ra = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        d = (w & 0xFFFF) - (0x10000 if w & 0x8000 else 0)
        if w == todo.BLR:
            return out
        if w == 0x60000000 or op == 62:                 # nop; std, stdu
            continue
        if op == 58:                                    # ld
            regs[rt] = None
        elif op == 31 and (w >> 1) & 0x3FF in (339, 467):   # mfspr, mtspr
            if (w >> 1) & 0x3FF == 339:
                regs[rt] = None
        elif op == 31 and (w >> 1) & 0x3FF == 444 and rt == (w >> 11) & 31:   # mr
            regs[ra] = regs[rt]
        elif op == 30 and w & 0xFFFF == 0x0020:         # clrldi ra, rs, 32
            regs[ra] = regs[rt]
        elif op == 14 and ra:                           # addi
            base = regs[ra]
            if rt != 1:
                regs[rt] = ("this", base[1] + d) if base and base[0] == "this" else None
        elif op == 32 and ra == 2:                      # lwz from the TOC
            value = mem.word(toc + d)
            regs[rt] = ("vtable", value - 8) if cb.is_vptr(mem, value) else None
        elif op == 36:                                  # stw
            base, value = regs[ra], regs[rt]
            if not base or base[0] != "this" or not value or value[0] != "vtable":
                return None
            out.append(("store", base[1] + d, value[1]))
        elif op == 18:                                  # b, bl
            li = w & 0x03FFFFFC
            target = address + 4 * i + (li - 0x04000000 if li & 0x02000000 else li)
            first = regs[3]
            out.append(("call", target, first[1] if first and first[0] == "this" else None))
            if not w & 1:
                return out
            for r in [0] + list(range(3, 13)):
                regs[r] = None
        else:
            return None
    return None


def shifted(evs: list[tuple], by: int) -> list[tuple]:
    """The events of a member at the offset `by` of the object."""
    return [(k, a + by, b) if k == "store" else (k, a, None if b is None else b + by)
            for k, a, b in evs]


class Tree:
    """The classes of the disc's vtables, as their destructors show them."""

    def __init__(self, mem, words: dict[int, list[int]]):
        """`words` gives the code of each function a vtable names."""
        self.mem, self.words = mem, words
        self.vtables = cb.vtables(mem)
        self.starts = sorted(self.vtables)
        self.slots = {}         # vtable -> the functions it names, destructors included
        for i, vt in enumerate(self.starts):
            end = self.starts[i + 1] if i + 1 < len(self.starts) else vt + 4096
            found, at = [], vt + 8
            while at < end and mem.word(at) in mem.code:
                found.append(mem.code[mem.word(at)])
                at += 4
            self.slots[vt] = found
        self.holders = collections.defaultdict(set)
        for vt, functions in self.slots.items():
            for f in functions[2:]:
                self.holders[f].add(vt)
        self.events = {}
        for vt, functions in self.slots.items():
            if len(functions) > 1:
                self.events[vt] = self.read(functions[0]) or self.without_delete(
                    self.read(functions[1]))
        self.parent: dict[int, int] = {}
        self.root: dict[int, int] = {}
        self.place()

    def read(self, address: int) -> list[tuple] | None:
        words = self.words.get(address)
        return events(self.mem, address, words) if words else None

    @staticmethod
    def without_delete(evs):
        return evs[:-1] if evs and evs[-1][0] == "call" and evs[-1][2] == 0 else None

    def real(self, target: int) -> int:
        """The routine a call reaches, through the stub it may name."""
        return cb.stub_target(self.mem, target) or target

    def place(self) -> None:
        first = {vt: [v for k, at, v in evs if k == "store" and at == 0 and v != vt]
                 for vt, evs in self.events.items() if evs is not None}
        for vt, stored in first.items():
            if len(stored) == 1:
                self.root[vt] = stored[0]
            elif len(stored) == 2:
                a, b = stored
                over, under = b in first.get(a, ()), a in first.get(b, ())
                if over and not under:
                    self.parent[vt], self.root[vt] = a, b
                elif under and not over:
                    self.parent[vt], self.root[vt] = b, a
            elif not stored and ("store", 0, vt) in self.events[vt]:
                self.root[vt] = vt
        self.derived = set(self.parent.values()) | {r for vt, r in self.root.items() if r != vt}

    def depth(self, vt: int) -> int:
        """How many classes the code names above `vt`."""
        up = self.above(vt)
        return 0 if up is None else 1 + self.depth(up)

    def above(self, vt: int) -> int | None:
        """The nearest class above `vt` the code names, or None."""
        up = self.parent.get(vt, self.root.get(vt))
        return None if up == vt else up

    def members(self, vt: int) -> list[tuple] | None:
        """The members of the class that have a destructor, by offset:
        (offset, "class", vtable) or (offset, "object", destructor).  None
        when its code is not read, or calls a destructor on the object
        itself."""
        evs = self.events.get(vt)
        if evs is None:
            return None
        rest = [(k, self.real(a), b) if k == "call" else (k, a, b) for k, a, b in evs]

        def take(theirs, by=0):
            for k, a, b in shifted(theirs or [], by):
                e = (k, self.real(a), b) if k == "call" else (k, a, b)
                if (b if k == "call" else a) != 0 and e in rest:
                    rest.remove(e)

        up = self.above(vt)
        if up is not None:
            take(self.events.get(up))
        out = []
        for k, a, b in list(rest):
            if k == "store" and a > 0 and (k, a, b) in rest:
                rest.remove((k, a, b))
                out.append((a, "class", b))
                take(self.events.get(b), a)
        for k, a, b in rest:
            if k == "call":
                if not b:
                    return None
                out.append((b, "object", a))
        return sorted(out)

    def defines(self, vt: int) -> list[int]:
        """The methods of the class's own file: its vtable's, not its
        parent's at the same slot, and followed by its destructors more
        closely than by those of another class that has them."""
        up = self.above(vt)
        theirs = self.slots.get(up, []) if up is not None else []
        out = []
        for i, f in enumerate(self.slots[vt][2:], 2):
            if (i < len(theirs) and theirs[i] == f) or f in out:
                continue
            after = [(min(self.slots[v][:2]) - f, v) for v in self.holders[f]
                     if len(self.slots[v]) > 1 and min(self.slots[v][:2]) > f]
            if after and min(after)[1] == vt:
                out.append(f)
        return out


# ---------------------------------------------------------------- C to C++
def plain(type_: str) -> str:
    return " ".join(type_.replace("const", "").replace("*", " * ").split())


def closed(text: str) -> bool:
    """Whether the first parenthesis of the text closes at its end."""
    depth = 0
    for i, ch in enumerate(text):
        depth += {"(": 1, ")": -1}.get(ch, 0)
        if depth == 0:
            return i == len(text) - 1
    return False


CAST = re.compile(r"\(((?:const |struct )?[\w ]+?\s*\*(?:const \*)?)\)")


class Types:
    """The types of the names a lifted body uses."""

    def __init__(self, before: str, params: list[tuple[str, str]], body: str):
        self.names = {n: plain(t) for t, n in params}
        local = r"^\s+(?:const )?((?:struct )?[\w ]+?\s*\**(?:const \*)?)\s*\b(\w+)(?= = |;)"
        for m in re.finditer(local, body, re.M):
            if m[1].strip() not in ("return", "goto"):
                self.names.setdefault(m[2], plain(m[1]))
        for m in re.finditer(r"^extern ([^;(]*?)\b(g_\w+)(\[[^;]*)?;", before, re.M):
            self.names[m[2]] = plain(m[1]) + (" *" if m[3] else "")
        self.routines = {}
        for m in re.finditer(r"^(?:extern )?([^;(={}\n]*?)\b(\w+)\(([^)]*)\)[^;{]*;", before, re.M):
            self.routines[m[2]] = (plain(m[1]), [" ".join(x.split()) for x in m[3].split(",")])

    def of(self, text: str) -> str | None:
        """The type of an expression, None when it is not read."""
        text = text.strip()
        while text.startswith("(") and closed(text):
            text = text[1:-1].strip()
        if re.fullmatch(r"-?(0x[0-9A-Fa-f]+|\d+)U?", text):
            return "int"
        if re.fullmatch(r"\w+", text):
            return self.names.get(text)
        m = CAST.match(text)
        if m:
            return plain(m[1])
        m = re.match(r"\*\s*\(([^()]*)\)", text)
        if m and plain(m[1]).endswith("*") and \
                not re.search(r" [-+*/&|<>] ", text[m.end():].split(")")[-1]):
            return plain(m[1])[:-1].strip()
        m = re.match(r"(\w+) \+ [\w x*()]+$", text)
        if m:
            return self.names.get(m[1])
        m = re.match(r"(\w+)\(", text)
        if m and m[1] in self.routines and closed(text[m.end() - 1:]):
            return self.routines[m[1]][0]
        return None


def argument_lists(body: str, routines: dict) -> list[tuple[int, list[str]]]:
    """Where the arguments of each call start, with the types it wants:
    calls of the routines declared, and calls through a pointer whose type
    is written at the call."""
    out = []
    for m in re.finditer(r"\b(\w+)\(", body):
        if m[1] in routines:
            out.append((m.end(), routines[m[1]][1]))
    for m in re.finditer(r"\(\*\)\(([^()]*)\)\)", body):
        depth, i = 1, m.end()
        while depth and i < len(body):
            depth += {"(": 1, ")": -1}.get(body[i], 0)
            i += 1
        if body[i:i + 1] == "(":
            out.append((i + 1, [" ".join(x.split()) for x in m[1].split(",")]))
    return sorted(out)


def converts(want: str, have: str | None) -> bool:
    """Whether C++ takes a value of the type `have` for the type `want`,
    a pointer or an integer, without a cast."""
    want = plain(want)
    if want.endswith("*"):
        return have == want
    return not (have or "").endswith("*") or want not in INTEGERS


INTEGERS = ("int", "unsigned int", "unsigned", "long", "unsigned long", "long long",
            "unsigned long long", "short", "unsigned short", "char", "unsigned char")


def with_casts(before: str, params: list[tuple[str, str]], body: str) -> str:
    """The body with the casts C++ wants: C converts a pointer to another
    pointer type, and an integer to a pointer, without one."""
    types = Types(before, params, body)
    # the innermost calls first, so that an argument that is a call is done
    done: set[tuple[int, str]] = set()
    while True:
        edit = None
        for first, want in argument_lists(body, types.routines):
            depth, i, start, k = 1, first, first, 0
            while depth and i < len(body):
                ch = body[i]
                depth += {"(": 1, ")": -1}.get(ch, 0)
                if (ch == "," and depth == 1) or depth == 0:
                    given = body[start:i]
                    if k < len(want) and given.strip() not in ("", "0") \
                            and not converts(want[k], types.of(given)) \
                            and not given.strip().startswith("(%s)" % want[k]):
                        lead = len(given) - len(given.lstrip())
                        inner = given.strip()
                        simple = re.fullmatch(r"[\w.>-]+|\w+\(.*\)", inner, re.S) or closed(inner)
                        edit = (start + lead, i, "(%s)%s" % (want[k], inner if simple
                                                              else "(%s)" % inner))
                        break
                    start, k = i + 1, k + 1
                i += 1
            if edit and (edit[0], edit[2]) not in done:
                break
            edit = None
        if not edit:
            break
        done.add((edit[0], edit[2]))
        body = body[:edit[0]] + edit[2] + body[edit[1]:]

    def declared(m: re.Match) -> str:
        have = types.of(m[3])
        if have is None or have == plain(m[1]) or m[3].startswith("(" + m[1].strip()):
            return m[0]
        value = m[3] if re.fullmatch(r"\w+|\*?\([^()]*\)\w+|\w+\([^()]*\)", m[3]) else "(%s)" % m[3]
        return "%s%s = (%s)%s;" % (m[1], m[2], m[1].strip(), value)

    def assigned(m: re.Match) -> str:
        want, have = types.names.get(m[2]), types.of(m[3])
        if not (want or "").endswith("*") or have != "int" or m[3].strip() == "0":
            return m[0]
        return "%s%s = (%s)%s;" % (m[1], m[2], want.replace(" *", "*").replace("*", " *", 1), m[3])

    body = re.sub(r"^( +)(\w+) = ([^;]*);", assigned, body, flags=re.M)
    return re.sub(r"(?<=    )((?:const )?(?:struct )?\w[\w ]*\*)(\w+) = ([^;]*);", declared, body)


def handed_on(before: str, params: list, body: str) -> tuple[str, list]:
    """An integer first parameter the body only hands to routines is the
    object: a pointer there, and in the routines' prototypes."""
    if not params or params[0][0].endswith("*"):
        return before, params
    name = params[0][1]
    uses, hits = len(re.findall(r"\b%s\b" % name, body)), 0
    for m in re.finditer(r"\b(\w+)\(([^()]*)\)", body):
        for k, given in enumerate(m[2].split(",")):
            if given.strip() != name:
                continue
            proto = re.search(r"^extern [^;(]*\b%s\(([^)]*)\)" % re.escape(m[1]), before, re.M)
            types = " ".join(proto[1].split()).split(",") if proto else []
            if k >= len(types):
                continue
            types[k] = (" " if k else "") + "char *"
            before = before[:proto.start(1)] + ",".join(types) + before[proto.end(1):]
            hits += 1
    return (before, [("char *", name)] + params[1:]) if hits == uses else (before, params)


class Method:
    """A function of src/text read as a method: what its file declares, its
    result, its parameters after the object, its body."""

    def __init__(self, text: str, symbol: str):
        self.head, _, code = text.partition("*/")
        m = re.search(r"^([A-Za-z_][^\n;{}=]*?)\b%s\s*\(([^)]*)\)\s*\n?\{" % re.escape(symbol),
                      code, re.M)
        if not m:
            raise ValueError("no definition of %s" % symbol)
        self.result = m[1].strip()
        params = []
        inner = " ".join(m[2].split())
        for p in inner.split(",") if inner not in ("", "void") else []:
            q = re.fullmatch(r"\s*(.*?)\s*\b(\w+)\s*", p)
            params.append((q[1], q[2]))
        before, body = code[:m.start()], code[m.end():]
        before, params = handed_on(before, params, body)
        self.body = with_casts(before, params, body).lstrip("\n")
        self.object = params[0] if params else None
        self.params = params[1:]
        self.before = re.sub(r"^extern (?=[^;(]*\()", "", before, flags=re.M).strip("\n")

    def field(self, label: str) -> list[tuple[str, int]]:
        return [(s, int(a, 16)) for s, a in
                re.findall(r"^ \* %-9s: `(\w+)`, at 0x(\w+)" % label, self.head, re.M)]

    def slots(self) -> set[int]:
        m = re.search(r"^ \* Slots? +: ((?:0x\w+(?:,\s*(?:\*\s*)?)?)+)", self.head, re.M)
        return {int(x, 16) for x in re.findall(r"0x(\w+)", m[1])} if m else set()

    def toc(self) -> int | None:
        m = re.search(r"^ \* TOC      : 0x(\w+)", self.head, re.M)
        return int(m[1], 16) if m else None

    def said(self) -> str:
        """What the file says the code does, in one paragraph."""
        m = re.search(r"^ \* What the code does\n \* -+\n(.*?)^ \* The extent\n", self.head,
                      re.M | re.S)
        if not m:
            return ""
        return " ".join(" ".join(line[2:] for line in m[1].splitlines()).split())


def mangle(cls: str, member: str, params: str) -> str:
    """The symbol of a method, with the substitutions of the C++ ABI: a
    type compound the name has already is written by its rank."""
    seen = [None]                   # the class itself is the first
    digits = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"

    def write(t: str) -> str:
        t = " ".join(t.replace("struct ", "").replace("*", " * ").split())
        if t in BUILTIN:
            return BUILTIN[t]
        if t.startswith("const ") and not t.endswith("*"):
            t = t[6:] + " const"
        elif t.startswith("const "):
            inner, _, stars = t[6:].partition(" *")
            t = inner + " const *" + stars
        if t in seen:
            k = seen.index(t)
            return "S_" if k == 0 else "S%s_" % digits[k - 1]
        if t.endswith("*"):
            out = "P" + write(t[:-1].strip())
        elif t.endswith(" const"):
            out = "K" + write(t[:-6])
        else:
            out = "%d%s" % (len(t), t)
        seen.append(t)
        return out

    listed = [p.strip() for p in params.split(",") if p.strip()]
    return "_ZN%d%s%d%sE%s" % (len(cls), cls, len(member), member,
                               "".join(write(p) for p in listed) or "v")


BUILTIN = dict(cb.BUILTIN, **{"signed char": "a", "long long": "x", "unsigned long long": "y",
                              "unsigned": "j"})


# ---------------------------------------------------------------- declarations
BLOCK = re.compile(r"(?:^/\*(?:(?!\*/).)*?\*/\n)?^class (\w+)(?: : public (\w+))? \{\n.*?^\};\n",
                   re.M | re.S)
DECLARED = re.compile(r"^    virtual (?!~)([^;(]*?)\b(\w+)\(([^)]*)\);", re.M)
HOLDS = re.compile(r"^    ((?:class|object)_\w+) m_[0-9a-f]+;", re.M)


class Declaration:
    """One class: its text, and what the text declares."""

    def __init__(self, text: str):
        m = BLOCK.search(text)
        self.text, self.name, self.base = text, m[1], m[2]
        self.methods = [(q[2], " ".join(q[3].split())) for q in DECLARED.finditer(text)]
        self.needs = [x for x in [self.base] + HOLDS.findall(text) if x]


def declaration(cls: str, base: str | None, methods_: list, fields: str, comment: str,
                inline: bool = True) -> str:
    """`methods_` holds (result, member, parameters)."""
    lines = ["/* %s */" % comment] if comment else []
    lines += ["class %s%s {" % (cls, " : public %s" % base if base else ""), "public:",
              "    virtual ~%s()%s" % (cls, " {}" if inline else ";")]
    lines += ["    virtual %s%s%s(%s);" % (r, "" if r.endswith("*") else " ", m, p)
              for r, m, p in methods_]
    return "\n".join(lines) + "\n" + fields + "};\n"


class Declarations:
    """The classes a file needs, by name; the shared header's to begin with."""

    def __init__(self, tree: Tree, blocks: dict[str, str]):
        self.tree = tree
        self.blocks = dict(blocks)
        self.ends: dict[str, int] = {}      # where a class's last known field ends
        self.objects: dict[str, int] = {}   # object class -> its destructor

    def get(self, cls: str) -> Declaration:
        return Declaration(self.blocks[cls])

    def chain(self, cls: str | None) -> list[str]:
        """The class and those above it."""
        out = []
        while cls:
            out.append(cls)
            cls = self.get(cls).base
        return out

    # ---- the layout
    def fields(self, members: list[tuple], at: int, ways) -> tuple[str, int]:
        """The declarations of the members from the offset `at`, and the
        offset after the last."""
        text, inside = "", None
        for k, (offset, kind, which) in enumerate(members):
            if offset == inside:
                continue
            if offset < at:
                raise ValueError("two members overlap")
            if offset > at:
                text += "    char pad_%x[0x%x];\n" % (at, offset - at)
            if kind == "class" and offset in getattr(ways, "nested", ()):
                inside = members[k + 1][0]
                cls = self.holder(which, members[k + 1][2], inside - offset, ways)
                size = (self.ends[cls] + 3) & ~3
            elif kind == "class":
                cls = self.member(which, ways(which, offset))
                size = (self.ends[cls] + 3) & ~3
            else:
                cls, size = "object_%X" % which, 1
                self.objects[cls] = which
                self.blocks.setdefault(cls, "/* its destructor is at 0x%08X */\nclass %s {\n"
                                       "public:\n    ~%s();\n};\n" % (which, cls, cls))
                self.ends[cls] = 1
            text += "    %s m_%x;\n" % (cls, offset)
            at = offset + size
        return text, at

    def with_fields(self, cls: str, fields: str) -> None:
        if fields and " m_" not in self.blocks[cls]:
            self.blocks[cls] = self.blocks[cls][:-len("};\n")] + fields + "};\n"

    # ---- the classes
    def top(self, vt: int, ways) -> str:
        """The root at `vt`."""
        cls = cb.name(vt)
        fields, self.ends[cls] = self.fields(self.tree.members(vt) or [], 4, ways)
        if cls not in self.blocks:
            functions = self.tree.slots[vt][2:]
            key = [("void", "method_%X" % functions[0], "")] if functions else []
            self.blocks[cls] = declaration(
                cls, None, key, "", "vtable at 0x%08X; %s" % (
                    vt, "its key function is its first method" if key else
                    "no virtual function but its destructors"))
        self.with_fields(cls, fields)
        return cls

    def member(self, vt: int, way: tuple[int, bool]) -> str:
        """The class of a member whose pointer is `vt`'s: `way` says how
        many classes below it, their stores dropped, and whether they have
        a key function."""
        depth, keyed = way
        base = self.ensure(vt, lambda _v, _o: way)
        key = [("void",) + m for m in self.get(base).methods[:1]] if keyed else []
        for k in range(1, depth + 1):
            cls = "%s_%s%s" % (cb.name(vt), "member" if keyed else "held", "" if k == 1 else k)
            if cls not in self.blocks:
                self.blocks[cls] = declaration(
                    cls, base, key, "", "a class below %s, the class of a member, whose own store "
                    "is dropped%s" % (cb.name(vt), "" if keyed else "; no key function"))
            self.ends[cls] = self.ends[base]
            base = cls
        return base

    def holder(self, vt: int, inner: int, at: int, ways) -> str:
        """The class of a member that has a member of its own at `at`."""
        base = self.top(vt, lambda _v, _o: ways.default)
        cls = "%s_holder%X" % (cb.name(vt), at)
        fields, self.ends[cls] = self.fields([(at, "class", inner)], self.ends[base],
                                             lambda _v, _o: ways.default)
        if cls not in self.blocks:
            key = [("void",) + m for m in self.get(base).methods[:1]]
            self.blocks[cls] = declaration(
                cls, base, key, fields, "a class below %s, the class of a member, with a member "
                "of its own; its own store is dropped" % cb.name(vt))
        return cls

    def ensure(self, vt: int, ways, direct: bool = False) -> str:
        """The class at `vt`, which others derive from, with the classes
        above it.  `direct` leaves no class between it and a root whose
        pointer alone its destructor stores."""
        tree, cls = self.tree, cb.name(vt)
        if tree.root.get(vt) == vt:
            return self.top(vt, ways)
        if vt in tree.parent:
            base = self.ensure(tree.parent[vt], ways, direct)
        elif vt in tree.root:
            top = self.top(tree.root[vt], ways)
            base = self.get(cls).base if cls in self.blocks else top if direct else cls + "_base"
            if base not in self.blocks:
                self.blocks[base] = declaration(base, top, [], "", "a base of %s, whose own "
                                                "store is dropped" % cls)
            self.ends.setdefault(base, self.ends[top])
        else:
            raise ValueError("the code does not place %s" % cls)
        fields, self.ends[cls] = self.fields(tree.members(vt) or [], self.ends[base], ways)
        if cls not in self.blocks:
            key, comment = self.own_key(vt, base)
            self.blocks[cls] = declaration(cls, base, [("void",) + m for m in key], "",
                                           "vtable at 0x%08X; %s" % (vt, comment))
        self.with_fields(cls, fields)
        return cls

    def own_key(self, vt: int, base: str) -> tuple[list, str]:
        """The method that keeps the class's vtable in one file: the first
        its vtable does not share with the class above."""
        functions, theirs = self.tree.slots[vt], self.tree.slots.get(self.tree.above(vt), [])
        for i in range(2, len(functions)):
            if i >= len(theirs) or theirs[i] != functions[i]:
                return [self.at_slot(base, vt, i)[:2]], "its key function is its first own method"
        # no slot differs, and the files of the classes below do not emit
        # its destructors: it has a key function all the same
        key = self.get(base).methods[:1]
        return key, "its key function's code is its parent's" if key else "no method of its own"

    def at_slot(self, base: str | None, vt: int, slot: int) -> tuple[str, str, bool]:
        """(member, parameters, whether a class above declares it) of the
        method at a slot of the vtable at `vt`."""
        for cls in self.chain(base):
            if REAL.match(cls):
                theirs = self.tree.slots[int(cls[6:], 16)]
                for member, params in self.get(cls).methods:
                    if slot < len(theirs) and theirs[slot] == int(member.split("_")[1], 16):
                        return member, params, True
        return "method_%X" % self.tree.slots[vt][slot], "", False

    # ---- what a file's vtables name
    def named(self, cls: str) -> list[tuple[str, int]]:
        """(symbol, descriptor) of the methods the vtable of `cls`, and
        those of the classes above it with no key function, name."""
        slot: dict[str, int] = {}
        final: dict[str, tuple] = {}
        out: list[tuple[str, int]] = []
        mem = self.tree.mem

        def all_of() -> list[tuple[str, int]]:
            return [(mangle(c, member, params), mem.word(vt + 8 + 4 * slot[member]))
                    for member, (c, params, vt) in final.items()]

        for c in reversed(self.chain(cls)):
            decl = self.get(c)
            if not REAL.match(c):
                if not decl.methods:
                    out += all_of()
                continue
            vt = int(c[6:], 16)
            for member, params in decl.methods:
                if member not in slot:
                    slot[member] = self.tree.slots[vt].index(int(member.split("_")[1], 16))
                final[member] = (c, params, vt)
        return list(dict.fromkeys(out + all_of()))

    def needed(self, cls: str) -> list[str]:
        """The class and those its declaration needs, each after its own."""
        done: list[str] = []

        def go(name: str) -> None:
            if name not in done:
                for other in self.get(name).needs:
                    go(other)
                done.append(name)

        go(cls)
        return done


class Header:
    """src/text/classes.h, cut into its classes."""

    def __init__(self, text: str):
        found = list(BLOCK.finditer(text))
        self.before = text[:found[0].start()] if found else text[:text.rfind("\n#endif")] + "\n"
        self.after = text[found[-1].end():] if found else text[text.rfind("\n#endif"):]
        self.blocks = {m[1]: m[0] for m in found}

    def text(self, tree: Tree, blocks: dict[str, str]) -> str:
        """The header with these classes, each after those it needs."""
        decls, order = Declarations(tree, blocks), []
        for cls in blocks:
            order += [c for c in decls.needed(cls) if c not in order]
        return self.before + "\n".join(blocks[c] for c in order) + self.after


def corrected(tree: Tree, blocks: dict[str, str]) -> tuple[dict[str, str], list[str]]:
    """The declared classes with the parent the disc shows: a class with
    two classes of its own above it, whose stores are dropped, is below a
    class of the disc, which was one of them.  Returns the names declared
    anew too."""
    decls = Declarations(tree, blocks)
    wrong, keyed = [], {}
    for cls in blocks:
        if not REAL.match(cls):
            continue
        vt = int(cls[6:], 16)
        parent = tree.parent.get(vt)
        if parent is None or decls.get(cls).base == cb.name(parent):
            continue
        wrong.append(cls)
        for name in (cls + "_base2", cls + "_base"):
            if name in blocks and decls.get(name).methods:
                keyed.setdefault(parent, decls.get(name).methods)
    out = {n: t for n, t in blocks.items()
           if n not in wrong and re.sub(r"_base\d*$", "", n) not in wrong}
    changed = list(wrong)
    fresh = Declarations(tree, out)
    for vt, methods in keyed.items():
        # the class between it and the root has a key function: the files
        # of the classes below do not emit its destructors
        cls = cb.name(vt)
        if vt in tree.parent:
            continue
        base = cls + "_base"
        if base not in out or not fresh.get(base).methods:
            fresh.blocks[base] = declaration(
                base, cb.name(tree.root[vt]), [("void",) + m for m in methods], "",
                "a base of %s, with a key function, whose own store is dropped" % cls)
            changed.append(cls)
    for cls in wrong:
        fresh.ensure(int(cls[6:], 16), lambda _v, _o: (1, True))
    return fresh.blocks, changed


# ---------------------------------------------------------------- drafts
class Way:
    """What the code does not say, for one draft."""

    def __init__(self, hidden: int = 0, direct: bool = False, view: str = "local",
                 rename: bool = False, members: tuple = (), default: tuple = (1, True),
                 nested: tuple = ()):
        self.hidden, self.direct, self.view, self.rename = hidden, direct, view, rename
        self.members, self.default, self.nested = dict(members), default, list(nested)

    def __call__(self, vt: int, offset: int) -> tuple[int, bool]:
        return self.members.get(offset, self.members.get(vt, self.default))


def nested(held: list[tuple]) -> tuple[int, ...]:
    """The members that hold the next one: of members of one class laid at
    a stride, those the next one follows more closely."""
    at = sorted((m[0], m[2]) for m in held)
    gaps = [(b[0] - a[0], a[0]) for a, b in zip(at, at[1:]) if a[1] == b[1]]
    if not gaps:
        return ()
    stride = collections.Counter(g for g, _a in gaps).most_common(1)[0][0]
    out: list[int] = []
    for gap, offset in gaps:
        if 3 * gap <= 2 * stride + 32 and offset - gap not in out:
            out.append(offset)
    return tuple(out)


def ways(tree: Tree, vt: int, shared: bool, method: bool) -> list[Way]:
    """The ways to draft the class, the plainest first."""
    held = [m for m in tree.members(vt) or [] if m[1] == "class"]
    up = tree.above(vt)
    while up is not None:
        held += [m for m in tree.members(up) or [] if m[1] == "class"]
        up = tree.above(up)
    kinds = list(dict.fromkeys(m[2] for m in held))
    depths = [(1, True), (2, True), (0, True), (1, False), (2, False)]
    if not kinds:
        picks = [()]
    elif len(kinds) <= 2:
        picks = [tuple(zip(kinds, c)) for c in itertools.product(depths, repeat=len(kinds))]
        picks.sort(key=lambda p: sum(depths.index(d) for _k, d in p))
    else:
        picks = [tuple((k, d) for k in kinds) for d in depths]
    if len(held) > 1 and len(kinds) == 1:
        # the last member, destroyed first, may be of a class of its own
        last = max(m[0] for m in held)
        picks += [((kinds[0], a), (last, b)) for a in depths for b in depths if a != b]
    inside = nested(held)
    parent = tree.parent.get(vt)
    between = [0] if vt in tree.parent or shared else [0, 1, 2]
    direct = [False, True] if parent is not None and parent not in tree.parent and \
        any(k == "call" for k, _a, _b in tree.events[vt] or []) else [False]
    out = [Way(h, d, v, r, p, nested=n) for p in picks for n in ([inside, ()] if inside else [()])
           for d in direct for h in between
           for v in (("local", "cast") if method else ("local",)) for r in (False, True)]
    return out[:MAX_WAYS]


class Draft:
    """One class file: the claims, the declarations and the code."""

    def __init__(self, tree: Tree, vt: int, decls: Declarations, way: Way,
                 method: Method | None, function: int | None, size: int, flags: list[str],
                 sizes: dict[int, int], claimed: set[int], shared: bool):
        self.tree, self.vt, self.decls, self.way = tree, vt, decls, way
        self.method, self.function, self.cls = method, function, cb.name(vt)
        cls, members = self.cls, tree.members(vt) or []
        base, end = self.base(shared)
        fields, _end = decls.fields(members, end, way)
        functions = tree.slots[vt]
        listed, code = [], ""
        if method:
            slot = functions.index(function)
            member, params, declared = decls.at_slot(base, vt, slot)
            signature, casts = self.signature(params, declared)
            self.member = member
            self.params = params if declared else ", ".join(t for t, _n in method.params)
            listed.append((method.result, member, self.params))
            if shared:
                # what the header declared stays, after the method defined here
                listed += [("void",) + m for m in Declaration(decls.blocks[cls]).methods
                           if m[0] != member]
            body = method.body
            if method.object:
                type_, name = method.object
                if way.view == "local":
                    casts.insert(0, "    %s%s%s = (%s)this;\n" % (
                        type_, "" if type_.endswith("*") else " ", name, type_))
                else:
                    body = re.sub(r"\b%s\b" % name, "((%s)this)" % type_, body)
            code = "%s%s%s::%s(%s)\n{\n%s%s" % (
                method.result, "" if method.result.endswith("*") else " ", cls, member,
                signature, "".join(casts), body)
            if method.before:
                code = 'extern "C" {\n%s\n}\n\n' % method.before + code
        else:
            code = "%s::~%s()\n{\n}\n" % (cls, cls)
        comment = ("vtable at 0x%08X; its key function is `%s`, which its file defines"
                   % (vt, self.member)) if method else ""
        self.block = declaration(cls, base, listed, fields, comment, inline=bool(method))
        decls.blocks[cls] = self.block
        self.code = code
        words = [w for w in flags if w not in BASE_FLAGS]
        if way.rename and RENAME not in words:
            words.insert(0, RENAME)
        self.flags = list(BASE_FLAGS) + words + list(CLASS_FLAGS)
        self.claims = [(mangle(cls, self.member, self.params), function, size, "")] if method else []
        self.claims += [(cb.mangle(cls, kind), a, sizes[a], cb.KIND_TEXT[kind])
                        for kind, a in zip(("D1", "D0"), functions[:2])
                        if a in sizes and a not in claimed]
        if len(self.claims) == bool(method):
            raise ValueError("no destructor left to claim")
        self.toc = tree.mem.toc[functions[0]]
        if method and method.toc() not in (None, self.toc):
            raise ValueError("the method has another TOC base")
        self.delete, self.callees = self.routines(functions)
        self.slots = set(method.slots()) if method else set()
        self.slots |= {slot for a in functions[:2] if a in tree.words
                       for slot in cb.toc_loads(tree.words[a], self.toc) or []}

    def base(self, shared: bool) -> tuple[str | None, int]:
        """The class it derives from, declared, and where its fields begin."""
        tree, decls, vt, cls = self.tree, self.decls, self.vt, self.cls
        if tree.root.get(vt) == vt:
            return None, 4
        if vt in tree.parent:
            base = decls.ensure(tree.parent[vt], self.way, self.way.direct)
            return base, decls.ends[base]
        if vt not in tree.root:
            raise ValueError("the code does not place the class")
        top = decls.top(tree.root[vt], self.way)
        if shared:
            base = decls.get(cls).base
            for name in decls.chain(base):
                decls.ends.setdefault(name, decls.ends[top])
            return base, decls.ends[top]
        base = top
        for k in range(self.way.hidden, 0, -1):
            name = cb.dropped_name(cls, k)
            decls.blocks[name] = declaration(name, base, [], "",
                                             "a base of %s, whose own store is dropped" % cls)
            decls.ends[name] = decls.ends[top]
            base = name
        return base, decls.ends[top]

    def signature(self, params: str, declared: bool) -> tuple[str, list[str]]:
        """The method's parameters as the file writes them, and the locals
        that give the body its own types when a class above declares them."""
        mine = self.method.params
        if not declared:
            return ", ".join("%s%s%s" % (t, "" if t.endswith("*") else " ", n)
                             for t, n in mine), []
        want = [p.strip() for p in params.split(",") if p.strip()]
        if len(want) < len(mine) or self.method.result != "void":
            raise ValueError("the class above declares another prototype")
        out, casts = [], []
        for k, t in enumerate(want):
            if k >= len(mine):
                out.append(t)
                continue
            name = "a%d" % k
            out.append("%s%s%s" % (t, "" if t.endswith("*") else " ", name))
            casts.append("    %s%s%s = (%s)%s;\n" % (
                mine[k][0], "" if mine[k][0].endswith("*") else " ", mine[k][1], mine[k][0], name))
        return ", ".join(out), casts

    def routines(self, functions: list[int]) -> tuple[int, list[tuple[str, int]]]:
        """Where the deleting destructor calls `operator delete`, and the
        destructors of members the two call, at the addresses they name."""
        tree = self.tree
        last = tree.read(functions[1])
        if not last or last[-1][0] != "call" or last[-1][2] != 0:
            raise ValueError("no call to operator delete")
        via = {tree.real(a): a for f in functions[:2] for k, a, _b in tree.read(f) or []
               if k == "call"}
        used = [c for name in self.decls.needed(self.cls) for c in HOLDS.findall(self.decls.blocks[name])
                if c in self.decls.objects]
        out = [("_ZN%d%sD1Ev" % (len(c), c), via.get(self.decls.objects[c], self.decls.objects[c]))
               for c in dict.fromkeys(used)]
        return last[-1][1], out

    def global_lines(self, decls: Declarations) -> list[tuple[str, int]]:
        """The symbols the link places: the vtables the destructors store,
        and the methods the file's vtables name and it does not define."""
        out = list(self.method.field("Global")) if self.method else []
        stored = dict.fromkeys(b for k, _a, b in self.tree.events[self.vt] if k == "store")
        out += [(cb.vtable_symbol(cb.name(v)), v) for v in stored]
        mine = self.claims[0][0] if self.method else None
        out += [g for g in decls.named(self.cls) if g[0] != mine]
        return list(dict.fromkeys(out))

    def claim_lines(self, decls: Declarations) -> list[str]:
        """The fields the gate reads."""
        out = []
        for symbol, address, size, what in self.claims:
            out += ["Symbol   : `%s`%s" % (symbol, ", " + what if what else ""),
                    "Address  : 0x%08X" % address,
                    "Extent   : 0x%08X .. 0x%08X (%d bytes, %d instruction%s)"
                    % (address, address + size, size, size // 4, "" if size == 4 else "s")]
        callees = (self.method.field("Callee") if self.method else []) + \
            [("_ZdlPv", self.delete)] + self.callees
        out += ["Callee   : `%s`, at 0x%08X (disc)" % c for c in dict.fromkeys(callees)]
        out += ["TOC      : 0x%08X (disc), the base the module descriptor" % self.toc,
                "           gives the functions"]
        slots = sorted(self.slots)
        if len(slots) == 1:
            out.append("Slot     : 0x%08X (disc), the TOC entry they read" % slots[0])
        else:
            listed = body_text.slot_list(slots, len(" * Slots    : "), " " * 11)
            listed[0] = "Slots    : " + listed[0]
            listed[-1] += " (disc),"
            out += listed + ["           the slots of the TOC entries they read"]
        out += ["Global   : `%s`, at 0x%08X (disc)" % g for g in self.global_lines(decls)]
        return out

    def flag_lines(self) -> list[str]:
        lines, line = [], "Flags    :"
        for word in self.flags:
            if len(line) + 1 + len(word) > 73:
                lines.append(line)
                line = " " * 10
            line += " " + word
        return lines + [line]

    def text(self, alone: bool, decls: Declarations | None = None, shared: bool = False,
             local: list[str] = ()) -> str:
        """The draft: with every class it needs, or, for src/text, with the
        shared header and the classes that are its own."""
        decls = decls or self.decls
        head = ["/*", " * Package  : not claimed"]
        head += [" * " + x for x in self.claim_lines(decls) + self.flag_lines()] + [" */", ""]
        return "\n".join(head) + "\n" + self.source(alone, decls, shared, local)

    def source(self, alone: bool, decls: Declarations, shared: bool = False,
               local: list[str] = ()) -> str:
        if alone:
            blocks = "\n".join(decls.blocks[c] for c in decls.needed(self.cls))
            tags = sorted(set(re.findall(r"\bstruct (\w+)", self.block)))
            before = ALONE if re.search(r"\bsource \*", blocks) else ""
            before += "".join("struct %s;\n" % t for t in tags)
            return before + blocks + "\n" + self.code
        own = "\n".join([decls.blocks[c] for c in local] + ([] if shared else [self.block]))
        return '#include "%s"\n\n' % cb.HEADER + (own + "\n" if own else "") + self.code


# what classes.h declares before its classes, for a draft that stands alone
ALONE = "struct source {\n    char pad[64];\n    int value;\n};\n\n"


# ---------------------------------------------------------------- the disc
class Disc:
    """The disc, the accepted sources, and the classes they leave."""

    def __init__(self, args):
        with open(args.disc, "rb") as handle:
            self.mem = cb.Memory(PpuElf(handle.read(), args.disc))
        catalogue = todo.read_catalogue(vb.CATALOGUES["disc"])
        segment = self.mem.elf.segment_for(catalogue[0])
        catalogue = todo.bounded_starts(catalogue, set(self.mem.toc), segment.vaddr,
                                        segment.vaddr + segment.filesz)
        spans = {a: b - a for a, b in zip(catalogue, catalogue[1:])}
        self.src = args.src
        claims, _problems = vb.read_claims(args.src)
        self.claims = {c.disc: c for c in claims if c.disc is not None}
        self.alone = collections.Counter(c.file for c in claims)
        self.placed = {disc for _p, (disc, _a, _r, _e) in vb.read_table(vb.TABLE).items() if disc}
        words, self.sizes = {}, {}
        for vt, (d1, d0) in cb.vtables(self.mem).items():
            for a in (d1, d0):
                if a in spans and a not in words:
                    body = todo.body_words(self.mem.read(a, min(spans[a], 4 * MAX_WORDS + 64)))
                    if body and len(body) <= MAX_WORDS:
                        words[a], self.sizes[a] = body, 4 * len(body)
        self.tree = Tree(self.mem, words)
        self.header = Header(cb.read_existing_header(args.src))
        self.blocks, self.changed = corrected(self.tree, self.header.blocks)

    def source(self, address: int) -> str:
        with open(os.path.join(self.src, self.claims[address].file), encoding="utf-8") as handle:
            return handle.read()

    def methods(self, vt: int) -> list[int]:
        """The class's own methods a C file claims alone, on the disc only."""
        out = []
        for f in self.tree.defines(vt):
            c = self.claims.get(f)
            if c and c.file.endswith(".c") and self.alone[c.file] == 1 and c.package is None \
                    and not c.symbol:
                out.append(f)
        return out

    def outside(self, vt: int) -> bool:
        """Whether the class has a file that defines its destructor, though
        the destructors of other classes show it inline."""
        return vt in self.tree.derived and cb.name(vt) not in self.blocks and \
            os.path.exists(os.path.join(self.src, cb.name(vt) + ".cpp"))

    def draft(self, vt: int, function: int | None, way: Way,
              blocks: dict[str, str] | None = None, apart: bool = False) -> Draft:
        """The class's draft, below the classes of `blocks`; `apart`, of a
        class whose file defines its destructor though others show it
        inline (`outside`)."""
        method = size = None
        flags = [RENAME]
        if function is not None:
            claim = self.claims[function]
            method, size = Method(self.source(function), claim.file.rsplit(".", 1)[0]), claim.size
            if re.search(r"^ \* Strings", method.head, re.M):
                raise ValueError("the method has strings")
            flags = claim.flags
        blocks = self.blocks if blocks is None else blocks
        shared = cb.name(vt) in blocks
        if (shared or vt in self.tree.derived and not apart) and method is None:
            raise ValueError("other classes derive from it")
        claimed = {a for a, c in self.claims.items() if c.file != cb.name(vt) + ".cpp"}
        return Draft(self.tree, vt, Declarations(self.tree, blocks), way, method, function,
                     size or 0, flags, self.sizes, claimed, shared)


def clear(folder: str) -> None:
    cb.clear(folder)


def cmd_drafts(args) -> int:
    disc = Disc(args)
    root = os.path.join(args.work, "drafts")
    os.makedirs(root, exist_ok=True)
    for entry in os.listdir(root):
        if os.path.isdir(os.path.join(root, entry)):
            clear(os.path.join(root, entry))
    index, counts = {}, collections.Counter()
    only = {int(x, 16) for x in args.only.split(",")} if args.only else None
    for vt in disc.tree.starts:
        functions = disc.tree.slots[vt]
        if len(functions) < 2 or (only and vt not in only) or \
                (all(a in disc.claims for a in functions[:2]) and not disc.outside(vt)):
            continue
        if any(a in disc.placed and a not in disc.claims for a in functions[:2]):
            counts["the package's placement table places a destructor"] += 1
            continue
        if disc.tree.events.get(vt) is None or disc.tree.members(vt) is None:
            counts["the destructors do something else"] += 1
            continue
        if vt not in disc.tree.root:
            counts["the code does not place the class"] += 1
            continue
        k, seen = 0, set()
        reasons = collections.Counter()
        for function in disc.methods(vt)[:args.methods] + [None]:
            for way in ways(disc.tree, vt, cb.name(vt) in disc.blocks, function is not None):
                try:
                    text = disc.draft(vt, function, way).text(True)
                except ValueError as error:
                    reasons[str(error)] += 1
                    continue
                if text in seen:
                    continue
                seen.add(text)
                folder = os.path.join(root, "%03d" % k)
                os.makedirs(folder, exist_ok=True)
                cb.write_text(os.path.join(folder, cb.name(vt) + ".cpp"), text)
                index["%03d/%s" % (k, cb.name(vt))] = [function, way.__dict__ | {
                    "members": list(way.members.items())}]
                k += 1
        counts["drafted" if k else reasons.most_common(1)[0][0]] += 1
    cb.write_text(os.path.join(args.work, "index.json"), json.dumps(index, indent=0))
    for what, n in counts.most_common():
        print("%5d classes: %s" % (n, what))
    print("%d drafts; gate each folder of %s" % (len(index), root))
    return 0 if index else 1


def way_of(entry: dict) -> Way:
    """The way of an index entry."""
    way = Way(**{k: v for k, v in entry.items() if k != "members"})
    way.members = {offset: tuple(kind) for offset, kind in entry["members"]}
    way.default = tuple(entry["default"])
    way.nested = list(entry.get("nested", ()))
    return way


class Pick:
    """The first draft of a class the gate matched, and how those of the
    same method that differ from it in one respect failed."""

    def __init__(self, function: int | None, entry: dict):
        self.function, self.entry = function, entry
        self.others: list[tuple[str, object, str]] = []     # (respect, value, failure)


def picks_of(work: str) -> dict[int, Pick]:
    with open(os.path.join(work, "index.json"), encoding="utf-8") as handle:
        index = json.load(handle)
    per = collections.defaultdict(list)
    gates: dict[str, dict] = {}
    for key, (function, entry) in sorted(index.items()):
        folder, _, cls = key.partition("/")
        if folder not in gates:
            gates[folder] = cb.read_gate(os.path.join(work, "drafts", folder + ".tsv"))
        results = gates[folder].get(cls + ".cpp")
        if results:
            per[int(cls[6:], 16)].append((function, entry, results))
    out = {}
    for vt, tried in sorted(per.items()):
        chosen = next((t for t in tried if cb.matched(t[2])), None)
        if not chosen:
            continue
        pick = out[vt] = Pick(chosen[0], chosen[1])
        for function, entry, results in tried:
            unlike = [k for k in entry if entry[k] != chosen[1][k]]
            if function == chosen[0] and len(unlike) == 1 and not cb.matched(results):
                failure = next(r for r in results.values() if not r.startswith("match"))
                pick.others.append((unlike[0], entry[unlike[0]], failure))
    return out


class Settled:
    """The picks with one declaration of each class: a class is declared
    before those below it, and the files below take it as it is."""

    def __init__(self, disc: Disc, picks: dict[int, Pick]):
        self.disc, self.picks = disc, picks
        tree = disc.tree
        self.blocks = dict(disc.blocks)
        self.drafts: dict[int, Draft] = {}
        self.left: dict[int, str] = {}
        self.local: dict[int, list[str]] = {}
        above = set()
        for vt in picks:
            up = tree.above(vt)
            while up is not None:
                above.add(up)
                up = tree.above(up)
        for vt in sorted(picks, key=lambda v: (tree.depth(v), v)):
            try:
                self.add(vt, disc.draft(vt, picks[vt].function, way_of(picks[vt].entry),
                                        self.blocks), vt in above)
            except ValueError as error:
                self.left[vt] = str(error)
        self.rewritten = self.below()

    def add(self, vt: int, d: Draft, shared: bool) -> None:
        cls = cb.name(vt)
        shared = shared or cls in self.blocks
        mine = [n for n in d.decls.needed(cls) if re.sub(r"_base\d*$", "", n) == cls
                and n not in self.blocks]
        for name in d.decls.needed(cls):
            if name != cls and name not in self.blocks and REAL.match(name) and \
                    self.disc.outside(int(name[6:], 16)):
                raise ValueError("the file of %s defines its destructor" % name)
        for name in d.decls.needed(cls):
            if shared or name not in mine:
                self.blocks[name] = d.decls.blocks[name]
        self.drafts[vt] = d
        self.local[vt] = [] if shared else mine

    def below(self) -> list[int]:
        """The classes whose file src/text has, below a class declared
        anew: drafted again, with the declarations as they are now."""
        disc, before = self.disc, self.disc.header.blocks
        anew = {n for n, b in self.blocks.items() if n in before and before[n] != b}
        anew |= {n for n in before if n not in self.blocks} | set(disc.changed)
        out = []
        for file in sorted(os.listdir(disc.src)):
            m = re.fullmatch(r"class_([0-9A-F]+)\.cpp", file)
            if not m or int(m[1], 16) in self.drafts:
                continue
            vt, own = int(m[1], 16), {}
            with open(os.path.join(disc.src, file), encoding="utf-8") as handle:
                code = handle.read().partition("*/")[2]
            own = {b[1]: b[0] for b in BLOCK.finditer(code)}
            up, chain = Declaration(own[cb.name(vt)]).base, []
            while up:
                chain.append(up)
                block = own.get(up) or before.get(up)
                up = Declaration(block).base if block else None
            if not anew & set(chain):
                continue
            if re.search(r"^\w[^\n]*::(?!~)", code, re.M):
                raise ValueError("%s defines a method, and a class above it changes" % file)
            hidden = sum(n != cb.name(vt) for n in own)
            self.add(vt, disc.draft(vt, None, Way(0 if vt in disc.tree.parent else hidden,
                                                  rename=True), self.blocks,
                                    apart=disc.outside(vt)), False)
            out.append(vt)
        return out

    def declarations(self, vt: int) -> Declarations:
        """The classes the class's file sees."""
        cls, blocks = cb.name(vt), dict(self.blocks)
        for name in self.local[vt] + [cls]:
            blocks.setdefault(name, self.drafts[vt].decls.blocks[name])
        return Declarations(self.disc.tree, blocks)

    def shared(self, vt: int) -> bool:
        return cb.name(vt) in self.blocks

    def text(self, vt: int) -> str:
        """The class's file, with the fields the gate reads alone."""
        return self.drafts[vt].text(False, self.declarations(vt), self.shared(vt),
                                    [n for n in self.local[vt] if n != cb.name(vt)])

    def header(self) -> str:
        return self.disc.header.text(self.disc.tree, self.blocks)


def controls_of(text: str) -> dict[str, str]:
    """The negative controls of one file, by folder."""
    out = cb.controls_of(text)
    head, sep, code = text.partition("*/")
    alias = head.replace(" " + ALIASING, "")
    if alias != head:
        out["alias"] = alias + sep + code
    return out


def settled(args) -> Settled:
    disc = Disc(args)
    picks = picks_of(args.work)
    if args.without:
        for x in args.without.split(","):
            picks.pop(int(x, 16), None)
    return Settled(disc, picks)


def cmd_pick(args) -> int:
    s = settled(args)
    if not s.drafts:
        print("the gate matched none of the drafts")
        return 1
    judged = judged_files(s)
    for folder, files in judged.items():
        cb.fill(os.path.join(args.work, folder), files)
    counts = {c: len(judged["controls/" + c]) - 1 for c in CONTROLS}
    print("chosen: %d classes, and %d of src/text below a class declared anew"
          % (len(s.drafts) - len(s.rewritten), len(s.rewritten)))
    for vt, why in sorted(s.left.items()):
        print("  %s is left: %s" % (cb.name(vt), why))
    print("controls: %s" % counts)
    return 0


def judged_files(s: Settled) -> dict[str, dict[str, str]]:
    """What the gate judges, by folder of the work directory: the files
    chosen and their controls, each with the header they share."""
    out: dict[str, dict[str, str]] = {"chosen": {}}
    out.update({"controls/" + c: {} for c in CONTROLS})
    for vt in s.drafts:
        file, text = cb.name(vt) + ".cpp", s.text(vt)
        out["chosen"][file] = text
        for c, control in controls_of(text).items():
            out["controls/" + c][file] = control
    for files in out.values():
        files[cb.HEADER] = s.header()
    return out


def cmd_write(args) -> int:
    s = settled(args)
    gate = cb.read_gate(os.path.join(args.work, "chosen.tsv"))
    controls = {c: cb.read_gate(os.path.join(args.work, "controls", c + ".tsv")) for c in CONTROLS}
    problems = []
    for folder, files in judged_files(s).items():
        old = cb.stale(os.path.join(args.work, folder + ".tsv"), os.path.join(args.work, folder), files)
        if old:
            problems.append("%s: %d of its files are not the ones the gate judged, %s first"
                            % (folder, len(old), old[0]))
    for vt in s.drafts:
        file = cb.name(vt) + ".cpp"
        if not cb.matched(gate.get(file, {})):
            problems.append("%s: the gate did not match it in chosen/" % file)
            continue
        for c in controls_of(s.text(vt)):
            results = controls[c].get(file, {})
            if not cb.built(results):
                problems.append("%s: the control %s was not built" % (file, c))
            elif c in REQUIRED and not cb.refused(results):
                problems.append("%s: the control %s did not fail" % (file, c))
    if problems:
        print("\n".join(problems[:20]), file=sys.stderr)
        print("%d problem(s); nothing written" % len(problems), file=sys.stderr)
        return 2
    rows, replaced, functions = [], [], 0
    for vt, d in sorted(s.drafts.items()):
        file = cb.name(vt) + ".cpp"
        text = class_text.body_file(s, vt, gate[file], {c: controls[c].get(file, {})
                                                        for c in ("rename", "alias")})
        if args.show and args.show != "%X" % vt:
            continue
        if args.show:
            print(text)
            continue
        cb.write_text(os.path.join(args.src, file), text)
        if vt in s.rewritten:
            continue
        functions += len(d.claims)
        if d.method:
            replaced.append(s.disc.claims[d.function].file)
        what = ("the destructors" if len(d.claims) - bool(d.method) > 1 else "a destructor")
        rows.append("| [`text/%s`](text/%s) | %s of a class (C++) | %s | - | %d | "
                    "**byte-exact on the disc** |"
                    % (file, file, "a method and " + what if d.method else what,
                       ", ".join("`0x%X`" % c[1] for c in d.claims), sum(c[2] for c in d.claims)))
    if args.show:
        return 0
    cb.write_text(os.path.join(args.src, cb.HEADER), s.header())
    cb.write_text(os.path.join(args.work, "rows.md"), "\n".join(rows) + "\n")
    cb.write_text(os.path.join(args.work, "replaced.json"), json.dumps(replaced, indent=0))
    print("%d classes written, %d functions, %d of them from C files to remove (replaced.json); "
          "%d files written again; the rows of src/README.md are in %s"
          % (len(rows), functions, len(replaced), len(s.rewritten),
             os.path.join(args.work, "rows.md")))
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    common = argparse.ArgumentParser(add_help=False)
    common.add_argument("--work", default=DEFAULT_WORK, help="the work directory")
    common.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    common.add_argument("--src", default=vb.SRC, help="the directory of the accepted sources")
    steps = parser.add_subparsers(dest="step", required=True)
    drafts = steps.add_parser("drafts", parents=[common], help="read the classes, write the drafts")
    drafts.add_argument("--only", default="", help="the vtables to draft, in hexadecimal")
    drafts.add_argument("--methods", type=int, default=3, help="the most methods tried per class")
    for step, does in (("pick", "keep the matched drafts, write the controls"),
                       ("write", "write the files of src/text")):
        sub = steps.add_parser(step, parents=[common], help=does)
        sub.add_argument("--without", default="", help="vtables to leave out, in hexadecimal")
        if step == "write":
            sub.add_argument("--show", default="", help="print the file of one vtable only")
    args = parser.parse_args(argv)
    os.makedirs(args.work, exist_ok=True)
    return {"drafts": cmd_drafts, "pick": cmd_pick, "write": cmd_write}[args.step](args)


if __name__ == "__main__":
    sys.exit(main())
