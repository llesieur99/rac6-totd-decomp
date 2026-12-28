#!/usr/bin/env python3
"""A small object a routine returns in memory.

The routine that starts an effect or a sound gives a handle back, a class
of one word with a destructor or a copy constructor of its own.  The
caller hands the address of a slot of its frame in r3, as it is, where the
address of a variable the source names goes through the pointer's width.
A plain structure comes back in memory too, in C and in C++, but in a slot
after the locals; the slot of such a class is the first of the frame, and
no C gives that (docs/COMPILER.md, a small object returned in memory).

`makers` finds the routines from the whole program: those that hand their
first argument back, called with slots a word apart.  `with_handles`
writes their calls as the ones that return the class; ppu_cxx writes the
code as C++ when the body is made (`source`).
"""

from __future__ import annotations

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import ppu_cxx  # noqa: E402

HANDLE = "{fn}_handle"
CLASS = "struct %s {\n    unsigned int f_0;\n};\n" % HANDLE
CLASS_CXX = "struct %s {\n    unsigned int f_0;\n    ~%s() {}\n};\n" % (HANDLE, HANDLE)
# a local's record, large enough to hold a vector
RECORD = re.compile(r"^(struct \{fn\}_l\d+ \{\n(?:    .*\n){2,}\});\n", re.M)
SLOT = re.compile(r"addi r3,r1,(\d+)$")


def text(row) -> str:
    return row[1].split("#")[0].strip()


def makers(listing: dict, resolve) -> set[int]:
    """The routines that build a word at their first argument, and that
    callers hand slots of a word."""
    slots: dict[int, set] = {}
    for key, rows in listing.items():
        address = int(key, 16)
        for i, row in enumerate(rows):
            m = SLOT.match(text(row))
            if m is None:
                continue
            for j in range(i + 1, len(rows)):
                t = text(rows[j])
                if t.startswith("bl "):
                    word = rows[j][0] & 0x3FFFFFC
                    word -= 0x4000000 if word & 0x2000000 else 0
                    slots.setdefault(resolve(address + 4 * j + word), set()).add(int(m[1]) % 16)
                if t.startswith("b") or re.match(r"\w+\.? r3\b,", t):
                    break
    return {a for a, at in slots.items() if at & {4, 12} and returned(listing.get("%X" % a, []))}


def returned(rows: list) -> bool:
    """Whether the routine keeps its first argument in a register and gives
    it back in r3."""
    kept, last = None, None
    for row in rows:
        t = text(row)
        m = re.match(r"(?:mr (r\d+),r3|clrldi (r\d+),r3,32)$", t)
        if m and kept is None:
            kept = m[1] or m[2]
        elif re.match(r"\w+\.? r3,", t):
            if kept is None:
                return False
            last = t
        if t == "blr" and (last is None or not re.match(r"(?:mr r3,%s|clrldi r3,%s,32)$" % (kept, kept), last)):
            return False
    return kept is not None and last is not None


def at_once(before: str, rest: str, pad: str, name: str, made: str) -> list[str]:
    """[the code] with the one use of the object `name` in the statement
    that makes it: the use comes first, before the statements between the
    two, or the call goes down to it."""
    between = []
    lines = rest.split("\n")
    for i, line in enumerate(lines):
        if not line.startswith(pad) or line[len(pad):len(pad) + 1] in (" ", "}", "") or line.endswith("{"):
            return []
        if name + ".f_0" in line:
            break
        between.append(line)
    else:
        return []
    use = line.replace(name + ".f_0", made + ".f_0")
    own = {m[1] for x in between if (m := re.match(r"^ +(?:[\w{} ]+ \**)?(\w+) = ", x))}
    if not own & set(re.findall(r"\w+", line)):
        return ["\n".join([before + use] + between + lines[i + 1:])]
    if not any("{callee" in x for x in between):
        return ["\n".join([before + "\n".join(between), use] + lines[i + 1:])]
    return []


def handled(code: str, found, direct: bool) -> str | None:
    """The code with the calls of these routines written as the ones that
    return the class; None when there are none, or a slot is used
    otherwise."""
    names = {m[0] for m in re.finditer(r"\{callee:([0-9A-F]+)\}", code) if found(int(m[1], 16))}
    changed, slots, number = False, set(), 0
    for name in sorted(names):
        proto = re.search(r"^extern void %s\(([^,()]*)(?:, )?(.*)\)(.*);\n" % re.escape(name), code, re.M)
        if proto is None:
            continue
        calls = re.compile(r"^( *)%s\((&?)(l\d+)(?:, )?(.*)\);$" % re.escape(name), re.M)
        if len(re.findall(re.escape(name) + r"\(", code)) != len(calls.findall(code)) + 1:
            return None
        lines = code.split("\n")
        i = 0
        while i < len(lines):
            m = calls.match(lines[i])
            if m is None:
                i += 1
                continue
            slot = m[3]
            slots.add(slot)
            made = "%s(%s)" % (name, m[4])
            word = re.compile(r"\*\((?:unsigned )?int(?: const)? \*\)\(%s \+ 0x0\)|\b%s\.f_0\b|(?<!&)\b%s\b(?![\[.])"
                              % (slot, slot, slot))
            # the uses up to the next call that fills the slot
            uses, j = [], i + 1
            while j < len(lines) and lines[j] != "}" and not (
                    (n := calls.match(lines[j])) and n[3] == slot):
                if re.search(r"\b%s\b" % slot, lines[j]):
                    uses.append(j)
                j += 1
            if not uses:
                lines[i] = "%s%s;" % (m[1], made)
            elif direct and len(uses) == 1 and len(word.findall(lines[uses[0]])) == 1 and (once := at_once(
                    "", "\n".join(lines[i + 1:uses[0]] + [word.sub("h_x.f_0", lines[uses[0]])]), m[1], "h_x", made)):
                lines[i:uses[0] + 1] = once[0].split("\n")
            else:
                for j in uses:
                    lines[j] = word.sub("h_%d.f_0" % number, lines[j])
                    if re.search(r"\b%s\b" % slot, lines[j]):
                        return None
                lines[i] = "%sstruct %s h_%d = %s;" % (m[1], HANDLE, number, made)
                number += 1
            changed = True
            i += 1
        code = "\n".join(lines).replace(proto[0], "extern struct %s %s(%s)%s;\n" % (
            HANDLE, name, proto[2] or "void", proto[3]))
    if not changed:
        return None
    wide = False
    for slot in slots:
        declared = re.search(r"^    (?:unsigned int|int|char|struct (\{fn\}_\w+)) %s(?:\[\d+\])?;\n" % slot, code, re.M)
        if declared is None or len(re.findall(r"\b%s\b" % slot, code)) != 1:
            return None
        wide = wide or not re.search(r"\bint l\d+;", declared[0])
        code = code.replace(declared[0], "", 1)
        if declared[1] and len(re.findall(r"%s\b" % re.escape(declared[1]), code)) == 1:
            code = re.sub(r"^struct %s \{\n(?:    .*\n)*\}[^\n]*;\n\n?" % re.escape(declared[1]), "", code, flags=re.M)
    if wide or len(slots) == 1:
        # the word does not fill the slot: the record after it is aligned
        code = RECORD.sub(r"\1 __attribute__((aligned(16)));\n", code)
    return CLASS + "\n" + code


def with_handles(variants: list, found) -> list:
    """The variants, each followed by those that take the class back;
    `found` says whether the routine at an address returns one."""
    out, seen = [], set()
    for v in variants:
        out.append(v)
        for direct, name in ((False, "|handle"), (True, "|handle-used")):
            code = handled(v[2], found, direct)
            if code is not None and (v[1], code) not in seen:
                seen.add((v[1], code))
                out.append((v[0] + name, v[1], code) + tuple(v[3:]))
    return out


def is_class(code: str) -> bool:
    return CLASS in code


# a file in C++ names no exception runtime
NO_EXCEPTIONS = "-fno-exceptions"


def is_cplusplus(code: str) -> bool:
    """Whether the lifter's code is to be compiled as C++."""
    return is_class(code) or code.startswith(ppu_cxx.MARK)


def source(code: str) -> str | None:
    """The file's code: in C++ when it takes a class back or is marked so,
    None when it cannot be written; C as it is."""
    if not is_cplusplus(code):
        return code
    code = ppu_cxx.cplusplus(code.removeprefix(ppu_cxx.MARK))
    return code and code.replace(CLASS, CLASS_CXX, 1)
