#!/usr/bin/env python3
"""The closest variants of a function, written another way.

The lifter writes the forms the code itself tells apart.  Some things of the
source leave their mark on the schedule only - the order of assignments that
do not depend on each other, an element of an array written as a sum - and
the forms multiply: they are tried one at a time, on the variant whose code
is the closest to the retail one.

`rewrites` gives the variants one step away from a code: one assignment
moved, one type changed, one form written another way.  `near` takes the
closest variants of a function, screens those a step away, keeps the ones
that are closer, and goes on from them while a step brings closer.

A rewrite says the same as the code it comes from: an assignment moves past
the ones it does not depend on only, a type changes for one of the same size.
"""

from __future__ import annotations

import difflib
import re

import ppu_elements
import ppu_cxx
import ppu_handles

ASSIGN = re.compile(r"^( +)([^\s=(][^=()]*?|\*\([^=]*?\)) = ([^=].*);$")
CALLS = re.compile(r"\{callee:|\{fn\}_\w*\(|\)\(p|\bg_\w+\(")
DECLARED = re.compile(r"^(?:[\w{}]+ )+\*?(\w+)$")
SIGNATURE = re.compile(r"^((?:[\w{}]+ )+\*?)\{fn\}\(([^)\n]*)\)\n\{\n", re.M)
FLIPS = {"int": ("unsigned int",), "unsigned int": ("int",),
         "unsigned char": ("_Bool", "int"), "_Bool": ("unsigned char",),
         "unsigned short": ("short",), "short": ("unsigned short",),
         "signed char": ("unsigned char",)}
LIMIT = 160             # the variants of one step


# ---------------------------------------------------------------- order
def assignment(line: str):
    """The assignment a line is, when nothing is called in it."""
    m = ASSIGN.match(line)
    return m if m and not CALLS.search(line) else None


def target(m) -> tuple[str, str]:
    left = m[2].strip()
    declared = DECLARED.match(left)
    if declared or re.fullmatch(r"\w+", left):
        name = declared[1] if declared else left
        return "memory" if name.startswith("g_") else "variable", name
    return "memory", left


def independent(a, b) -> bool:
    """Whether two assignments next to each other may change places."""
    (ka, na), (kb, nb) = target(a), target(b)
    if na == nb:
        return False
    for kind, name, other in ((ka, na, b), (kb, nb, a)):
        if kind == "variable" and re.search(r"\b%s\b" % re.escape(name), other[0]):
            return False
        if kind == "memory" and re.split(r"->|\.", name)[-1] in other[3]:
            return False
    return True


def moved(code: str) -> list[str]:
    """The code with one assignment moved past its neighbours."""
    lines, out = code.split("\n"), []
    found = [assignment(line) for line in lines]
    for i, m in enumerate(found):
        for step in (1, -1) if m else ():
            j = i + step
            while 0 <= j < len(lines) and found[j] and found[j][1] == m[1] \
                    and independent(m, found[j]):
                new = lines[:]
                new.insert(j, new.pop(i))
                out.append("\n".join(new))
                j += step
    return out


# ---------------------------------------------------------------- types
def flipped(code: str) -> list[str]:
    """The code with one type changed for one of the same size: a parameter,
    the result, a variable, a member, what a callee takes or returns."""
    out = []
    names = "|".join(sorted(FLIPS, key=len, reverse=True))

    def change(start, end, new):
        out.append(code[:start] + new + code[end:])
    signature = SIGNATURE.search(code)
    if signature:
        for m in re.finditer(r"(?:^|(?<=, ))(%s)(?= p\d+)" % names, signature[2]):
            for new in FLIPS[m[1]]:
                change(signature.start(2) + m.start(1), signature.start(2) + m.end(1), new)
        result = signature[1].strip()
        for new in {"unsigned long long": ("unsigned int",)}.get(result, FLIPS.get(result, ())):
            change(signature.start(1), signature.end(1), new + " ")
    for m in re.finditer(r"^extern (.+?)(\{callee:\w+\})\((.*?)\)(?= __attr|;)", code, re.M):
        result = m[1].strip()
        for new in FLIPS.get(result, ()):
            change(m.start(1), m.end(1), new + " ")
            both = code[:m.start(1)] + new + " " + code[m.end(1):]
            held = re.sub(r"^( +)%s (\w+ = %s\()" % (re.escape(result), re.escape(m[2])),
                          r"\g<1>%s \2" % new, both, flags=re.M)
            if held != both:
                out.append(held)
        for p in re.finditer(r"(?:^|(?<=, ))(%s)(?=,|$)" % names, m[3]):
            for new in FLIPS[p[1]]:
                change(m.start(3) + p.start(1), m.start(3) + p.end(1), new)
    for m in re.finditer(r"^ +(%s)(?= \w+(?:;| = ))" % names, code, re.M):
        for new in FLIPS[m[1]]:
            change(m.start(1), m.end(1), new)
    return out


# ---------------------------------------------------------------- forms
def scalars(code: str) -> list[str]:
    """Each global of which the code uses the first word only declared as
    that word: `g_X`, not `g_X->f_0`."""
    out = code
    for m in list(re.finditer(r"^extern struct (\{fn\}_s\d+) (g_[0-9A-F]{8})\[\];\n", code, re.M)):
        name, g = m[1], m[2]
        d = re.search(r"^struct %s \{\n    ([^\n]*?)f_0;\n\};\n" % re.escape(name), out, re.M)
        if not d or re.search(r"\b%s\b(?!->f_0\b)(?!\[\];)" % g, out):
            continue
        out = out.replace(m[0], "extern %s%s;\n" % (d[1], g)).replace(g + "->f_0", g)
        if len(re.findall(re.escape("struct " + name) + r"\b", out)) <= 2:
            out = out.replace(d[0], "").replace("struct %s;\n" % name, "")
    for m in list(re.finditer(r"^extern char (g_[0-9A-F]{8})\[\];\n", out, re.M)):
        g = m[1]
        access = r"\*\(([\w ]+?(?: \*)?) ?(?:const )?\*\)\(%s \+ 0x0\)" % g
        kinds = {re.sub(r" const$", "", x).strip() for x in re.findall(access, out)}
        if len(kinds) != 1 or len(re.findall(r"\b%s\b" % g, out)) != \
                len(re.findall(access, out)) + 1:
            continue
        ty = kinds.pop()
        out = re.sub(access, g, out).replace(
            m[0], "extern %s%s%s;\n" % (ty, "" if ty.endswith("*") else " ", g))
    return [out] if out != code else []


def stepwise(code: str) -> list[str]:
    """`X = (a | b)` computed in a variable that starts as `a`."""
    out = []
    for k, m in enumerate(re.finditer(
            r"^( *)(\S+) = \((\w+) ([|&+^*-]) (.+)\);$", code, re.M)):
        if "->" in m[2] or "*(" in m[2]:
            out.append(code[:m.start()] + "{0}unsigned int t{5} = {2};\n{0}t{5} {3}= {4};\n"
                       "{0}{1} = t{5};".format(m[1], m[2], m[3], m[4], m[5], k) + code[m.end():])
    return out


def held(code: str) -> list[str]:
    """The parameters held in variables from the start: all, and each."""
    m = SIGNATURE.search(code)
    if not m or m[2] in ("", "void"):
        return []
    body, out = code[m.end():], []
    ps = [re.match(r"(.*?)(\w+)$", p) for p in m[2].split(", ")]
    ps = [(p[1], p[2]) for p in ps if re.search(r"\b%s\b" % p[2], body)
          and not re.search(r"&%s\b|\b%s\." % (p[2], p[2]), body)]
    for some in ([ps] if len(ps) > 1 else []) + [[p] for p in ps]:
        new, first = body, ""
        for ty, name in some:
            new = re.sub(r"\b%s\b" % name, "m_" + name, new)
            first += "    %sm_%s = %s;\n" % (ty, name, name)
        out.append(code[:m.end()] + first + new)
    return out


def conditions(text: str) -> list[str]:
    """The conditions `&&` joins, outside every bracket."""
    out, depth, last = [], 0, 0
    for i, c in enumerate(text):
        depth += (c in "([") - (c in ")]")
        if not depth and text.startswith(" && ", i):
            out.append(text[last:i])
            last = i + 4
    return out + [text[last:]]


LOADED = re.compile(r"\*\(char \*const \*\)(\(.+\)) != 0$")


def looked_up(code: str) -> list[str]:
    """An object found by its number in a table of pointers - the number in
    the table, an object there, the object's own number the same -, found by
    an inline function that returns it or 0."""
    m = re.search(r"^((?:[\w{}]+ )+\*?)\{fn\}(?:_is)?\(([^)\n]*)\)\n\{\n", code, re.M)
    test = re.search(r"^( +)if \((.+)\) \{\n", code[m.end():], re.M) if m else None
    if not test or "||" in test[2]:
        return []
    terms = conditions(test[2])
    for k, term in enumerate(terms):
        at = LOADED.match(term)
        own = at and re.search(r"\(\*\((struct \{fn\}_s\d+) \*const \*\)%s\)->"
                               % re.escape(at[1]), code[m.end():])
        if not own:
            continue
        names = sorted(set(re.findall(r"\b[prxv]\d+\b", at[1])))
        def about(text):
            used = set(re.findall(r"\b[prxv]\d+\b", text))
            return used and used <= set(names)
        first, last = k, k + 1
        while first and about(terms[first - 1]):
            first -= 1
        while last < len(terms) and own[0] in terms[last] and about(terms[last]):
            last += 1
        types = [re.search(r"((?:[\w{}]+ )+\*?)%s\b(?=[,;)]| = )" % n, code[m.start():]) for n in names]
        if not all(types):
            return []
        where = own[0][1:-3]
        inner = " && ".join(["o != 0"] + [t.replace(own[0], "o->") for t in terms[first:last]
                                          if own[0] in t])
        outer = " && ".join(t for t in terms[first:k])
        ask = "(o = {fn}_get(%s)) != 0" % ", ".join(names)
        lookup = "static inline %s *{fn}_get(%s)\n{\n" % (own[1], ", ".join(
            t[1] + n for t, n in zip(types, names)))
        body = "%s    {0}%s *o = %s;\n    {0}if (%s) {{\n        {0}return o;\n    {0}}}\n" % (
            "", own[1], where, inner.replace("{", "{{").replace("}", "}}"))
        body = body.replace("*o = " + where, "*o = " + where.replace("{", "{{").replace("}", "}}")) \
            .replace(own[1] + " *o", own[1].replace("{", "{{").replace("}", "}}") + " *o")
        if outer:
            lookup += "    if (%s) {\n%s    }\n" % (outer, body.format("    "))
        else:
            lookup += body.format("")
        lookup += "    return 0;\n}\n\n"
        rest = code[m.end():].replace(test[2], " && ".join(terms[:first] + [ask] + terms[last:]), 1)
        rest = rest.replace(own[0], "o->").replace(own[0][1:-3], "o")
        return [code[:m.start()] + lookup + code[m.start():m.end()] + "    %s *o;\n" % own[1] + rest]
    return []


def numbers(code: str) -> list[str]:
    """A pointer handed over as a number: the parameter an `int`, the
    pointer made from it."""
    m, out = SIGNATURE.search(code), []
    if not m or m[2] in ("", "void"):
        return out
    ps = m[2].split(", ")
    for k, p in enumerate(ps):
        q = re.match(r"(.+\*)(p\d+)$", p)
        if q:
            some = ps[:k] + ["int n_" + q[2]] + ps[k + 1:]
            out.append(code[:m.start(2)] + ", ".join(some) + ")\n{\n    %s%s = (%s)n_%s;\n" % (
                q[1], q[2], q[1].strip(), q[2]) + code[m.end():])
    return out


def widened(code: str) -> list[str]:
    """An address that is handed over more than once, or handed over and
    returned, held as the 64-bit number the calls take."""
    m, out = SIGNATURE.search(code), []
    if not m:
        return out
    body = code[m.end():]
    places = []
    for p in m[2].split(", "):
        q = re.match(r"(.+?)(p\d+)$", p)
        if q and (q[1].endswith("*") or q[1].strip() in ("int", "unsigned int")):
            places.append((q[1].strip(), q[2], 0))
    for d in re.finditer(r"^    ((?:struct )?[\w{}]+ \*|int |unsigned int )(\w+) = .*;\n", body, re.M):
        places.append((d[1].strip(), d[2], d.end()))
    for ty, name, at in places:
        cast = "(%s)(unsigned int)w_%s" % (ty, name) if ty != "unsigned int" else "(unsigned int)w_" + name
        rest = re.sub(r"(?<=[(,] )%s(?=[,)])|(?<=\()%s(?=[,)])" % (name, name), cast, body[at:])
        rest = re.sub(r"\breturn %s;" % name, "return %s;" % cast, rest)
        if rest.count("w_" + name) > 1:
            out.append(code[:m.end()] + body[:at] + "    unsigned long long w_%s = (unsigned int)%s;\n"
                       % (name, name) + rest)
    return out


BIT = re.compile(r"\breturn \(([01]) & 1\);")
LAST_BIT = re.compile(r"^        return \(([01]) & 1\);$", re.M)


def one_bit(code: str) -> list[str]:
    """A function that returns 0 or 1 cut to one bit, on its ways out: a
    `_Bool` returned as a number, an inline function's or a variable's."""
    m = SIGNATURE.search(code)
    if not m or not BIT.search(code) or len(re.findall(r"\breturn\b", code)) \
            != len(BIT.findall(code)):
        return []
    head, body = code[:m.start()], code[m.end():]
    names = "" if m[2] == "void" else ", ".join(re.search(r"\w+$", p)[0]
                                                 for p in m[2].split(", "))
    out = [head + "static inline _Bool {fn}_is(%s)\n{\n" % m[2]
           + BIT.sub(r"return \1;", body).rstrip("\n")
           + "\n\nunsigned int {fn}(%s)\n{\n    return {fn}_is(%s);\n}\n" % (m[2], names)]
    begin = head + "unsigned int {fn}(%s)\n{\n" % m[2]
    sides = re.search(r"^    \} else \{\n        return \(([01]) & 1\);\n    \}\n\}\n*$", body, re.M)
    if sides and len(BIT.findall(body)) == len(LAST_BIT.findall(body)) == 2:
        first = LAST_BIT.sub(r"        z = \1;", body[:sides.start()])
        out.append(begin + "    _Bool z = %s;\n" % sides[1] + first + "    }\n    return z;\n}\n")
        out.append(begin + "    _Bool z;\n" + first + "    } else {\n        z = %s;\n    }\n"
                   "    return z;\n}\n" % sides[1])
    return out


def bit_arguments(code: str) -> list[str]:
    """A variable that is 0 or 1 only, a `_Bool`, handed over as a number."""
    out = []
    for m in re.finditer(r"^( +)(?:unsigned )?int (\w+)(?=;$| = )", code, re.M):
        name = m[2]
        sets = re.findall(r"\b%s = (.*?);" % name, code)
        if not sets or not all(re.fullmatch(r"\(?[01](?: & 1\))?", s) for s in sets):
            continue
        new = code[:m.start()] + "%s_Bool %s" % (m[1], name) + code[m.end():]
        new = re.sub(r"\b(%s = )\(([01]) & 1\);" % name, r"\1\2;", new)
        out.append(new)
        for call in re.finditer(r"(\{callee:\w+\})\(((?:[^()]|\((?:[^()]|\([^()]*\))*\))*)\);", new):
            args = split_arguments(call[2])
            proto = re.search(r"^extern .+?%s\((.*?)\)(?= __attr|;)" % re.escape(call[1]), new, re.M)
            kinds = proto[1].split(", ") if proto else []
            for k, arg in enumerate(args[:len(kinds)]):
                if arg == name:
                    for ty in ("_Bool", "unsigned int"):
                        some = kinds[:k] + [ty] + kinds[k + 1:]
                        out.append(new[:proto.start(1)] + ", ".join(some) + new[proto.end(1):])
    return out


def split_arguments(text: str) -> list[str]:
    out, depth, last = [], 0, 0
    for i, c in enumerate(text):
        depth += (c in "([") - (c in ")]")
        if c == "," and not depth:
            out.append(text[last:i].strip())
            last = i + 1
    return out + [text[last:].strip()]


def plain(code: str) -> list[str]:
    """The arguments and the results without the conversions to `int`."""
    new = re.sub(r"\(int\)([pr]\d+)\b", r"\1", code)
    return [new] if new != code else []


def swapped(code: str) -> list[str]:
    """`if (!c) { B } else { A }` for `if (c) { A } else { B }`."""
    out = []
    for m in re.finditer(r"^( +)if \((.+)\) \{\n((?:\1 .*\n)+)\1\} else \{\n((?:\1 .*\n)+)\1\}\n",
                         code, re.M):
        cond = re.fullmatch(r"(.+) (==|!=) (\S+)", m[2])
        if cond and "&&" not in m[2] and "||" not in m[2]:
            test = "%s %s %s" % (cond[1], {"==": "!=", "!=": "=="}[cond[2]], cond[3])
        else:
            test = "!(%s)" % m[2]
        out.append(code[:m.start()] + "%sif (%s) {\n%s%s} else {\n%s%s}\n" % (
            m[1], test, m[4], m[1], m[3], m[1]) + code[m.end():])
    return out


def as_elements(code: str) -> list[str]:
    return [c for way in ppu_elements.WAYS if (c := ppu_elements.elements(code, way))]


# ---------------------------------------------------------------- one index
COUNTED = re.compile(r"( *)for \((i\d+) = 0; \2 < (.+); \2\+\+\) \{$")
STEPPED = re.compile(r" *(x\d+)(?: ([+-])= (0x[0-9a-f]+|\d+)|(\+\+)|(--)| = (x\d+));$")
STARTED = re.compile(r" *(?:[\w ]+[ *])?(x\d+) = (.+);$")
AT_LEAST = re.compile(r"( *)if \(\(int\)(.+) > 0\) \{$")


def closing(lines: list[str], at: int) -> int | None:
    """The line that closes the block the line `at` opens."""
    pad = lines[at][:len(lines[at]) - len(lines[at].lstrip())]
    return next((i for i in range(at + 1, len(lines)) if lines[i].startswith(pad + "}")), None)


def number_of(text: str) -> int | None:
    text = text.strip("()")
    try:
        return int(text, 0)
    except ValueError:
        return None


def indexed(code: str) -> list[str]:
    """A counted loop whose pointers and numbers go on by the same step at
    each round, written with the index alone: `p[i]` where the compiler
    keeps the address of the element."""
    lines = code.split("\n")
    out = []
    for at, line in enumerate(lines):
        m = COUNTED.match(line)
        end = closing(lines, at) if m else None
        if end is None:
            continue
        pad, i = m.group(1), m.group(2)
        steps, k = {}, end - 1
        while k > at and (s := STEPPED.match(lines[k])) and s.group(1) not in steps:
            steps[s.group(1)] = (k, s)
            k -= 1
        starts, k = {}, at - 1
        while k >= 0 and lines[k].startswith(pad) and lines[k][len(pad):len(pad) + 1] != " ":
            s = STARTED.match(lines[k])
            if s and s.group(1) in steps and s.group(1) not in starts:
                starts[s.group(1)] = (k, s.group(2))
            elif not s and not re.match(r" *[\w ]+[ *]\w+;$", lines[k]):
                break
            k -= 1
        sizes = {}
        for x, (_k, s) in steps.items():
            if not s.group(6):
                sizes[x] = 1 if s.group(4) else -1 if s.group(5) else \
                    int(s.group(3), 0) * (1 if s.group(2) == "+" else -1)
        given, gone = {}, set()
        for x, (k, s) in steps.items():
            if x not in starts:
                continue
            first = starts[x][1]
            if s.group(6):                      # what another held the round before
                y = s.group(6)
                if y not in sizes or y not in starts:
                    continue
                step, other = sizes[y], starts[y][1]
                if not lags(first, other, step) or steps[y][0] < k:
                    continue
            else:
                step = sizes[x]
            rest = "\n".join(lines[end + 1:])
            body = "\n".join(lines[j] for j in range(at + 1, end) if j != k)
            uses = [y for y, (_j, t) in steps.items() if t.group(6) == x]
            if re.search(r"\b%s\b" % x, rest) or re.search(
                    r"&%s\b|\b%s(?: [-+*/|&^]?= |\+\+|--)" % (x, x), body):
                continue
            n = number_of(first)
            if n is None and re.search(r"char \*%s\b" % x, code) and re.fullmatch(r"\w+", first):
                first = "(char *)" + first
            if step == 1 and n is not None:
                value = i if n == 0 else "(%s + %d)" % (i, n)
            else:
                value = "(%s + (%s * 0x%x))" % (first, i, step) if step > 0 \
                    else "(%s - (%s * 0x%x))" % (first, i, -step)
                if n == 0:
                    value = "(%s * 0x%x)" % (i, step) if step > 0 else value
            given[x] = (value, uses)
            gone |= {k, starts[x][0]}
        # one that another still follows stays
        while True:
            kept = {x for x, (_v, uses) in given.items() if any(u not in given for u in uses)}
            if not kept:
                break
            for x in kept:
                del given[x]
                gone -= {steps[x][0], starts[x][0]}
        if not given:
            continue
        new = []
        for j, text in enumerate(lines):
            if j in gone:
                continue
            if at < j < end:
                text = re.sub(r"\bx\d+\b", lambda w: given.get(w[0], (w[0],))[0], text)
            new.append(text)
        done = "\n".join(new)
        for x in given:
            done = re.sub(r"\n *[\w ]+[ *]%s;(?=\n)" % x, "", done)
        out.append(done)
        out += [c for way in ppu_elements.WAYS if (c := ppu_elements.elements(done, way))]
    return out + [c for d in out[:4] for c in counted_int(d)]


def lags(first: str, other: str, step: int) -> bool:
    """Whether the value `first` is `other` less the step."""
    def total(text):
        parts = ppu_elements.terms(text)
        plain = [t for t in parts if not ppu_elements.NUMBER.match(t)]
        return sorted(plain), sum(int(t, 0) for t in parts if t not in plain)
    a, b = total(first), total(other)
    return a[0] == b[0] and a[1] == b[1] - step


def counted_int(code: str) -> list[str]:
    """A signed count: the test that it is above zero is the loop's."""
    lines = code.split("\n")
    for at, line in enumerate(lines):
        m = AT_LEAST.match(line)
        end = closing(lines, at) if m else None
        if end is None or lines[end].strip() != "}":
            continue
        inside = lines[at + 1:end]
        k = next((j for j, t in enumerate(inside) if (c := COUNTED.match(t))
                  and c.group(3) == m.group(2)), None)
        if k is None or closing(inside, k) != len(inside) - 1:
            continue
        i = COUNTED.match(inside[k]).group(2)
        inside[k] = inside[k].replace("< " + m.group(2), "< (int)" + m.group(2))
        done = "\n".join(lines[:at] + [t[4:] for t in inside] + lines[end + 1:])
        return [done, re.sub(r"\bunsigned int %s;" % i, "int %s;" % i, done)]
    return []


WHILE = re.compile(r"( *)\} while \((.+)\);$")
UNTIL = re.compile(r"(?:(?P<n>.+) (?P<g>>|!=) (?P<x>x\d+)|(?P<y>x\d+) (?P<l><|!=) (?P<m>.+))$")


def one_expression(text: str) -> bool:
    depth = 0
    for c in text:
        depth += (c in "([") - (c in ")]")
        if depth < 0:
            return False
    return not depth and not re.search(r" (?:&&|\|\||\?|:|[<>=!]=|<|>) ", re.sub(r"\([^()]*\)", "", text))


def counted(code: str) -> list[str]:
    """A loop that ends with the test of a number that goes up by one from
    zero, written `for`; the test before it that there is a round is the
    loop's."""
    lines = code.split("\n")
    out = []
    for end, line in enumerate(lines):
        m = WHILE.match(line)
        if not m:
            continue
        pad, test = m.group(1), m.group(2)
        at = next((k for k in range(end - 1, -1, -1) if lines[k] == pad + "do {"), None)
        if at is None:
            continue
        gone, plus_one = set(), 0
        flag = re.fullmatch(r"again\d+", test)
        if flag:                                # the test made before the steps
            k = next((k for k in range(end - 1, at, -1)
                      if lines[k].startswith("%s    %s = " % (pad, test))), None)
            if k is None:
                continue
            gone.add(k)
            test, plus_one = lines[k].split(" = ", 1)[1].rstrip(";"), 1
        u = UNTIL.match(test)
        if not u:
            continue
        x, n = (u["x"], u["n"]) if u["x"] else (u["y"], u["m"])
        how = u["g"] or u["l"]
        if not one_expression(n):
            continue
        up = [k for k in range(at + 1, end) if lines[k] == "%s    %s++;" % (pad, x)]
        first = [k for k in range(at) if re.fullmatch(r" *(?:[\w ]+ )?%s = 0;" % x, lines[k])]
        if len(up) != 1 or not first or any(
                re.search(r"\b%s\b" % x, lines[k]) for k in range(up[0] + 1, end)):
            continue
        gone |= {up[0], first[-1]}
        if plus_one:
            c = number_of(n)
            if c is None or how not in ("!=", ">", "<"):
                continue
            n = "0x%x" % (c + 1)
        held = re.fullmatch(r"x\d+", n)
        if held:                                # the count, read again at the end of the round
            k = next((k for k in range(end - 1, at, -1)
                      if lines[k].startswith("%s    %s = " % (pad, n))), None)
            if k is None or len(re.findall(r"\b%s\b" % n, code)) > 3:
                continue
            gone.add(k)
            n = lines[k].split(" = ", 1)[1].rstrip(";")
        i = next(t for t in ("i%d" % k for k in range(99)) if not re.search(r"\b%s\b" % t, code))
        typed = re.search(r"^ *([\w ]+) %s(?: = 0)?;$" % x, code, re.M)
        kind = typed.group(1).strip() if typed else "int"
        # the test before the loop
        guard = close = None
        if number_of(n) is None:
            k = at - 1
            while k >= 0 and lines[k].startswith(pad) and lines[k].strip() != "{":
                k -= 1
            g = re.match(r"( *)if \((.+) (?:!=|>) 0\) \{$", lines[k]) if k >= 0 else None
            if g and len(g.group(1)) + 4 == len(pad):
                same = g.group(2)
                if re.fullmatch(r"v\d+", same):
                    d = next((j for j in range(k) if re.fullmatch(
                        r" *[\w ]+[ *]%s = %s;" % (same, re.escape(n)), lines[j])), None)
                    if d is not None:
                        if len(re.findall(r"\b%s\b" % same, code)) == 2:
                            gone.add(d)
                        same = n
                close = closing(lines, k)
                if same == n and close is not None and lines[close].strip() == "}" \
                        and close > end:
                    guard = k
                else:
                    close = None
        new = []
        for j, text in enumerate(lines):
            if j in gone or j in (guard, close):
                continue
            if j == at:
                new.append("%s%s %s;" % (pad, kind, i))
                text = "%sfor (%s = 0; %s < %s; %s++) {" % (pad, i, i, n, i)
            elif j == end:
                text = pad + "}"
            if guard is not None and guard < j < close:
                if j == at:
                    new[-1] = new[-1][4:]
                text = text[4:]
            new.append(re.sub(r"\b%s\b" % x, i, text))
        done = "\n".join(new)
        done = re.sub(r"\n *(?:[\w ]+ )%s;(?=\n(?:.*\n)*? *[\w ]+ %s;\n)" % (i, i), "", done)
        done = re.sub(r"\n *_Bool %s;(?=\n)" % flag[0], "", done) if flag else done
        out.append(done)
        out += indexed(done)
    return out


MADE = r"\{callee:[0-9A-F]+\}\([^\n]*\)"


def handles(code: str) -> list[str]:
    """The small objects the calls return (ppu_handles) held in a variable
    or not: the two have their slots of the frame in another order."""
    if "struct {fn}_handle {" not in code:
        return []
    made = {m[1] for m in re.finditer(r"^extern struct \{fn\}_handle (\{callee:[0-9A-F]+\})\(", code, re.M)}
    out, free = [], 1 + max([int(n) for n in re.findall(r"\bh_(\d+)\b", code)] or [-1])
    for m in re.finditer(r"^( *)struct \{fn\}_handle (h_\d+) = (%s);\n" % MADE, code, re.M):
        rest = code[m.end():]
        if len(re.findall(r"\b%s\b" % m[2], code)) == 2 and m[2] + ".f_0" in rest:
            out += ppu_handles.at_once(code[:m.start()], rest, m[1], m[2], m[3])
        elif len(re.findall(r"\b%s\b" % m[2], code)) == 1:
            out.append(code[:m.start()] + "%s%s;\n" % (m[1], m[3]) + rest)
    for m in re.finditer(r"^( +)(?:(\S[^\n]*? = ))?((\{callee:[0-9A-F]+\})\([^\n]*\))(\.f_0)?;$", code, re.M):
        if m[4] not in made or bool(m[2]) != bool(m[5]):
            continue
        out.append(code[:m.start()] + "%sstruct {fn}_handle h_%d = %s;" % (m[1], free, m[3])
                   + ("\n%s%sh_%d.f_0;" % (m[1], m[2], free) if m[2] else "") + code[m.end():])
    return out


def float_zeros(code: str) -> list[str]:
    """The words the code only clears declared as floats: the two zeros are
    not the same value to the compiler, each has a register of its own."""
    out, every = [], code
    for m in re.finditer(r"^struct (\{fn\}_s\d+) \{\n((?:    .*\n)*)\}", code, re.M):
        names = set(re.findall(r"\bstruct %s \*?(\w+)(?=[;,)\[ ])" % re.escape(m[1]), code))
        for f in re.findall(r"^    (?:unsigned )?int (f_[0-9a-f]+);$", m[2], re.M):
            if not names:
                break
            use = r"\b(?:%s)->%s\b" % ("|".join(sorted(map(re.escape, names))), f)
            clears = re.compile(r"(%s = )0;" % use)
            n = len(re.findall(use, code))
            if not n or n != len(clears.findall(code)):
                continue
            field = re.compile(r"(^struct %s \{\n(?:    .*\n)*?    )(?:unsigned )?int (%s;)" % (re.escape(m[1]), f), re.M)

            def told(text):
                return field.sub(r"\1float \2", clears.sub(r"\g<1>0.0f;", text), count=1)
            out.append(told(code))
            every = told(every)
    if len(out) > 1:
        out.append(every)
    return out


def as_cplusplus(code: str) -> list[str]:
    """The code compiled as C++, or as C again (ppu_cxx.with_cplusplus)."""
    if code.startswith(ppu_cxx.MARK):
        return [code[len(ppu_cxx.MARK):]]
    return [] if ppu_handles.is_class(code) else [ppu_cxx.MARK + code]


READ = re.compile(r"\b(\w+)->(f_[0-9a-f]+)\b(?!\[|\.)")


def loaded(code: str) -> list[str]:
    """A field the statements of a block read more than once held in a
    variable: the compiler then has the value in a register, and compares
    it there, without a branch."""
    out, kinds = [], {}
    for m in re.finditer(r"^struct (\{fn\}_s\d+) \{\n((?:    .*\n)*)\}", code, re.M):
        for f in re.finditer(r"^    ([\w ]+?(?: \*)?) ?(f_[0-9a-f]+);$", m[2], re.M):
            for v in re.findall(r"\bstruct %s \*?(\w+)(?=[;,)\[ ])" % re.escape(m[1]), code):
                kinds[v, f[2]] = f[1]
    lines, free = code.split("\n"), 1 + max([int(n) for n in re.findall(r"\bw(\d+)\b", code)] or [-1])
    begin = next((i for i, x in enumerate(lines) if x == "{"), None)
    if begin is None:
        return []

    def reads(line: str, text: str) -> int:
        left = re.match(r"^ *(\S[^=]*?) = (?!=)", line)
        n = len(re.findall(r"(?<!&)\b%s\b(?![\[.])" % re.escape(text), line))
        return n - (left is not None and left[1] == text)

    for text in sorted({m[0] for m in READ.finditer("\n".join(lines[begin:]))}):
        kind = kinds.get(tuple(text.split("->")))
        if kind is None or kind in ("float", "double"):
            continue
        at = begin + 1
        while at < len(lines):
            if not reads(lines[at], text) or lines[at].lstrip().startswith(("}", "while", "for")):
                at += 1
                continue
            pad = len(lines[at]) - len(lines[at].lstrip())
            stop, n = at, 0
            while stop < len(lines) and (not lines[stop].strip() or
                                         len(lines[stop]) - len(lines[stop].lstrip()) >= pad):
                n += reads(lines[stop], text)
                stop += 1
                if re.match(r"^ *%s = (?!=)" % re.escape(text), lines[stop - 1]) or \
                        "{callee:" in lines[stop - 1]:
                    break
            if n > 1:
                name = "w%d" % free
                new = [re.sub(r"(?<!&)\b%s\b(?![\[.])(?! = (?!=))" % re.escape(text), name, x)
                       for x in lines[at:stop]]
                out.append("\n".join(lines[:at] + ["%s%s%s%s = %s;" % (
                    " " * pad, kind, "" if kind.endswith("*") else " ", name, text)] + new + lines[stop:]))
            at = max(stop, at + 1)
    return out


FORMS = (as_elements, indexed, counted, counted_int, scalars, stepwise, looked_up, numbers, widened, one_bit, bit_arguments, plain, swapped, held, handles, moved,
         float_zeros, loaded, as_cplusplus, flipped)


def rewrites(code: str, forms=FORMS) -> list[str]:
    """The codes one step away."""
    out = {code: None}
    for form in forms:
        for c in form(code):
            out.setdefault(c)
    return list(out)[1:LIMIT + 1]


# ---------------------------------------------------------------- how close
def shape(word: int) -> int:
    """An instruction without what the link writes in it: where a branch
    goes, and the place of a TOC entry."""
    op = word >> 26
    if op == 18:
        return word & 0xFC000003
    if op == 16:
        return word & 0xFFFF0003
    if (32 <= op < 56 or op in (14, 15, 58, 62)) and word >> 16 & 31 == 2:
        return word & 0xFFFF0000
    return word


def shapes(data: bytes) -> list[int]:
    return [shape(int.from_bytes(data[i:i + 4], "big")) for i in range(0, len(data) - 3, 4)]


def closeness(got: list, want: list) -> float:
    """How close two lists of instructions are, 1 when they are the same."""
    if got == want:
        return 1.0
    return min(difflib.SequenceMatcher(None, got, want, autojunk=False).ratio(), 0.9999)


# ---------------------------------------------------------------- the search
LOW = 0.6               # the closeness a function's best variant needs
ROUNDS = 6
KEPT = 2                # the variants a round goes on from


def near(best: dict, compare, low: float = LOW, rounds: int = ROUNDS, forms=FORMS) -> dict:
    """{function: (names of the steps, flags, code)} of the functions one
    of whose variants gives the retail code some steps away.

    `best` gives for each function the (closeness, flags, code) of its
    variants; `compare` takes a list of (function, number, flags, code)
    and gives {(function, number): closeness}, 1 for the retail code.  A
    function goes on while a step brings it closer, and one round more at
    the same distance: two changes may be needed for one of them to show."""
    now = {}
    for fn, variants in best.items():
        close, flags, code = max(variants, key=lambda v: v[0])
        if low <= close < 1:
            now[fn] = (close, flags, [(code, ())])
    tried = {fn: {code for code, _steps in codes} for fn, (_c, _f, codes) in now.items()}
    idle = dict.fromkeys(now, 0)
    done, count = {}, 0
    for _round in range(rounds):
        cands, steps = [], {}
        for fn, (_close, flags, codes) in now.items():
            for code, before in codes:
                for form in forms:
                    for c in rewrites(code, (form,)):
                        if c not in tried[fn]:
                            tried[fn].add(c)
                            steps[fn, count] = (c, before + (form.__name__,))
                            cands.append((fn, count, flags, c))
                            count += 1
        if not cands:
            break
        found = {}
        for (fn, n), close in compare(cands).items():
            if close is not None:
                found.setdefault(fn, []).append((close,) + steps[fn, n])
        for fn, (close, flags, _codes) in list(now.items()):
            reached = sorted(found.get(fn, []), key=lambda v: -v[0])
            top = reached[0][0] if reached else 0
            if top == 1:
                done[fn] = (reached[0][2], flags, reached[0][1])
            idle[fn] = 0 if top > close else idle[fn] + 1
            if top == 1 or top < close or idle[fn] > 1:
                del now[fn]
                continue
            now[fn] = (top, flags, [(c, how) for x, c, how in reached if x == top][:KEPT])
    return done
