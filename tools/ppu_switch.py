#!/usr/bin/env python3
"""The tests of one value against constants, as the `switch` they come from.

GCC 4.1.1 makes a `switch` of a few cases a tree of comparisons, all made
before the first way out: `cmpwi cr7,r0,0`, `cmpwi cr6,r0,1`, `beq cr7`,
`bnelr cr6`.  An `if` for each value leaves the code of one test after the
jump of the one before.

The lifter reads the tree as nested `if`s.  `switches` finds, in a lifted
code, the tests of the same value that follow each other, on either side and
with any comparison, and writes them as one `switch`: each constant, or short
range of constants, that leads to code of its own is a case, and the code all
the other values reach is the default.
"""

from __future__ import annotations

import functools
import re

NUMBER = r"-?(?:0x[0-9a-f]+|\d+)"
TEST = re.compile(r"(.+?) (==|!=|<=|>=|<|>) (%s)" % NUMBER)
IF = re.compile(r"if \((.*)\) \{")
DECLARES = re.compile(r"(?!return\b|goto\b)(?:(?:unsigned|signed|const|struct) )*[\w{}]+ \**\w+(?:\[\w+\])?(?: = .*)?;$")
OTHER = {"==": "!=", "!=": "==", "<": ">=", ">=": "<", ">": "<=", "<=": ">"}
WIDEST = 8              # values a range of cases may hold
LOW, HIGH = -1 << 31, (1 << 32) - 1


def parse(lines: list[str]) -> list:
    """The statements: a line, ("if", condition, then, else), or ("block",
    its first line, the statements, its last line) for a loop."""
    out, k = [], 0
    while k < len(lines):
        line = lines[k].strip()
        if not line.endswith("{"):
            out.append(line)
            k += 1
            continue
        indent = lines[k][:len(lines[k]) - len(lines[k].lstrip())]
        m, sides = IF.match(line), []
        while True:
            start = k = k + 1
            while not lines[k].startswith(indent + "}"):
                k += 1
            sides.append(parse(lines[start:k]))
            if lines[k] != indent + "} else {" or not m or len(sides) > 1:
                break
        if not m:
            out.append(("block", line, sides[0], lines[k].strip()))
        elif lines[k] == indent + "}":
            out.append(("if", m[1], sides[0], sides[1] if len(sides) > 1 else []))
        else:
            raise ValueError("an `if` of another form")
        k += 1
    return out


def text(items: list, depth: int) -> list[str]:
    """The lines of the statements, `depth` levels in."""
    out, pad = [], "    " * depth
    for item in items:
        if isinstance(item, str):
            out.append(pad + item if item else item)
        elif item[0] == "if":
            out.append("%sif (%s) {" % (pad, item[1]))
            out += text(item[2], depth + 1)
            if item[3]:
                out.append(pad + "} else {")
                out += text(item[3], depth + 1)
            out.append(pad + "}")
        elif item[0] == "block":
            out += [pad + item[1], *text(item[2], depth + 1), pad + item[3]]
        else:
            out += choice(item, depth)
    return out


def ends(items: list) -> bool:
    """Whether the statements leave the function or the loop."""
    return bool(items) and isinstance(items[-1], str) \
        and re.match(r"return\b|goto\b|break;|continue;", items[-1]) is not None \
        or bool(items) and not isinstance(items[-1], str) and items[-1][0] == "if" \
        and ends(items[-1][2]) and ends(items[-1][3])


@functools.lru_cache(maxsize=1 << 14)
def bare(value: str) -> str:
    """The value without the casts between integers and the outer
    parentheses, which the comparisons of one value do not share."""
    while True:
        m = re.fullmatch(r"\((?:unsigned )?int\)(.+)", value)
        if m:
            value = m[1]
        elif value.startswith("(") and value.endswith(")") and outer(value):
            value = value[1:-1]
        else:
            return value


@functools.lru_cache(maxsize=1 << 14)
def outer(value: str) -> bool:
    depth = 0
    for k, c in enumerate(value):
        depth += (c == "(") - (c == ")")
        if depth == 0:
            return k == len(value) - 1
    return False


@functools.lru_cache(maxsize=1 << 14)
def tests(condition: str) -> tuple | None:
    """(the value, [(operator, constant)], True when one test is enough) of
    a condition on one value, or None."""
    for joint, any_ in ((" || ", True), (" && ", False)):
        parts = [p[1:-1] if p.startswith("(") and p.endswith(")") and outer(p) else p
                 for p in condition.split(joint)]
        found = [TEST.fullmatch(p) for p in parts]
        if all(found) and len({bare(m[1]) for m in found}) == 1 \
                and "{callee" not in condition:
            return found[0][1], [(m[2], int(m[3], 0)) for m in found], any_
    return None


def narrowed(spans: list, op: str, k: int) -> list:
    """The values of `spans`, [(first, last)], that pass one test."""
    keep = {"==": [(k, k)], "!=": [(LOW, k - 1), (k + 1, HIGH)], "<": [(LOW, k - 1)],
            "<=": [(LOW, k)], ">": [(k + 1, HIGH)], ">=": [(k, HIGH)]}[op]
    return [(max(a, c), min(b, d)) for a, b in spans for c, d in keep if max(a, c) <= min(b, d)]


def split(spans: list, tested: tuple) -> tuple[list, list]:
    """The values that pass a condition, and those that do not."""
    _value, each, any_ = tested
    passed, left = [], spans
    if any_:
        for op, k in each:
            passed += narrowed(left, op, k)
            left = narrowed(left, OTHER[op], k)
        return passed, left
    out = []
    for op, k in each:
        out += narrowed(left, OTHER[op], k)
        left = narrowed(left, op, k)
    return left, out


class Tree:
    """The ways out of the tests of one value."""

    def __init__(self, value: str):
        self.value, self.leaves, self.compared = value, [], 0

    def walk(self, items: list, spans: list) -> None:
        """Follow the tests at the head of the statements; what follows
        them belongs to each way that goes on."""
        head = items[0] if items else None
        tested = tests(head[1]) if head and not isinstance(head, str) and head[0] == "if" else None
        if tested is None or bare(tested[0]) != bare(self.value) or not spans:
            self.leaves.append((spans, items))
            return
        self.compared += len(tested[1])
        if len(tested[0]) > len(self.value):
            self.value = tested[0]          # a pointer, cast where it is no zero
        yes, no = split(spans, tested)
        rest = items[1:]
        for way, side in ((yes, head[2]), (no, head[3])):
            self.walk(side + ([] if ends(side) else rest), way)


def changes(items: list, value: str) -> bool:
    """Whether the statements give a variable of the value another."""
    names = set(re.findall(r"\b[a-z]\w*\b", value))
    whole = "\n".join(text(items, 0))
    return any(re.search(r"\b%s (?:[-+|&]?=) |\b%s(?:\+\+|--)" % (n, n), whole) for n in names)


def gathered(items: list, k: int) -> tuple | None:
    """("switch", the value, [([constants], statements)], the default) for
    the tests that start at `items[k]`, and how many statements they take."""
    head = items[k]
    tested = tests(head[1])
    if tested is None:
        return None
    value = tested[0]
    count = 1
    if not ends(head[2]) and not (head[3] and ends(head[3])):
        # tests one after the other: the value they compare stays the same
        while k + count < len(items) and not isinstance(items[k + count], str) \
                and items[k + count][0] == "if" and (tests(items[k + count][1]) or ("",))[0] == value \
                and not changes(items[k + count - 1:k + count], value):
            count += 1
        taken = items[k:k + count]
    else:
        count = len(items) - k
        taken = items[k:]
    tree = Tree(value)
    tree.walk(taken, [(LOW, HIGH)])
    if tree.compared < 2:
        return None
    ways = {}
    for spans, body in tree.leaves:
        if spans:
            ways.setdefault("\n".join(text(body, 0)), ([], body))[0].extend(spans)
    wide = [key for key, (spans, _b) in ways.items()
            if sum(b - a + 1 for a, b in spans) > WIDEST]
    if len(wide) != 1:
        return None
    cases = [(sorted(v for a, b in spans for v in range(a, b + 1)), body)
             for key, (spans, body) in ways.items() if key != wide[0]]
    if sum(len(c) for c, _b in cases) < 2:
        return None
    value = tree.value[1:-1] if tree.value.startswith("(") and outer(tree.value) else tree.value
    return ("switch", value, cases, ways[wide[0]][1]), count


def choice(item: tuple, depth: int) -> list[str]:
    """The lines of a `switch`."""
    _, value, cases, default = item
    pad = "    " * depth
    out = ["%sswitch (%s) {" % (pad, value)]
    for constants, body in [*cases, *([(None, default)] if default else [])]:
        labels = ["%scase %d:" % (pad, c) for c in constants] if constants else [pad + "default:"]
        lines = text(body, depth + 1)
        braces = any(isinstance(x, str) and DECLARES.match(x) for x in body)
        if braces:
            labels[-1] += " {"
        out += labels + lines
        if not ends(body):
            out.append(pad + "    break;")
        if braces:
            out.append(pad + "}")
    return out + [pad + "}"]


def rewritten(items: list, order) -> tuple[list, int]:
    """The statements with each group of tests as a `switch`, and how many."""
    out, made, k = [], 0, 0
    while k < len(items):
        item = items[k]
        if isinstance(item, str):
            out.append(item)
            k += 1
            continue
        got = gathered(items, k) if item[0] == "if" else None
        if got:
            (_, value, cases, default), count = got
            inner = []
            for constants, body in order(cases):
                body, more = rewritten(body, order)
                made += more
                inner.append((constants, body))
            default, more = rewritten(default, order)
            out.append(("switch", value, inner, default))
            made += more + 1
            k += count
            continue
        yes, a = rewritten(item[2], order)
        no, b = rewritten(item[3], order) if item[0] == "if" else (item[3], 0)
        out.append((item[0], item[1], yes, no))
        made += a + b
        k += 1
    return out, made


ORDERS = (
    lambda cases: sorted(cases, key=lambda c: c[0]),    # as an enumeration is
    lambda cases: cases,                                # as the tests come
    lambda cases: sorted(cases, key=lambda c: c[0], reverse=True),
)


def switches(code: str) -> list[str]:
    """The ways to write the code with its tests of one value as a `switch`,
    the cases in ascending order first."""
    head, gap, body = code.rpartition("\n\n")
    lines = body.rstrip("\n").split("\n")
    if len(lines) < 4 or lines[-1] != "}" or not any(" if (" in x for x in lines):
        return []
    top = next(k for k, x in enumerate(lines) if x == "{")
    try:
        items = parse(lines[top + 1:-1])
    except (ValueError, IndexError):
        return []
    out = []
    for order in ORDERS:
        new, made = rewritten(items, order)
        if made:
            whole = head + gap + "\n".join(lines[:top + 1] + text(new, 1) + ["}"])
            if whole not in out:
                out.append(whole)
    return out


def with_switches(variants: list) -> list:
    """The variants [(key, flags, code)], each after its ways with a
    `switch`."""
    out, ways = [], {}
    for key, flags, code in variants:
        if code not in ways:
            ways[code] = switches(code)
        out += [("%s|switch%s" % (key, k or ""), flags, new)
                for k, new in enumerate(ways[code])]
        out.append((key, flags, code))
    return out
