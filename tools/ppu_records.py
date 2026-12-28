#!/usr/bin/env python3
"""A record of 16 bytes the code copies in two registers.

The game's vectors are records of four floats on 16 bytes, and one
assigned to another is copied in two registers that follow each other:
two `ld`, then two `std` (docs/COMPILER.md, a record copied whole).
`ppu_lift.record_copies` finds the four instructions in the code; where
other statements stand between them, or another plan read the halves as
two doublewords, `with_records` joins the two statements of the C it
wrote into the copy of the record (`|whole`).

The fields the statements name are declared as the record when nothing
else of the code names them, and read as one at their address otherwise.
"""

from __future__ import annotations

import re

VEC4 = """struct {fn}_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));
"""
WIDE = "unsigned long long"
STATEMENT = re.compile(r"^( +)([^=\s][^=]*?) = ([^=].*);$")
MEMBER = re.compile(r"(\w+)(->|\.)f_([0-9a-f]+)(?:\.d(?:\[(\d)\])?)?\Z")
AT = re.compile(r"\*\(unsigned long long(?: const)? \*\)\((.+) \+ 0x([0-9a-f]+)\)\Z")
HELD = re.compile(r"^( +)unsigned long long (\w+) = (.+);\n", re.M)
NEAR = 6                # the statements between the two halves


def structure(code: str, name: str) -> str | None:
    """The structure the variable is of, or points to."""
    m = re.search(r"\bstruct (\{fn\}_\w+) \*?%s(?=[;,)\[ ])" % re.escape(name), code)
    return m[1] if m else None


def body(code: str, record: str) -> str:
    m = re.search(r"^struct %s \{\n(.*?)^\}" % re.escape(record), code, re.M | re.S)
    return m[1] if m else ""


class Half:
    """A doubleword a statement writes or reads: what it is a part of, how
    far in it, and how the record there is written."""

    def __init__(self, base: tuple, offset: int, text: str):
        self.base, self.offset, self.text = base, offset, text


def half(code: str, text: str) -> Half | None:
    m = AT.match(text)
    if m:
        return Half(("at", m[1]), int(m[2], 16), "*(struct {fn}_vec4 *)(%s + 0x%s)" % (m[1], m[2]))
    m = MEMBER.match(text)
    if m is None:
        return None
    record = structure(code, m[1])
    if record is None:
        return None
    declared = body(code, record)
    at = int(m[3], 16)
    here = m[1] + m[2] + "f_" + m[3]
    if ".d" not in text:
        if "    %s f_%s;\n" % (WIDE, m[3]) not in declared:
            return None
        return Half((m[1] + m[2],), at, "*(struct {fn}_vec4 *)&" + here)
    union = re.search(r"^    union \{\n((?:        .*\n)*)    \} f_%s;" % m[3], declared, re.M)
    if union and "struct {fn}_vec4 r0;" in union[1]:
        return Half((m[1] + m[2],), at + 8 * int(m[4] or 0), here + ".r0")
    return Half((m[1] + m[2],), at + 8 * int(m[4] or 0), "*(struct {fn}_vec4 *)&" + here)


def one_use(code: str) -> str:
    """The doublewords read in a variable that one statement only names,
    where the statement is one of the next, written there."""
    at = 0
    while True:
        m = HELD.search(code, at)
        if m is None:
            return code
        at = m.end()
        rest = code[m.end():]
        if len(re.findall(r"\b%s\b" % m[2], code)) != 2:
            continue
        lines = rest.split("\n", NEAR)[:NEAR]
        for i, line in enumerate(lines):
            s = STATEMENT.match(line)
            if s is None or s[1] != m[1] or "(" in s[3] and "{callee" in s[3]:
                break
            if s[3] == m[2]:
                head = "".join(x + "\n" for x in lines[:i])
                code = code[:m.start()] + head + "%s%s = %s;" % (s[1], s[2], m[3]) \
                    + rest[len(head) + len(line):]
                at = m.start()
                break


def joined(code: str) -> str | None:
    """The code with each two halves of a record copied one after the
    other written as the copy of the record; None when there are none."""
    code = one_use(code)
    lines, count = code.split("\n"), 0
    i = 0
    while i < len(lines):
        m = STATEMENT.match(lines[i])
        to = half(code, m[2]) if m else None
        source = half(code, m[3]) if to else None
        if source is None:
            i += 1
            continue
        for j in range(i + 1, min(i + 1 + NEAR, len(lines))):
            n = STATEMENT.match(lines[j])
            if n is None or n[1] != m[1] or "{callee" in n[3] or "{fn}_" in n[3] and "(" in n[3]:
                break
            to2 = half(code, n[2])
            source2 = half(code, n[3]) if to2 else None
            if source2 is None or to2.base != to.base or source2.base != source.base \
                    or to2.offset - to.offset != source2.offset - source.offset \
                    or abs(to2.offset - to.offset) != 8:
                continue
            first = (to, source) if to.offset < to2.offset else (to2, source2)
            del lines[j]
            lines[i] = "%s%s = %s;" % (m[1], first[0].text, first[1].text)
            count += 1
            break
        i += 1
    if not count:
        return None
    code = "\n".join(lines)
    if "struct {fn}_vec4 {" not in code:
        code = VEC4 + "\n" + code
    return declared(code)


def declared(code: str) -> str:
    """The fields that are only named as the record declared so."""
    for m in list(re.finditer(r"^struct (\{fn\}_\w+) \{\n.*?^\}", code, re.M | re.S)):
        record = m[1]
        names = set(re.findall(r"\bstruct %s \*?(\w+)(?=[;,)\[ ])" % re.escape(record), code))
        if not names:
            continue
        own = r"\b(?:%s)(?:->|\.)" % "|".join(sorted(map(re.escape, names)))
        for pair in re.findall(r"^    %s f_([0-9a-f]+);\n    %s f_([0-9a-f]+);\n" % (WIDE, WIDE),
                               body(code, record), re.M):
            at = int(pair[0], 16)
            if int(pair[1], 16) != at + 8 or at & 15:
                continue
            whole = r"\*\(struct \{fn\}_vec4 \*\)&(%sf_%s)\b" % (own, pair[0])
            uses = len(re.findall(whole, code))
            if not uses or len(re.findall(r"%sf_%s\b" % (own, pair[0]), code)) != uses \
                    or re.search(r"%sf_%s\b" % (own, pair[1]), code):
                continue
            old = "    %s f_%s;\n    %s f_%s;\n" % (WIDE, pair[0], WIDE, pair[1])
            was = body(code, record)
            code = code.replace("struct %s {\n%s}" % (record, was), "struct %s {\n%s}" % (
                record, was.replace(old, "    struct {fn}_vec4 f_%s;\n" % pair[0])), 1)
            code = re.sub(whole, r"\1", code)
    return code


def with_records(found: list) -> list:
    """The variants, those that copy a record in two halves written with
    the record first."""
    out, seen = [], set()
    for v in found:
        code = joined(v[2]) if WIDE in v[2] else None
        if code is not None and (v[1], code) not in seen:
            seen.add((v[1], code))
            out.append((v[0] + "|whole", v[1], code) + tuple(v[3:]))
    return out + found
