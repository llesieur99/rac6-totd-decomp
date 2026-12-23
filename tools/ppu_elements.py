#!/usr/bin/env python3
"""The elements of an array of structures, in the C the lifter writes.

The code computes the address of an element from its index, the size of an
element, the array's place and the member's: `(((i << 6) + p) + 0x18)`.
Written so, the sum is computed in the order it is written in; written
`&p->a[i].b`, in the order the compiler gives it, which is the retail one.

`elements` writes each such sum of a code as an element.  A constant of the
sum may be read three ways, and each gives a variant:

* `member` - the place of the array in a larger structure, `p->a[i]`;
* `field`  - the place of a member in the element, `p[i].b`;
* `index`  - a number of elements, `p[i + 2]`.

A constant one reading does not allow - a member past the end of the
element, a part of an element - takes the next.  Nothing is assumed: the
variants are screened like the others.
"""

from __future__ import annotations

import re

WAYS = ("member", "field", "index")
NUMBER = re.compile(r"-?(?:0x[0-9a-f]+|\d+)$")
CASTS = re.compile(r"\((?:char \*|int|unsigned int)\)")
SIZES = {"unsigned char": 1, "signed char": 1, "char": 1, "unsigned short": 2, "short": 2,
         "unsigned int": 4, "int": 4, "float": 4, "char *": 4, "unsigned long long": 8,
         "long long": 8, "double": 8}
ACCESS = re.compile(r"\*\(((?:unsigned |signed |long )*(?:char|short|int|float|double|long)(?: \*)?"
                    r"|struct [\w{}]+ \*) ?(?:const )?\*\)$")
MAX_SIZE = 0x100000


def width_of(ty: str) -> int:
    return 4 if ty.endswith("*") else SIZES[ty]


def closing(text: str, i: int) -> int:
    """Where the bracket opened at `i` closes."""
    depth = 0
    for k in range(i, len(text)):
        depth += (text[k] == "(") - (text[k] == ")")
        if not depth:
            return k
    raise ValueError("an open bracket")


def bare(text: str) -> str:
    """The expression without the brackets around all of it, and without
    the conversions of an address to a number or a pointer to bytes."""
    text = text.strip()
    while True:
        found = CASTS.match(text)
        if found and (rest := text[found.end():]) and (
                rest[0] == "(" and closing(rest, 0) == len(rest) - 1
                or re.fullmatch(r"\w+(?:->\w+)*", rest)):
            text = rest
        elif text.startswith("(") and closing(text, 0) == len(text) - 1:
            text = text[1:-1].strip()
        else:
            return text


def halves(text: str, signs: str) -> tuple[str, str, str] | None:
    """(left, operator, right) at the operator outside every bracket, one of
    `signs`; None when the expression has another or none."""
    depth, found = 0, None
    for k, c in enumerate(text):
        depth += (c in "([") - (c in ")]")
        if depth or c != " ":
            continue
        op = re.match(r" (<<|>>|[-+*/%&|^<>?:]|[<>=!]=|&&|\|\|) ", text[k:])
        if op:
            if found or op[1] not in signs.split(","):
                return None
            found = text[:k], op[1], text[k + len(op[0]):]
    return found


def terms(text: str) -> list[str]:
    """The terms of a sum, the sums in it taken apart."""
    text = bare(text)
    parts = halves(text, "+")
    return terms(parts[0]) + terms(parts[2]) if parts else [text]


def scaled(term: str) -> tuple[str, int] | None:
    """(the index, the size of an element) of `i << 6` or `i * 0x30`."""
    parts = halves(term, "<<,*")
    if not parts or not NUMBER.match(parts[2]):
        return None
    n = int(parts[2], 0)
    size = 1 << n if parts[1] == "<<" and 0 <= n < 20 else n
    return (parts[0], size) if parts[1] == "*" or n < 20 else None


class Sum:
    """An address: the pointer, the indices with the sizes of what they
    count, the largest first, and the constant."""

    def __init__(self, text: str):
        self.base, self.indices, self.constant = None, [], 0
        for term in terms(text):
            if NUMBER.match(term):
                self.constant += int(term, 0)
            elif scaled(term):
                self.indices.append(scaled(term))
            elif self.base is None and "(unsigned long long)" not in term:
                self.base = term
            else:
                raise ValueError("two pointers")
        self.indices.sort(key=lambda i: -i[1])
        sizes = [n for _i, n in self.indices]
        if self.base is None or not 1 <= len(sizes) <= 2 or sizes[-1] < 2 or sizes[0] > MAX_SIZE \
                or len(sizes) == 2 and (sizes[0] == sizes[1] or sizes[0] % sizes[1]):
            raise ValueError("no element")


class Types:
    """The structures of a code's elements."""

    def __init__(self):
        self.fields: dict = {}          # element name -> {offset: (type, count)}
        self.size: dict = {}
        self.of: dict = {}
        self.order: list = []

    def struct(self, key: tuple, size: int | None) -> str:
        """The structure for what `key` names, `size` bytes long (None: no
        element of an array)."""
        if key not in self.of:
            name = "{fn}_%s%d" % ("a" if size else "b", len(self.of))
            self.of[key], self.fields[name], self.size[name] = name, {}, size
        return self.of[key]

    def field(self, name: str, at: int, ty: str, width: int, count: int = 0) -> str:
        """The member of the structure at the offset, declared."""
        have = self.fields[name]
        if at in have and have[at][:2] != (ty, width) or at < 0:
            raise ValueError("two types at one offset")
        for o, (_t, w, c) in have.items():
            if o != at and o < at + max(width * max(count, 1), 1) and at < o + w * max(c, 1):
                raise ValueError("two members in one place")
        if self.size[name] and at + width > self.size[name]:
            raise ValueError("a member past the element")
        have[at] = (ty, width, max(count, have.get(at, (0, 0, 0))[2]))
        if name in self.order:
            self.order.remove(name)
        self.order.append(name)
        return "f_%x" % at

    def text(self) -> str:
        out = ""
        for name in self.order:
            lines, at = [], 0
            for o, (ty, width, count) in sorted(self.fields[name].items()):
                if o > at:
                    lines.append("char pad_%x[%#x];" % (at, o - at))
                lines.append("%s%sf_%x%s;" % (ty, "" if ty.endswith("*") else " ", o,
                                              "[%d]" % count if count else ""))
                at = o + width * max(count, 1)
            if self.size[name] and at < self.size[name]:
                lines.append("char pad_%x[%#x];" % (at, self.size[name] - at))
            out += "struct %s {\n%s};\n\n" % (name, "".join("    %s\n" % x for x in lines))
        return out


def aligned(ty: str, at: int, size: int) -> bool:
    n = width_of(ty)
    return at % n == 0 and size % n == 0


def plus(index: str, n: int) -> str:
    index = index if re.fullmatch(r"[\w>.\-]+", index) else "(%s)" % bare(index)
    return bare(index) if not n else "%s %s %d" % (index, "+" if n > 0 else "-", abs(n))


def element(s: Sum, shift: int, ty: str | None, way: str, types: Types) -> str:
    """The element whose address is the sum: a value, or with `ty` the
    member of the type `shift` bytes after it, read or written."""
    index, size = s.indices[0]
    c, d, n = s.constant, shift, 0
    inner = s.indices[1] if len(s.indices) == 2 else None
    head = 0                                    # the place of the array
    if ty is not None and not c and d >= size:
        head, d = d - d % size, d % size        # an array far in a structure
    elif way == "member" or c < 0 and way == "field":
        head = c
    elif way == "field":
        d += c
        head, d = d - d % size, d % size
    else:
        if c % size:
            raise ValueError("a part of an element")
        n = c // size
    if head < 0 and head % size == 0:
        head, n = 0, head // size
    if head < 0 or d >= size:
        raise ValueError("a member past the element")
    base = s.base if re.fullmatch(r"\w+", s.base) else "(%s)" % s.base
    key = (s.base, size, head)
    whole = ty is not None and not d and not inner and width_of(ty) == size
    if ty is not None and not inner and not aligned(ty, d, size):
        raise ValueError("a member not aligned")
    if whole:
        cell, name = ty, None
    else:
        name = types.struct(("element",) + key, size)
        cell = "struct " + name
        if not inner and (ty is not None or d or not types.fields[name]):
            t = ty or "char"
            if ty is None and d in types.fields[name]:
                t = types.fields[name][d][0]
            types.field(name, d, t, width_of(t))
    if head:
        own = types.struct(("holder", s.base), None)
        member = types.field(own, head, cell, size, 1)
        place = "((struct %s *)%s)->%s[%s]" % (own, base, member, plus(index, n))
    else:
        place = "((%s%s*)%s)[%s]" % (cell, "" if cell.endswith("*") else " ", base,
                                      plus(index, n))
    if inner:
        i, m = inner
        at, rest = d - d % m, d % m
        if ty is not None and not rest and width_of(ty) == m:
            place += "." + types.field(name, at, ty, m, 1) + "[%s]" % plus(i, 0)
            return place
        low = types.struct(("inner",) + key + (m,), m)
        t = ty or "char"
        if ty is not None and not aligned(ty, rest, m):
            raise ValueError("a member not aligned")
        f = types.field(low, rest, t, width_of(t))
        place += "." + types.field(name, at, "struct " + low, m, 1) + "[%s]" % plus(i, 0)
        return place + ("." + f if ty is not None or rest else "")
    if whole or ty is None and not d:
        return place
    return place + ".f_%x" % d


def elements(code: str, way: str) -> str | None:
    """The code with the address of each element of an array written as the
    element's, the constants read the way asked first; None when it has
    none."""
    start = code.rfind("\n{\n")
    if start < 0 or "{fn}_a0" in code:
        return None
    head, body = code[:start], code[start:]
    types, out, i, changed = Types(), "", 0, False
    while i < len(body):
        if body[i] != "(":
            out += body[i]
            i += 1
            continue
        end = closing(body, i)
        group = body[i:end + 1]
        found = None
        if " + " in group and (" << " in group or " * " in group):
            access = ACCESS.search(out)
            try:
                if access:
                    ty = access[1]
                    parts = halves(group[1:-1], "+")
                    if parts and NUMBER.match(parts[2]):
                        found = element(Sum(parts[0]), int(parts[2], 0), ty, way, types)
                elif not re.search(r"[\w\]]$", out):
                    found = "(&%s)" % element(Sum(group), 0, None, way, types)
                    if re.match(r" [-+] ", body[end + 1:]) or re.search(r" [-+] $", out):
                        found = "((char *)%s)" % found[1:-1]    # a number of bytes further
            except (ValueError, KeyError):
                found = None
        if found is None:
            out += "("                          # what is in it, one by one
            i += 1
            continue
        if access:
            out = out[:access.start()]
        out += found
        i, changed = end + 1, True
    if not changed:
        return None
    # the structures come before the function, after those of the code
    place = head.rfind("\n\n")
    return head[:place + 2] + types.text() + head[place + 2:] + out if place >= 0 else \
        types.text() + head + out
