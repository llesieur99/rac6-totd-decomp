#!/usr/bin/env python3
"""The forms GCC 4.0.2 needs, the second compiler of the retail build.

It trusts the types where GCC 4.1.1 extends again: a call's result is
extended to the register only when the callee's type is not the one the
code wants, and a value the caller writes for an argument only when the
argument's type asks for it.  So the instructions tell the types apart, and
the lifter's text, written for GCC 4.1.1, is given these other forms:

* `unsigned-result`: a callee that returns an `unsigned int` where the code
  extends the sign of the result;
* `unsigned-argument`: an `unsigned int` argument where the code passes a
  value it computed without extending its sign;
* `named-address`: the address of an element named before the offset of its
  field, where the code adds the two apart;
* `table-end`: a loop over a table that ends at the table's own end, where
  the code compares the two addresses without their sign;
* `volatile`: a structure of the program that is `volatile`, where the code
  reads a field again, or reads one for nothing.

Each form is C the compiler compiles; the screen and the gate decide.
"""

from __future__ import annotations

import re

COMPILER = "4.0.2"
MOST = 6                                # the combinations of forms of a variant
MAX_VARIANTS = 400                      # the variants with a form of this file

PROTOTYPE = re.compile(r"^extern (?P<type>[^{}\n]*?)(?P<name>\{callee:[0-9A-F]+\})"
                       r"\((?P<args>[^\n]*?)\)(?P<end>[^()\n]*(?:\(\([^\n]*\)\)\)?)?);$", re.M)
OFFSET = re.compile(r"\+ (g_[0-9A-F]{8})\) \+ (0x[0-9a-f]+|\d+)\)")
GLOBAL = re.compile(r"^extern (struct \{fn\}_s\d+ g_[0-9A-F]{8}(?:\[\])?;)$", re.M)


def arguments(text: str, start: int) -> tuple[list[str], int]:
    """The arguments of the call whose first one starts at `start`, and the
    end of the call."""
    out, depth, at, first = [], 1, start, start
    while depth:
        ch = text[at]
        depth += (ch in "([{") - (ch in ")]}")
        if (ch == "," and depth == 1) or not depth:
            if text[first:at].strip():
                out.append(text[first:at].strip())
            first = at + 1
        at += 1
    return out, at


def body_of(code: str) -> int:
    """Where the function's body starts."""
    at = code.find("{fn}(")
    return max(code.find("\n{\n", at), 0)


def unsigned_results(code: str) -> str | None:
    """The callees that return an `int` return an `unsigned int`."""
    out = PROTOTYPE.sub(lambda m: m.group(0).replace("extern int ", "extern unsigned int ", 1)
                        if m.group("type") == "int " else m.group(0), code)
    out = out.replace("((int(*)(", "((unsigned int(*)(")
    return out if out != code else None


def unsigned_arguments(code: str) -> str | None:
    """The `int` arguments that take a value the function computes are
    `unsigned int`."""
    body = body_of(code)

    def retyped(m) -> str:
        types = [t.strip() for t in m.group("args").split(",")]
        computed = set()
        for call in re.finditer(re.escape(m.group("name")) + r"\(", code[body:]):
            given, _end = arguments(code, body + call.end())
            computed |= {i for i, a in enumerate(given) if a.startswith("(")}
        new = ["unsigned int" if t == "int" and i in computed else t for i, t in enumerate(types)]
        return "extern %s%s(%s)%s;" % (m.group("type"), m.group("name"), ", ".join(new), m.group("end"))

    if PROTOTYPE.search(code) is None:
        return None
    out = PROTOTYPE.sub(retyped, code)
    return out if out != code else None


def named_addresses(code: str) -> str | None:
    """The sum of a table's address and a scaled index, named before the
    offset of the field is added."""
    body = body_of(code)
    names: dict[str, str] = {}
    out, lines = [], code[body:].split("\n")
    for line in lines:
        before = []
        while (m := OFFSET.search(line)) is not None:
            # back to the parenthesis that opens the first sum
            at, depth = m.start(), 1
            while depth and at:
                at -= 1
                depth += (line[at] == ")") - (line[at] == "(")
            if depth or line[at - 1:at] != "(":
                return None
            total = line[at:m.end(1) + 1]
            if total not in names:
                names[total] = "b%d" % len(names)
                before.append("%schar *%s = %s;" % (re.match(r" *", line).group(0), names[total], total))
            line = "%s(%s + %s)%s" % (line[:at - 1], names[total], m.group(2), line[m.end():])
        out += before + [line]
    if not names or any(re.match(r" *(?:case|else|if|for|while)\b", b) for b in out if "char *b" in b):
        return None
    return code[:body] + "\n".join(out)


def volatile_globals(code: str) -> str | None:
    """The program's structures the function reads or writes, `volatile`."""
    out = GLOBAL.sub(r"extern volatile \1", code)
    return out if out != code else None


START = re.compile(r"\bchar \*(x\d+) = g_([0-9A-F]{8});")


def table_ends(code: str) -> str | None:
    """The address a loop over a table stops at, as the table's own end and
    not as another variable: the compiler then knows the two are of one
    object."""
    out = code
    for m in START.finditer(code):
        name, start = m.group(1), int(m.group(2), 16)

        def end(t) -> str:
            stop = int(t.group("a") or t.group("b"), 16)
            if not 0 < stop - start < 0x10000:
                return t.group(0)
            total = "g_%08X + %#x" % (start, stop - start)
            return "while (%s != %s);" % ((name, total) if t.group("a") else (total, name))

        out = re.sub(r"while \((?:%s != g_(?P<a>[0-9A-F]{8})|g_(?P<b>[0-9A-F]{8}) != %s)\);"
                     % (name, name), end, out)
    if out == code:
        return None
    body = body_of(out)
    return re.sub(r"^extern [^\n]*\b(g_[0-9A-F]{8})\[\];\n",
                  lambda m: m.group(0) if m.group(1) in out[body:] else "", out, flags=re.M)


def texts(rows: list) -> list[tuple[str, list[str]]]:
    """(mnemonic, operands) of each instruction."""
    out = []
    for _word, text in rows:
        parts = text.split("#")[0].strip().split(None, 1)
        out.append((parts[0], [o.strip() for o in parts[1].split(",")] if len(parts) > 1 else []))
    return out


def signs(rows: list) -> list:
    """The forms the instructions ask for."""
    found, result, argument = [], set(), set()
    named = again = False
    reads: set = set()
    copies = False
    for mn, ops in texts(rows):
        if mn in ("bl", "bctrl"):
            if argument:
                found.append("arguments")
            result, argument, reads = {"r3"}, set(), set()
            continue
        if mn.startswith("b"):
            continue
        if mn == "cmplw":
            found.append("ends")
        if mn == "extsw" and ops[1] in result:
            found.append("results")
        if mn == "mr" and ops[1] in result:
            result.add(ops[0])
            continue
        if mn == "mr" and re.fullmatch(r"r(?:[3-9]|10)", ops[1]):
            copies = True
        if mn in ("rldic", "rlwinm", "add", "subf", "addi", "mullw") and re.fullmatch(
                r"r(?:[3-9]|10)", ops[0]) and (mn != "addi" or ops[1] != ops[0]):
            argument.add(ops[0])
        elif mn in ("extsw", "clrldi") and ops[0] in argument:
            argument.discard(ops[0])
        if mn == "addi" and ops[0] == ops[1] and ops[0] != "r1":
            named = True
        if mn in ("lwz", "lbz", "lhz", "lfs") and not ops[1].endswith(("(r1)", "(r2)")):
            again |= ops[1] in reads
            reads.add(ops[1])
        if ops and not mn.startswith(("st", "cmp", "fcmp")):
            result.discard(ops[0])
    if named:
        found.append("addresses")
    if again or copies:
        found.append("volatile")
    return list(dict.fromkeys(found))


FORMS = {"results": ("unsigned-result", unsigned_results),
         "arguments": ("unsigned-argument", unsigned_arguments),
         "addresses": ("named-address", named_addresses),
         "ends": ("table-end", table_ends),
         "volatile": ("volatile", volatile_globals)}


def with_second(found: list, rows: list) -> list:
    """The variants, and the forms of each that the instructions ask for,
    alone and together."""
    asked = [FORMS[s] for s in signs(rows)]
    if not asked:
        return found
    out, seen = [], {(flags, code) for _k, flags, code in found}
    for key, flags, code in found:
        made = [(key, code)]
        for name, form in asked:
            for k, c in list(made):
                new = form(c)
                if new is not None:
                    made.append((k + "|" + name, new))
        # the one with every form first: the instructions asked for each
        for k, c in made[:0:-1][:MOST]:
            if (flags, c) not in seen and len(out) < MAX_VARIANTS:
                seen.add((flags, c))
                out.append((k, flags, c))
    return out + found
