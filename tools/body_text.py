"""The header and the explanations of a lifted body, as src/text keeps them.

`lift_bodies.py write` turns each draft the gate matched into the file of
src/text: the claim the gate reads (address, extent, callees, globals, TOC
and slot, flags), the result and the command that reproduces it, what the
code does - read from the lifted structure, not from the C - the extent,
the TOC when the function reads it, and what is still a hypothesis.  The
code is restyled: the literals in their shortest form, the lines folded at
79 columns.
"""
from __future__ import annotations

import os
import re
import struct
import sys
import textwrap

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from ppu_lift import ALIASING, COMPARE_TUNE, FAST, MINIMAL_TOC, NO_SUM, Lifted, float_literal  # noqa: E402

PASSES = {"hash": "its unique bytes", "hash-order": "its repeated bytes, in address order",
          "order": "its order", "shape": "its shape, the immediates masked",
          "call": "a call that names it", "call-site": "the call site of a body matched in both"}
ORD = ["first", "second", "third", "fourth", "fifth", "sixth", "seventh", "eighth", "ninth",
       "tenth", "eleventh", "twelfth", "thirteenth", "fourteenth", "fifteenth", "sixteenth",
       "seventeenth", "eighteenth", "nineteenth", "twentieth"]
ORD += ["twenty-" + word for word in ORD[:9]] + ["thirtieth"] + ["thirty-" + word for word in ORD[:9]]
NUM = ["no", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine", "ten",
       "eleven", "twelve"]
WIDTH = {"unsigned int": "32-bit", "int": "32-bit", "unsigned char": "byte",
         "unsigned short": "16-bit", "short": "16-bit", "unsigned long long": "64-bit",
         "float": "float", "double": "double"}
NBSP = chr(160)


# the string literals of the function being written: address -> text; and
# the functions whose address it takes: descriptor -> name
LITERALS: dict[int, str] = {}
FUNCTIONS: dict[int, str] = {}


class Context:
    """What the text needs from the build: its stubs, which of them are
    import stubs, how many TOC bases its module descriptor gives, the number
    of arguments a routine's own code reads (`ppu_lift.Target.arity`, None
    when it is not measured), and what shows that a routine returns a value
    (`ppu_lift.Target.returns`, None when nothing does)."""

    def __init__(self, stubs: set[int], imports: set[int], bases: int, arity=None, returns=None):
        self.stubs, self.imports, self.bases = stubs, imports, bases
        self.arity = arity or (lambda _address: None)
        self.returns = returns or (lambda _address: None)


def c_text(text: str) -> str:
    """A string literal of C, as the code writes it."""
    escapes = {'"': '\\"', "\\": "\\\\", "\n": "\\n", "\t": "\\t"}
    return '"' + "".join(escapes.get(c, c) for c in text) + '"'


def what(t: str) -> str:
    w = "16-byte" if t.startswith("struct ") else WIDTH.get(t, t)
    return "the byte" if w == "byte" else "the %s field" % w


def num(n: int) -> str:
    return NUM[n] if n < len(NUM) else str(n)


def wrap(text: str, first: int, rest: str = " * ", width: int = 74) -> str:
    """Fill `text` for a comment whose first line already has `first`
    characters. Keep a code span together when it fits on a line."""
    lead = " " * first
    available = width - max(first, len(rest))
    text = re.sub(r"`[^`]*`", lambda m: m[0].replace(" ", NBSP) if len(m[0]) <= available else m[0], text)
    out = textwrap.fill(text, width=width, initial_indent=lead, subsequent_indent=rest,
                        break_on_hyphens=False, break_long_words=False)[first:]
    return out.replace(NBSP, " ")


# what a file in C++ says of a condition its `if` holds whole
TESTS_JOINED = (
    "The tests in one condition.  An `if` joins the tests with `&&`: the side that returns "
    "falls through with a copy of the epilogue of its own, as on the disc.  C lays out the "
    "same `if`, or the tests as two `if`s, otherwise (docs/COMPILER.md, a test and a call as "
    "one truth value).")
CHECKS_JOINED = (
    "The checks that fail into one block.  One `if` joins the failures of the tests with "
    "`||`, and the code they fail into comes once, at the end, after a `goto`: the compiler "
    "then lays out the failure after the first test and each later test away from it, as the "
    "disc does.  Generated bindings check their arguments so, `if (!a || !b) goto error;`; "
    "two `if`s, or the same `if` in C, put the failure out of the way (docs/COMPILER.md, "
    "checks that fail into one block).")

REPORTS = (
    "The checks that report.  Each check is written as an assertion's macro expands, "
    "`(test) ? (void)0 : (void)report(...);`.  In an `if`, C++ lays out the tests a check "
    "joins otherwise than the disc (docs/COMPILER.md, checks that report).")


def language_said(kind: str, several: bool = False) -> str:
    """Why a file is in C++: its place, "file", when C gives the same bytes,
    or its code too, "other"; or why one of that place is in C, "c"."""
    place, around = ("these functions lie", "them") if several else ("this function lies", "it")
    if kind == "c":
        return ("The language.  The file is in C, though the game's own files are C++ where %s: "
                "the same statements in C++ give other bytes, and no C++ form that gives the "
                "disc's is known (docs/COMPILER.md, the language of the game's files)." % place)
    if kind == "file":
        return ("The language.  The file is C++, as the game's own files are where %s: classes "
                "and their destructors are found all around %s, and the source names the "
                "executable keeps end in `.cpp`.  The code does not show it: the same "
                "statements in C give the same bytes (docs/COMPILER.md, the language of the "
                "game's files)." % (place, around))
    return ("The language.  The file is C++, as the game's own files are where %s "
            "(docs/COMPILER.md, the language of the game's files), and the code shows it: the "
            "same statements in C, with the same flags, give other bytes." % place)


def linkage_said(several: bool = False) -> str:
    """What `extern "C"` and the flags of a C++ file are for."""
    return ("The linkage.  `extern \"C\"` keeps the aliases as the symbols the gate places; "
            "the authors' names, and their parameters' types, are not known.  "
            "`-fno-exceptions` keeps the file from naming the exception runtime%s" % (
                "; it is not measured on the code." if several else
                ", and `-ffunction-sections` places the function; neither is measured on the "
                "code."))


def para(text: str) -> str:
    return wrap(text, 3)


def bullets(items: list[str]) -> str:
    return "\n".join(" * * " + wrap(it, 5, rest=" *   ") for it in items)


# ---------------------------------------------------------------- the code
QUOTED_TOKEN = re.compile(r""""(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'""")


def outside_literals(line: str) -> str:
    """Keep the column positions of C punctuation outside quoted tokens."""
    return QUOTED_TOKEN.sub(lambda m: "_" * len(m[0]), line)


def fold(line: str, cont: int | None = None) -> list[str]:
    """A code line over 79 characters, folded after its `=` or its commas,
    or before an operator - `&&` or `||` first, a relation last; `cont` is
    the indent of the lines a test is continued on."""
    if len(line) <= 79:
        return [line]
    indent = len(line) - len(line.lstrip())
    syntax = outside_literals(line)
    assign = syntax.find(" = ")
    if 0 <= assign <= 77:
        lhs, rhs = line[:assign], line[assign + 3:]
        rest = " " * (indent + 4) + rhs
        if len(rest) <= 79:
            return [lhs + " =", rest]
        return [lhs + " ="] + fold(rest)
    m = re.match(r"(\s*)(.*?\()(.*)(\);?)$", syntax)
    if m and ", " in m.group(3):
        args = call_args(line[m.start(3):m.end(3)])
        pad = " " * len(m.group(1) + m.group(2))
        out = []
        for i, x in enumerate(args):
            end = "," if i < len(args) - 1 else m.group(4)
            # a string too long for its line goes on in literals that follow
            # each other, which C joins: the same bytes
            pieces = [x]
            if len(pad + x + end) > 79 and re.fullmatch(r'"(?:[^"\\]|\\.)*"', x):
                pieces = literal_pieces(x, 79 - len(pad), len(end))
            for j, piece in enumerate(pieces):
                out.append((line[:m.end(2)] if i == j == 0 else pad) + piece
                           + (end if j == len(pieces) - 1 else ""))
        if all(len(o) <= 79 for o in out):
            return out
    # A single argument, or the last argument on its own continuation
    # line, has no comma at which to split. Adjacent literals preserve
    # the compiler's original sequence of bytes.
    for token in QUOTED_TOKEN.finditer(line):
        if not token[0].startswith('"') or not re.fullmatch(r"[)\];,]*", line[token.end():]):
            continue
        prefix, suffix = line[:token.start()], line[token.end():]
        room = 79 - len(prefix)
        if room > len(suffix) + 2 and len(token[0]) + len(suffix) > room:
            pieces = literal_pieces(token[0], room, len(suffix))
            return [(prefix if j == 0 else " " * len(prefix)) + part
                    + (suffix if j == len(pieces) - 1 else "") for j, part in enumerate(pieces)]
    # break before a binary operator at the lowest depth, nearest the end;
    # at one depth, before `&&` or `||` rather than another operator
    best, depth, relation = None, 0, None
    for i, ch in enumerate(syntax):
        if ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif ch == " " and indent < i < 79:
            op = re.match(r" (&&|\|\||==|!=|<=|>=|<|>|\+|-|&|\||\^|<<|>>|\*) ", syntax[i:])
            if not op:
                continue
            if op.group(1) in ("==", "!=", "<=", ">=", "<", ">"):
                if relation is None or depth < relation[1] or (depth == relation[1]
                                                               and i > relation[0]):
                    relation = (i, depth, False)
                continue
            logic = op.group(1) in ("&&", "||")
            if best is None or depth < best[1] or (depth == best[1] and (logic, i) > best[2:]):
                best = (i, depth, logic, i)
    best = best or relation
    if best:
        i = best[0]
        if cont is not None or best[2]:
            step = indent + 8 if cont is None else cont
            return [line[:i]] + fold(" " * step + line[i + 1:], step)
        rest = " " * (indent + 8) + line[i + 1:]
        return [line[:i]] + fold(rest)
    raise ValueError("cannot fold: %r" % line)


def call_args(text: str) -> list[str]:
    """The arguments of a call, split at the commas outside parentheses
    and string literals."""
    args, depth, quoted, start, i = [], 0, False, 0, 0
    while i < len(text):
        ch = text[i]
        if quoted:
            if ch == "\\":
                i += 1
            elif ch == '"':
                quoted = False
        elif ch == '"':
            quoted = True
        elif ch == "(":
            depth += 1
        elif ch == ")":
            depth -= 1
        elif text.startswith(", ", i) and depth == 0:
            args.append(text[start:i])
            start = i + 2
            i += 1
        i += 1
    return args + [text[start:]]


def literal_pieces(literal: str, width: int, tail: int) -> list[str]:
    """A string literal cut after its spaces - one without a space there,
    a file's path, after its slashes - into literals of at most `width`
    characters, the last one with `tail` more after it."""
    inner, pieces = literal[1:-1], []
    while len(inner) + 2 + tail > width:
        cut = inner.rfind(" ", 0, width - 2)
        if cut <= 0:
            cut = inner.rfind("/", 0, width - 2)
        if cut <= 0:
            raise ValueError("cannot fold: %r" % literal)
        pieces.append('"%s"' % inner[:cut + 1])
        inner = inner[cut + 1:]
    return pieces + ['"%s"' % inner]


def folded(line: str) -> list[str]:
    """`fold`, each line deeper than the one before; when the lines run
    out of room that way, every line after the first one indent deeper."""
    try:
        return fold(line)
    except ValueError:
        indent = len(line) - len(line.lstrip())
    try:
        return fold(line, indent + 8)
    except ValueError:
        # A deeply nested cast or subexpression may leave no binary
        # operator on the first line. Only insert whitespace between C
        # tokens, and use a fixed indent so successive lines keep room.
        out = []
        continuation = " " * (indent + 4)
        while len(line) > 79:
            syntax = outside_literals(line)
            start = len(line) - len(line.lstrip())
            cuts = [i + 1 for i in range(start, min(79, len(line)))
                    if syntax[i] in " (,"]
            if not cuts:
                raise ValueError("cannot fold: %r" % line)
            cut = cuts[-1]
            out.append(line[:cut].rstrip())
            line = continuation + line[cut:].lstrip()
        return out + [line]


def nice_float(m) -> str:
    bits = struct.unpack(">I", struct.pack(">f", float(m.group(1))))[0]
    return float_literal(bits)


def style(code: str) -> str:
    """The code as src/text writes it."""
    out = []
    for line in restyle(code).splitlines():
        out += folded(line)
    return "\n".join(out) + "\n"


def restyle(code: str) -> str:
    """The code's spelling as src/text writes it, its lines as they are."""
    code = re.sub(r"(?<![\w.])(-?\d+(?:\.\d*)?(?:e[+-]?\d+)?)f\b", nice_float, code)
    code = re.sub(r"\((\w+) \+ 0[xX]0\)", r"\1", code)
    code = re.sub(r" \+ 0[xX]0\)", ")", code)
    code = re.sub(r"0X([0-9A-F]+)", r"0x\1", code)
    code = re.sub(r" \+ -(0x[0-9A-Fa-f]+|\d+)", r" - \1", code)
    code = re.sub(r"0x([0-9a-fA-F]+)", lambda m: "0x" + m.group(1).upper(), code)
    code = re.sub(r"\*\(((?:unsigned |signed )?(?:int|char|short|long long|float|double)) const \*\)",
                  r"*(const \1 *)", code)
    return code


# ---------------------------------------------------------------- what it does
def offset(d: int) -> str:
    """An offset in a field's name: 0x10, or -0x10 below the base."""
    return "0x%X" % d if d >= 0 else "-0x%X" % -d


def listed(items: list[str]) -> str:
    return items[0] if len(items) == 1 else ", ".join(items[:-1]) + " and " + items[-1]


SAME_VALUE = ("extsw", "extsh", "extsb", "zext", "frsp")


def sources(n) -> list:
    """The values an operation is computed from, through the operations it
    is made of; the constants left out."""
    found = []

    def walk(x):
        if x.kind == "OP" or x.kind == "Z":
            for a in x.args[1:] if x.kind == "OP" else x.args:
                if hasattr(a, "kind"):
                    walk(a)
        elif x.kind not in ("K", "KF"):
            found.append(x)
    walk(n)
    return found


def node_text(n, depth: int = 0) -> str:
    k = n.kind
    if k == "P":
        return "its %s argument" % ORD[n.args[0]]
    if k == "F":
        return "its %s floating point argument" % ORD[n.args[0]]
    if k == "K":
        v = n.args[0]
        return "%d" % v if -100 < v < 100 else ("0x%X" % v if v >= 0 else "-0x%X" % -v)
    if k == "L":
        t, base, d = n.args
        if base.kind == "SB":
            return "a local of its frame"
        return "%s at %s of %s" % (what(t), offset(d), base_text(base, depth + 1))
    if k in ("SA", "AP"):
        return "the address of %s" % ("a local of its frame" if k == "SA" else
                                      "its %s argument" % ORD[n.args[0]])
    if k == "A":
        if n.args[0].kind == "L":
            load = n.args[0]
            return "the pointer at %s of %s, advanced by 0x%X" % (
                offset(load.args[2]), base_text(load.args[1], depth + 1), n.args[1])
        return "the address 0x%X bytes into %s" % (n.args[1], node_text(n.args[0], depth + 1))
    if k == "Z":
        return node_text(n.args[0], depth)
    if k == "C":
        return "the result of the %s call" % ORD[n.args[0]]
    if k == "G" and n.args[0] in LITERALS:
        return string_text(LITERALS[n.args[0]])
    if k == "G" and n.args[0] in FUNCTIONS:
        return "the address of the function `%s`" % FUNCTIONS[n.args[0]]
    if k == "G":
        return "the address of the global `g_%08X`" % n.args[0]
    if k == "KF":
        return "the float constant %s" % float_literal(n.args[0])[:-1]
    if k == "OP":
        op = n.args[0]
        if op in SAME_VALUE:
            return node_text(n.args[1], depth)
        texts = []
        for x in sources(n):
            t = node_text(x, depth + 1)
            if t not in texts:
                texts.append(t)
        return "a value computed from %s" % listed(texts) if texts else "a value"
    return "a value"


def arg_nodes(c, types: str) -> list:
    """A call's arguments in the order of its prototype's types: an integer
    in the register of its slot, a float in the next floating point one
    (ppu_lift.call_args)."""
    out, nf = [], 0
    for k, t in enumerate(x.strip() for x in types.split(",")):
        if t in ("float", "double"):
            out.append(c["fsnap"][nf])
            nf += 1
        else:
            out.append(c["snap"][k])
    return out


def base_text(b, depth: int = 0) -> str:
    if b.kind == "P":
        return "the object its %s argument points to" % ORD[b.args[0]] if depth == 0 else \
            "its %s argument" % ORD[b.args[0]]
    if b.kind == "L":
        return "the object pointed to by the pointer at %s of %s" % (
            offset(b.args[2]), base_text(b.args[1], depth + 1))
    if b.kind == "X":
        return "the object at the sum of %s and %s" % (
            node_text(b.args[0], depth + 1), node_text(b.args[1], depth + 1))
    if b.kind == "Z":
        return base_text(b.args[0], depth)
    if b.kind == "A":
        return "the member 0x%X bytes into %s" % (b.args[1], base_text(b.args[0], depth + 1))
    if b.kind == "C":
        return "the object the %s call returns" % ORD[b.args[0]]
    if b.kind == "G" and b.args[0] in LITERALS:
        return string_text(LITERALS[b.args[0]])
    if b.kind == "G" and b.args[0] in FUNCTIONS:
        return "the function `%s`" % FUNCTIONS[b.args[0]]
    if b.kind == "G":
        return "the global `g_%08X`" % b.args[0]
    return "an object"


def store_text(e) -> str:
    if e[2].kind == "SB":
        return "writes %s into a local of its frame" % node_text(e[4])
    field = "%s at %s of %s" % (what(e[1]), offset(e[3]), base_text(e[2]))
    v = e[4]
    if v.kind == "L":
        return "copies %s to %s" % (node_text(v), field)
    if v.kind == "OP" and v.args[0] in ("|", "+", "&", "-", "^") and len(v.args) == 3 \
            and v.args[1].kind == "L" and v.args[1].args[1] is e[2] and v.args[1].args[2] == e[3] \
            and v.args[2].kind == "K":
        k = v.args[2].args[0]
        return {"|": "sets the bits 0x%X of %s" % (k, field),
                "+": "adds %d to %s" % (k, field) if k >= 0 else "subtracts %d from %s" % (-k, field),
                "-": "subtracts %d from %s" % (k, field),
                "&": "keeps only the bits 0x%X of %s" % (k & 0xFFFFFFFF, field),
                "^": "flips the bits 0x%X of %s" % (k, field)}[v.args[0]]
    return "writes %s into %s" % (node_text(v), field)


def stores_text(stores) -> str:
    if len(stores) <= 4:
        parts = [store_text(e) for e in sorted(stores, key=lambda e: e[3])]
        return "It " + "; it ".join(parts) + "."
    offs = sorted(e[3] for e in stores)
    bases = {base_text(e[2]) for e in stores}
    return "It writes %s fields, at offsets from 0x%X to 0x%X of %s." % (
        num(len(stores)), offs[0], offs[-1],
        bases.pop() if len(bases) == 1 else "%s objects" % num(len(bases)))


# a call through a pointer, as the lifter writes it: ((T (*)(types))f)(...)
POINTER_CALL = re.compile(r"\(\([^()]*\(\*\)\(([^()]*)\)\)")


def returned_structure(code: str, name: str) -> str | None:
    """The tag of the structure the function returns, whose address the
    caller hands over in `r3` before the arguments the source declares;
    None when the function returns none or takes the address itself."""
    m = re.search(r"^struct (\S+) %s\(([^{]*)\)\n\{" % re.escape(name), code, re.M)
    return m.group(1) if m and not re.search(r"\bp0\b", m.group(2)) else None


def past_the_structure(text: str) -> str:
    """The text of a function that returns a structure: the first argument
    the code reads is that structure's address, and the source's first is
    the second one the code reads."""
    def said(m):
        i = ORD.index(m.group(2))
        return "its %s argument" % ORD[i - 1] if i else "the structure it returns"
    text = re.sub(r"(the object )?its (%s) argument( points to)?" % "|".join(ORD),
                  lambda m: said(m) if m.group(2) == "first" and m.group(1) and m.group(3)
                  else (m.group(1) or "") + said(m) + (m.group(3) or ""), text)
    return re.sub(r" ?It returns the structure it returns\.", "", text)


def describe(name: str, m: dict, lifted: Lifted) -> tuple[str, str, dict]:
    """(title, what it does, facts) from the lifted structure."""
    events, regs, calls = lifted.events, lifted.regs, lifted.calls
    code = m["code"]
    sig = code[code.index(name + "("):] if name + "(" in code else ""
    rtype = code[:code.index(name + "(")].split("\n")[-1].strip() if sig else "void"
    stores = [e for e in events if e[0] == "store"]
    sentences = []
    names = {c[1]: c[0] for c in m["callees"]}
    # the segments: the stores before each call, then the call
    segs, cur = [], []
    for e in events:
        if e[0] == "store":
            cur.append(e)
        elif e[0] == "call":
            segs.append((cur, calls[e[1]]))
            cur = []
    segs.append((cur, None))
    if calls and not stores and all(
            c.get("fnptr") is None and
            re.search(r"^extern .*?\b%s\(void\);$" % re.escape(names[c["target"]]), code, re.M)
            for c in calls):
        called = ["`%s`" % names[c["target"]] for c in calls]
        if len(called) == 1:
            sentences.append("It calls %s, with no argument." % called[0])
        else:
            sentences.append("It calls %s and %s in turn, with no argument." % (
                ", ".join(called[:-1]), called[-1]))
        segs = []
    first_call = True
    for seg_stores, c in segs:
        if seg_stores:
            sentences.append(stores_text(seg_stores))
        if c is None:
            continue
        if c.get("fnptr") is not None:
            # the type the code casts the pointer to, the calls in their order
            types = POINTER_CALL.findall(code)[sum(x.get("fnptr") is not None
                                                   for x in calls[:calls.index(c)])]
            callee = None
        else:
            callee = names[c["target"]]
            types = re.search(r"^extern .*?\b%s\((.*)\);$" % re.escape(callee), code,
                              re.M).group(1)
        n = 0 if types == "void" else types.count(",") + 1
        if n == 0:
            args = "nothing"
        else:
            items = [node_text(x) for x in arg_nodes(c, types)]
            args = items[0] if n == 1 else "%s arguments: %s" % (
                num(n), " and ".join(items) if n == 2 else "; ".join(items[:-1]) + "; and " + items[-1])
        sentences.append("It%s calls %s and passes it %s." % (
            "" if first_call else " then", "`%s`" % callee if callee else
            "the function whose pointer is %s," % node_text(c["fnptr"]), args))
        first_call = False
    if rtype != "void":
        r = regs.get(("f", 1)) if rtype in ("float", "double") and "return" in code \
            else regs.get(("r", 3))
        if r is not None:
            sentences.append("It returns %s." % node_text(r))
    if not sentences:
        sentences.append("It returns at once.")
    does = " ".join(sentences)
    if returned_structure(code, name):
        does = past_the_structure(does) or "It returns a structure."
    # the title
    if calls:
        if len(calls) == 1 and calls[0].get("fnptr") is not None:
            title = "A wrapper: it calls a function through a pointer."
        elif len(calls) == 1:
            title = "A wrapper: it calls `%s`." % names[calls[0]["target"]]
        else:
            title = "A routine of %s calls." % num(len(calls))
    elif stores and rtype == "void":
        title = "A setter: it writes %s field%s." % (num(len(stores)), "" if len(stores) == 1 else "s") \
            if len(stores) <= 4 else "An initialiser: it writes %s fields." % num(len(stores))
    elif rtype != "void" and not stores:
        title = "An accessor: it returns a value it reads or computes."
    elif not stores:
        title = "An empty function: it returns at once."
    elif returned_structure(code, name):
        title = "A leaf: it writes %s field%s and returns a structure." % (
            num(len(stores)), "" if len(stores) == 1 else "s")
    else:
        title = "A leaf: it writes %s field%s and returns a value." % (
            num(len(stores)), "" if len(stores) == 1 else "s")
    return title, does, dict(
        stores=len(stores), calls=len(calls), rtype=rtype,
        pointer=sum(c.get("fnptr") is not None for c in calls))


# ---------------------------------------------------------------- with branches
def code_tree(code: str, name: str) -> list:
    """The body of a function the branch lifter wrote (ppu_branch.py), as
    [("stmt", text) | ("if", condition, then, else) | ("loop", "while" |
    "do" | "for" | "ever", condition or bound, body) | ("switch", value,
    [(labels, body)])]."""
    start = code.index(name + "(")
    lines = code[code.index("\n{\n", start) + 3:].rstrip().splitlines()[:-1]
    return parse_lines([line[4:] for line in unfailed(lines)])


def unfailed(lines: list[str]) -> list[str]:
    """The lines of a body that holds the failures of its tests in one
    value and jumps to the block they fail into, `_Bool c0 = a || b;
    if (c0) goto e0; { ... } e0: ...` (ppu_branch.failed), as the `if`
    they stand for: `if (a || b) { the block } else { ... }`.  Other
    bodies are returned as they are."""
    if "    if (c0)" not in lines or "e0:" not in lines:
        return lines
    i = lines.index("    if (c0)")
    held = lines[i - 1] if i else ""
    if not held.startswith("    _Bool c0 = ") or lines[i + 1:i + 3] != ["        goto e0;", "    {"]:
        return lines
    j = lines.index("    }", i + 3)
    k = lines.index("e0:", j)
    return lines[:i - 1] + ["    if (%s) {" % held[len("    _Bool c0 = "):-1]] + \
        ["    " + line if line else line for line in lines[k + 1:]] + ["    } else {"] + \
        lines[i + 3:j] + ["    " + line if line else line for line in lines[j + 1:k]] + ["    }"]


def parse_lines(lines: list[str]) -> list:
    out, i = [], 0
    while i < len(lines):
        loop = re.match(r"(while|for) \((.*)\) \{$|do \{$", lines[i])
        if loop:
            body, i = inner_lines(lines, i + 1)
            kind, test = loop.group(1) or "do", loop.group(2)
            if kind == "do":
                test = re.match(r"\} while \((.*)\);$", lines[i]).group(1)
            elif test == ";;":
                kind, test = "ever", ""
            elif kind == "for":
                test = re.match(r"(?:(?:unsigned )?int )?\w+ = 0; \w+ < (.*); \w+\+\+$", test).group(1)
            out.append(("loop", kind, test, parse_lines(body)))
            i += 1
            continue
        held = re.match(r"switch \((.*)\) \{$", lines[i])
        if held:
            ways, i = switch_lines(lines, i + 1)
            out.append(("switch", held.group(1), ways))
            continue
        m = re.match(r"if \((.*)\) \{$", lines[i])
        if not m:
            out.append(("stmt", lines[i]))
            i += 1
            continue
        then, i = inner_lines(lines, i + 1)
        other = []
        if lines[i] == "} else {":
            other, i = inner_lines(lines, i + 1)
        out.append(("if", m.group(1), parse_lines(then), parse_lines(other)))
        i += 1
    return out


def inner_lines(lines: list[str], i: int) -> tuple[list[str], int]:
    """The lines of a block, one level in, up to its closing brace."""
    out = []
    while not lines[i].startswith("}"):
        out.append(lines[i][4:])
        i += 1
    return out, i


LABEL = re.compile(r"(?:case (.*)|(default)):( \{)?$")


def switch_lines(lines: list[str], i: int) -> tuple[list, int]:
    """The ways of a `switch`, [(its labels, its code)], from the line after
    its brace, and the line after the brace that closes it."""
    ways, labels = [], []
    while lines[i] != "}":
        m = LABEL.match(lines[i])
        labels.append(m.group(1) or m.group(2))
        i += 1
        if not m.group(3) and LABEL.match(lines[i]):
            continue
        body = []
        while lines[i] != "}" and not LABEL.match(lines[i]):
            body.append(lines[i][4:])
            i += 1
        i += bool(m.group(3))       # the brace of the case
        ways.append((labels, unbroken(parse_lines(body))))
        labels = []
    return ways, i + 1


def unbroken(tree: list) -> list:
    """The code of a case without the `break` that ends it."""
    out = []
    for item in tree:
        if item[0] == "if":
            item = item[:2] + (unbroken(item[2]), unbroken(item[3]))
        if item != ("stmt", "break;"):
            out.append(item)
    return out


# a store to an element of an array member, as the lifter writes it
ELEMENT_STORE = re.compile(r"(\(\(struct \w+ \*\).*?\)->|g_[0-9A-F]{8}\.)(s\.)?a\[[^;]*\]"
                           r"(\.f_\w+)? = ")


def tree_counts(tree: list, callees: list[str]) -> tuple[int, list[str], int]:
    """(tests, the callees called in order, stores) of a code tree; the
    test of a loop and the value of a `switch` are not counted."""
    tests, called, stores = 0, [], 0

    def calls_in(line: str):
        for x in callees:
            if re.search(r"\b%s\(" % re.escape(x), line) and x not in called:
                called.append(x)
        if POINTER_CALL.search(line) and THROUGH not in called:
            called.append(THROUGH)
    for item in tree:
        if item[0] in ("if", "loop", "switch"):
            calls_in(item[2] if item[0] == "loop" else item[1])     # the calls of its test
            t, c, s = tree_counts(inside(item), callees)
            tests += t + (item[0] == "if")
            called += [x for x in c if x not in called]
            stores += s
            continue
        line = item[1]
        for x in callees:
            if re.search(r"\b%s\(" % re.escape(x), line) and x not in called:
                called.append(x)
        if POINTER_CALL.search(line) and THROUGH not in called:
            called.append(THROUGH)
        if re.match(r"(\*\(|[\w>()-]+->f_\w+ = )", line) and " = " in line:
            stores += 1
        elif ELEMENT_STORE.match(line):
            stores += 1     # an element of an array member: a field of what holds it
    return tests, called, stores


def inside(item: tuple) -> list:
    """The code an `if`, a loop or a `switch` holds."""
    if item[0] == "switch":
        return [x for _labels, body in item[2] for x in body]
    return item[2] + item[3] if item[0] == "if" else item[3] if item[0] == "loop" else []


# what a code tree calls through a pointer, among the callees it names
THROUGH = "a function through a pointer"


def callee_text(c: str) -> str:
    return c if c == THROUGH else "`%s`" % c


def side_text(tree: list, callees: list[str]) -> str:
    """What one side of a test does, in a few words."""
    parts = []
    _t, called, stores = tree_counts([i for i in tree if i[0] == "stmt"], callees)
    if called:
        parts.append("calls " + " and ".join(callee_text(c) for c in called))
    if stores:
        parts.append("writes %s field%s" % (num(stores), "" if stores == 1 else "s"))
    if any(i[0] == "if" for i in tree):
        parts.append("tests again")
    if any(i[0] == "switch" for i in tree):
        parts.append("switches on a value")
    if any(i[0] == "loop" for i in tree):
        parts.append("loops")
    steps = sum(1 for i in tree if i[0] == "stmt" and re.match(r"x\d+(\+\+| [-+]?= )", i[1]))
    if steps:
        parts.append("moves %s on" % ("its variable" if steps == 1 else "its variables"))
    for item in tree:
        if item == ("stmt", "break;"):
            parts.append("leaves the loop")
        if item[0] == "stmt" and item[1].startswith("rv") and " = " in item[1]:
            parts.append("sets the result" + value_text(item[1].split(" = ", 1)[1], " to "))
        elif item[0] == "stmt" and item[1].startswith("return"):
            parts.append("returns" + ("" if item[1] == "return;" else
                                      value_text(item[1][len("return "):], " ", " a value")))
    return ", ".join(parts[:-1]) + " and " + parts[-1] if len(parts) > 1 else \
        (parts[0] if parts else "does nothing more")


def value_text(expr: str, lead: str, otherwise: str = "") -> str:
    """A short value as code, after `lead`; `otherwise` for a long one."""
    expr = restyle(expr.rstrip(";"))
    return "%s`%s`" % (lead, expr) if len(expr) <= 24 else otherwise


def test_text(cond: str) -> str:
    cond = restyle(cond)
    return "`%s`" % cond if len(cond) <= 44 else "a condition"


def count_of(kind: str, tree: list) -> int:
    """How many loops, or `switch`es, a code tree holds."""
    return sum((item[0] == kind) + count_of(kind, inside(item)) for item in tree)


def switch_text(item: tuple, callees: list[str]) -> str:
    """What a `switch` does, as a sentence."""
    _, value, ways = item
    labels = [x for held, _body in ways for x in held]
    n, own = len(labels) - ("default" in labels), sum(x != ["default"] for x, _body in ways)
    text = "It switches on %s: %s value%s" % (
        "`%s`" % restyle(value) if len(restyle(value)) <= 44 else "a value it computes",
        num(n), " has a case" if n == 1 else "s have %s" % (
            "a case each" if own == n else "one case" if own == 1 else "%s cases" % num(own)))
    for held, body in ways:
        if held == ["default"]:
            text += "; for the others it " + side_text(body, callees)
    return text + "."


def loop_text(item: tuple, callees: list[str]) -> str:
    """What a loop does, as a sentence."""
    _, kind, test, body = item
    each = side_text(body, callees)
    if kind == "for":
        times = NUM[int(test)] if test.isdigit() and int(test) < len(NUM) else \
            value_text(test, "", "a number of")
        return "It runs a round %s times: each round, it %s." % (times, each)
    if kind == "ever":
        return "It runs rounds until one leaves the loop: each round, it %s." % each
    if kind == "while":
        return "It runs rounds while %s holds: each round, it %s." % (test_text(test), each)
    return "It runs rounds, the first one at once, while %s holds after the round: " \
        "each round, it %s." % (test_text(test), each)


def article(words: str) -> str:
    return "an" if words[:1] in "aeiou" else "a"


def describe_branches(name: str, m: dict) -> tuple[str, str, dict]:
    """(title, what it does, facts) of a function with branches, read
    from its code."""
    code = m["code"]
    callees = [c[0] for c in m["callees"]]
    tree = code_tree(code, name)
    rtype = code[:code.index(name + "(")].split("\n")[-1].strip()
    tests, called, stores = tree_counts(tree, callees)
    loops, switches = count_of("loop", tree), count_of("switch", tree)
    sentences, plain = [], []
    looks = len(re.findall(r"\b%s_find\(" % re.escape(name), code)) - 1
    if looks > 0:
        sentences.append("It looks %s up in a table by %s, with a routine the compiler put in "
                         "line." % (("an entry", "its handle") if looks == 1 else
                                    ("%s entries" % num(looks), "their handles")))

    def flush():
        if plain:
            text = side_text(plain, callees)
            if text != "does nothing more":     # what it reads, said with its use
                sentences.append("It " + text + ".")
            plain.clear()
    for item in tree:
        if item[0] == "stmt":
            if not item[1].startswith(("return", "rv")) or not sentences:
                plain.append(item)
            continue
        if item[0] == "loop":
            # the loop's own variables, and the values it starts from, are
            # said with the loop
            plain[:] = [p for p in plain if not re.match(r"[\w ]+?\*?[xiv]\d+( = .*)?;$", p[1])]
            flush()
            sentences.append(loop_text(item, callees))
            continue
        flush()
        if item[0] == "switch":
            sentences.append(switch_text(item, callees))
            continue
        then, other = side_text(item[2], callees), side_text(item[3], callees)
        text = "It tests %s: when it holds, it %s" % (test_text(item[1]), then)
        text += "; otherwise it %s." % other if item[3] else "."
        sentences.append(text)
    flush()
    if rtype != "void" and not any(s.startswith("It returns") for s in sentences):
        sentences.append("It returns %s `%s`." % (article(rtype), rtype))
    has = ["a loop" if loops == 1 else "%s loops" % num(loops)] * bool(loops) + \
        ["a switch" if switches == 1 else "%s switches" % num(switches)] * bool(switches)
    if tests or not has:
        has.append("%s test%s" % (num(tests), "" if tests == 1 else "s"))
    has = " and ".join([", ".join(has[:-1])] * (len(has) > 1) + has[-1:])
    if called:
        names = " and ".join(callee_text(c) for c in called) if len(called) <= 2 else \
            "%s functions" % num(len(called))
        title = "A routine with %s: it calls %s." % (has, names)
    elif stores:
        title = "A setter with %s: it writes %s field%s." % (
            has, num(stores), "" if stores == 1 else "s")
    elif rtype != "void":
        title = "An accessor with %s: it returns a value it reads or computes." % has
    else:
        title = "A leaf with %s." % has
    return title, " ".join(sentences), dict(stores=stores, calls=len(called), rtype=rtype,
                                             tests=tests, loops=loops, switches=switches,
                                             pointer=int(THROUGH in called))


def kind_of(title: str) -> str:
    """The title's kind, as the table of src/README.md writes it."""
    t = title.split(":")[0].rstrip(".")
    return t[0].lower() + t[1:]


# ---------------------------------------------------------------- the header
def apart(m: dict) -> bool:
    """Whether the TOC entries a function reads are placed each at its own
    slot: when they do not follow each other, when the code first reads
    them in another order than the disc lays them (`reordered`), or when
    its strings do not follow each other (`strings_gapped`)."""
    return gapped(m) or bool(m.get("reordered")) or (
        m.get("file_toc") is None and strings_gapped(m))


def gapped(m: dict) -> bool:
    """Whether the TOC entries a function reads do not follow each other."""
    slots = sorted(m["slots"])
    return any(b - a != 4 for a, b in zip(slots, slots[1:]))


def strings_gapped(m: dict) -> bool:
    """Whether the disc has something else between the string literals a
    function reads - strings other functions of the file read first -,
    which the compiler writes one after the other, each on eight bytes."""
    at = None
    for address, text in sorted((int(g, 16), t) for g, t in (m.get("literals") or {}).items()):
        if at is not None and address != at:
            return True
        at = address + (len(text) + 8) // 8 * 8
    return False


def laid(m: dict) -> bool:
    """Whether the entries a function reads of its file's own TOC are laid
    each at its slot: when they are not the first of it, or when its
    strings do not follow each other."""
    return m.get("file_toc") is not None and (not first_entries(m) or strings_gapped(m))


def first_entries(m: dict) -> bool:
    """Whether the entries a match reads of its file's own TOC are the first
    of it, one after the other - a global's address on four bytes, a float
    on eight -; true when it reads none.  Alone in a file, a function's
    displacements count from the first."""
    if m.get("file_toc") is None:
        return True
    at = m["file_toc"]
    for e, kind in sorted(m["file_slots"]):
        if e != at:
            return False
        at += 8 if kind in ("KF", "KD") else 4
    return True


def string_text(text: str) -> str:
    """A string literal in a sentence; a file's path too long for a line
    of the comment, which has no space to break it at, by its length."""
    quoted = c_text(text)
    if " " not in quoted and len(quoted) > 70:
        return "a string of %d characters" % len(text)
    return "the string `%s`" % quoted


def slot_list(slots: list[int], first: int, rest: str = " *            ") -> list[str]:
    """The addresses of `slots`, separated by commas, filled on lines of at
    most 79 columns after `first` characters of the first line."""
    out, line = [], ""
    for k, x in enumerate(slots):
        word = "0x%08X%s" % (x, "," if k < len(slots) - 1 else "")
        lead = first if not out else len(rest)
        if line and lead + len(line) + 1 + len(word) > 70:
            out.append(line)
            line = word
        else:
            line = (line + " " + word) if line else word
    out.append(line)
    return [out[0]] + [rest + x for x in out[1:]]


def toc_text(m: dict, first_toc: str, ctx: Context) -> str:
    """The section on the TOC; `first_toc` is the text of the first
    instruction that reads it."""
    insn = re.sub(r"\s*#.*$", "", first_toc)
    disp = int(re.search(r"(-?\d+)\(r2\)", insn).group(1))
    insn = re.sub(r"(-?\d+)\(r2\)", lambda x: ("-0x%X" % -disp if disp < 0 else "0x%X" % disp)
                  + "(r2)", insn)
    n = len(m["slots"])
    if m.get("file_toc") is not None:
        return file_toc_text(m, insn, ctx)
    kinds = []
    if m.get("tables"):
        kinds.append("an entry that holds the address of a jump table is relocated to the table, "
                     "which the compiler writes in the code after the jump that reads it, so its "
                     "words are among the bytes compared")
    if m["globals"]:
        kinds.append("an entry that holds the address of a global is relocated to the global, "
                     "which the link places at its disc address")
    if "KF" in m.get("kinds", []):
        kinds.append("an entry that holds a constant is the constant itself, so the literal of "
                     "the source is checked bit for bit")
    if m.get("functions"):
        kinds.append("an entry that holds the address of a function holds its descriptor's - "
                     "in C, the function's name - and the link places the name at the "
                     "descriptor the disc has for it, the `Function` line; the gate checks that "
                     "this descriptor's first word is the function's code and its second a TOC "
                     "base")
    if m.get("literals") and apart(m):
        kinds.append("an entry that holds the address of a string is relocated to the literal "
                     "of the source; the gate gives each literal (what a label of `.rodata` "
                     "opens) a section of its own too, the link places it at the address the "
                     "disc's entry at the slot holds, and the gate compares its bytes with the "
                     "disc's there")
    elif m.get("literals"):
        kinds.append("an entry that holds the address of a string is relocated to the literal "
                     "of the source, which the compiler writes with the file's other strings, "
                     "each on eight bytes, in the order of their first use; the link places "
                     "them at 0x%X, the `Strings` line, and the gate compares their bytes with "
                     "the disc's" % m["strings"])
    held = ": " + "; ".join(kinds) if kinds else ""
    if apart(m):
        return ("The function reads %s entries of the TOC, the first time with `%s`; %s.  "
                "The compiler writes a file's entries in the order of their first use, so "
                "%s.  The base is the module descriptor's for this "
                "function - %s - and the gate checks it; each slot is the base plus a "
                "displacement of the code, the `Slots` line.  The gate compiles the file to "
                "the compiler's assembly, gives each entry (`.tc32`) a section of its own, "
                "and links each at the slot of the `Slots` line that holds its value on the "
                "disc, one slot each; the SDK's linker computes the displacements from the "
                "base, which it takes 0x8000 past the start of the output's `.got`.  The "
                "bytes of the entries are compared too%s."
                % (num(n), insn,
                   "they do not follow each other" if gapped(m) else
                   "they follow each other, but the code first reads them in another order "
                   "than the disc lays them" if m.get("reordered") else
                   "they follow each other, but the strings they hold the addresses of do not",
                   "other functions of the game's file read the entries between them first"
                   if gapped(m) else "another function of the game's file reads one of them "
                   "first, or the compiler's order of their first use is not the code's"
                   if m.get("reordered") else "it writes the strings so too, and other "
                   "functions of the game's file read the ones between them first",
                   "the disc's only one" if ctx.bases == 1 else
                   "one of the disc's %s" % num(ctx.bases), held))
    return ("The function reads %s, the first time with `%s`.  The base is the module "
            "descriptor's for this function - %s - and the gate checks "
            "it; the slot is the base plus the displacement.  The compiler writes %s four-byte "
            "%s (`.tc32`) for the file, the link lays %s from the slot, and the SDK's linker "
            "computes the displacements from the base, which it takes 0x8000 past the start "
            "of the output's `.got`.  The bytes of the %s are compared too%s."
            % ("one entry of the TOC" if n == 1 else "%s entries of the TOC, which follow each "
               "other in the order the code first reads them" % num(n), insn,
               "the disc's only one" if ctx.bases == 1 else "one of the disc's %s" % num(ctx.bases),
               "one" if n == 1 else num(n), "entry" if n == 1 else "entries",
               "it" if n == 1 else "them", "entry" if n == 1 else "entries",
               held))


# the second compiler of the retail build (docs/COMPILER.md)
SECOND = "4.0.2"


def compiler_lines(version: str | None = None) -> list[str]:
    """The header's `Compiler` line, for one of the two compilers of the
    retail build; the main one by default."""
    if version == SECOND:
        return [" * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),",
                " *            target ppu-lv2 - the published sources of the SDK 1.8.0",
                " *            generation"]
    return [" * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),",
            " *            target ppu-lv2 - the published sources of the SDK 1.9.0",
            " *            generation"]


def file_name(name: str, m: dict) -> str:
    """The body's file: C++ when its draft is."""
    return name + (".cpp" if m.get("cplusplus") else ".c")


def flag_lines(m: dict) -> list[str]:
    """The header's `Flags` line, with what a file in C++ adds: no name of
    the exception runtime, and a section for the function it claims by
    symbol."""
    if not m.get("cplusplus"):
        return [" * Flags    : " + m["flags"]]
    out = [" * Flags    :"]
    for flag in m["flags"].split() + ["-fno-exceptions", "-ffunction-sections"]:
        if len(out[-1]) + 1 + len(flag) > 75:
            out.append(" *           ")
        out[-1] += " " + flag
    return out


def file_toc_text(m: dict, insn: str, ctx: Context) -> str:
    """The section on the TOC of a function that reads its file's own TOC
    (-mminimal-toc); `insn` is the instruction that reads the pointer."""
    entries = m["file_slots"]
    n = len(entries)
    kinds = []
    if m["globals"]:
        kinds.append("an entry that holds the address of a global is relocated to the global, "
                     "which the link places at its disc address")
    if any(k == "KF" for _e, k in entries):
        kinds.append("an entry that holds a float constant is the constant itself, its bits "
                     "and four bytes of zeros, so the literal of the source is checked bit "
                     "for bit")
    at_slots = laid(m)
    if m.get("literals"):
        kinds.append("an entry that holds the address of a string is relocated to the literal "
                     "of the source, which the link places at %s, and the gate compares its "
                     "bytes with the disc's there"
                     % ("the address the disc's entry holds" if at_slots else
                        "the `Strings` line's address"))
    if at_slots:
        return ("The function reads one entry of the TOC, with `%s`: the pointer to its file's "
                "own TOC.  The base is the module descriptor's for this function - %s - and the "
                "gate checks it; the slot is the base plus the displacement.  With "
                "-mminimal-toc the compiler writes the file's entries in a section of the "
                "file's own (`.toc1`), in the order of their first use, and in the TOC one "
                "entry for the file, the address 0x8000 past their start (`.tc32`).  The code "
                "reads %s there, through the pointer, from -0x8000 on; %s.  The gate lays each entry the compiler "
                "writes, in the compiler's assembly, at the slot of the `File slots` line that "
                "holds its value on the disc, one slot each, and the assembler computes the "
                "displacements.  The bytes of the entries are compared too: the pointer is the "
                "disc's, and %s."
                % (insn, "the disc's only one" if ctx.bases == 1 else
                   "one of the disc's %s" % num(ctx.bases),
                   "one entry" if n == 1 else "%s entries" % num(n),
                   "the strings other functions of the game's file read lie between its own"
                   if first_entries(m) else
                   "the other functions of the game's file read the ones before",
                   "; ".join(kinds) if kinds else "the entries hold what the disc's hold"))
    return ("The function reads one entry of the TOC, with `%s`: the pointer to its file's "
            "own TOC.  The base is the module descriptor's for this function - %s - and the "
            "gate checks it; the slot is the base plus the displacement.  With "
            "-mminimal-toc the compiler writes the file's entries in a section of the "
            "file's own (`.toc1`), in the order of their first use, a global's address on "
            "four bytes and a float on eight, and in the TOC one entry for the file, the "
            "address 0x8000 past their start (`.tc32`).  The code reads %s there, through "
            "the pointer, from -0x8000 on: they are the first of the file's.  The link "
            "places the TOC entry at the slot and the file's TOC at 0x%X, the `File TOC` "
            "line, and the gate compares the bytes of both with the disc's: the pointer "
            "is the disc's, and %s."
            % (insn, "the disc's only one" if ctx.bases == 1 else
               "one of the disc's %s" % num(ctx.bases),
               "one entry" if n == 1 else "%s entries" % num(n), m["file_toc"],
               "; ".join(kinds) if kinds else "the entries hold what the disc's hold"))


def package_reason(m: dict, ctx: Context) -> str:
    if m.get("paired") is None:
        return ("The pairing of the two builds (docs/TARGET.md) does not place it, and a "
                "match in the package is not claimed")
    how = PASSES.get(m["pair"].split(":")[-1], m["pair"])
    if m["slots"]:
        return ("The pairing of the two builds (docs/TARGET.md) places it at 0x%X by %s, "
                "and the package's TOC base and slot are not measured: a match in the "
                "package is not claimed" % (m["paired"], how))
    return ("The pairing of the two builds (docs/TARGET.md) places it at 0x%X by %s; "
            "the package is not run for this source, and a match there is not "
            "claimed" % (m["paired"], how))


# a local of the frame, as the lifter declares it (ppu_lift.stack_layout)
LOCAL = re.compile(r"^    (?:struct \w+ |[\w ]+?\*?\s?)(l\d+)(?:\[\d+\])?;$", re.M)


def frame_text(code: str, lifted) -> str:
    """What the code keeps in its frame - an argument whose address it
    takes, its locals -, or "" when nothing."""
    args = sorted({int(x) for x in re.findall(r"&p(\d+)\b", code)})
    names = LOCAL.findall(code)
    if not args and not names:
        return ""
    size = getattr(lifted, "frame", None)
    parts = []
    if args:
        parts.append("The code takes the address of its %s argument%s: the compiler stores %s "
                     "in %s home, the doubleword of the caller's parameter area at 48 bytes "
                     "plus eight for each argument before it, above the stack pointer the "
                     "function finds, and hands over that address."
                     % (listed([ORD[i] for i in args]), "s" if len(args) > 1 else "",
                        "each" if len(args) > 1 else "it", "its"))
    if names:
        many = len(names) > 1
        parts.append("%s %s in the frame%s, above the 112 bytes it starts with - the link "
                     "area and the parameter area of the calls it makes - and below the "
                     "registers it saves; the size of the frame is the compiler's, from "
                     "the locals' sizes." % (
                         "The locals" if many else "The local",
                         listed(["`%s`" % n for n in names]) + (" are" if many else " is"),
                         " of %d bytes" % size if size else ""))
    return "  ".join(parts)


def header(name: str, m: dict, lifted: Lifted, first_toc: str | None,
           ctx: Context) -> tuple[str, str]:
    """(the header comment, the title) of a body claimed on the disc."""
    a, size = m["disc"], m["size"]
    title, does, info = describe_branches(name, m) if m.get("branches") else \
        describe(name, m, lifted)
    lines = ["/*", " * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)", " *",
             " * " + wrap(title, 3), " *",
             " * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,",
             " *            rebuilt PPU ELF"]
    if m.get("cplusplus"):
        lines.append(" * Symbol   : `%s`" % name)
    lines += [" * Address  : 0x%08X" % a,
              " * Extent   : 0x%08X .. 0x%08X (%d bytes, %d instruction%s)"
              % (a, a + size, size, size // 4, "" if size == 4 else "s")]
    lines.append(" * Package  : not claimed.  " + wrap(package_reason(m, ctx),
                                                     len(" * Package  : not claimed.  "),
                                                     rest=" *            "))
    for alias, disc in m["callees"]:
        lines.append(" * Callee   : `%s`, at 0x%08X (disc)" % (alias, disc))
    n_slots = len(m["slots"])
    if n_slots and apart(m):
        slot_lines = slot_list(sorted(m["slots"]), len(" * Slots    : "))
        slot_lines[0] = " * Slots    : " + slot_lines[0]
        slot_lines[-1] += " (disc),"
        lines += [" * TOC      : 0x%08X (disc), the base the module descriptor" % m["toc"],
                  " *            gives the function"] + slot_lines + [
                  " *            the slots of the %s TOC entries it reads" % num(n_slots)]
    elif n_slots:
        lines += [" * TOC      : 0x%08X (disc), the base the module descriptor" % m["toc"],
                  " *            gives the function",
                  " * Slot     : 0x%08X (disc), %s" % (
                      m["slots"][0], "the TOC entry it reads" if n_slots == 1 else
                      "the first of the %s TOC entries it reads" % num(n_slots))]
    for gaddr in m["globals"]:
        lines.append(" * Global   : `g_%08X`, at 0x%08X (disc)" % (gaddr, gaddr))
    for fname, fn, desc in m.get("functions", []):
        lines.append(" * Function : `%s`, at 0x%08X (disc), its descriptor at 0x%08X"
                     % (fname, fn, desc))
    if m.get("literals") and not apart(m) and not laid(m):
        lines.append(" * Strings  : 0x%08X (disc), the file's string literals" % m["strings"])
    if m.get("file_toc") is not None:
        lines.append(" * File TOC : 0x%08X (disc), the file's own TOC (-mminimal-toc)"
                     % m["file_toc"])
        if laid(m):
            slot_lines = slot_list(sorted(e for e, _k in m["file_slots"]), len(" * File slots : "))
            slot_lines[0] = " * File slots : " + slot_lines[0]
            slot_lines[-1] += " (disc),"
            lines += slot_lines + [" *            the %s of that TOC the code reads"
                               % ("entry" if len(m["file_slots"]) == 1 else "%s entries"
                                  % num(len(m["file_slots"])))]
    lines += compiler_lines(m.get("compiler")) + flag_lines(m)
    res = "**byte-exact on the disc**, the target.  The %d bytes at 0x%08X are reproduced" % (
        size, a)
    if n_slots and apart(m):
        res += (", %sthe linked TOC entries hold what the disc's hold at their slots"
                % ("" if m.get("literals") or m.get("file_toc") is not None else "and "))
    elif n_slots:
        res += (", %sthe linked TOC %s what the disc's %s at 0x%08X"
                % ("" if m.get("literals") or m.get("file_toc") is not None else "and ",
                   "entry holds" if n_slots == 1 else "entries hold",
                   "holds" if n_slots == 1 else "hold", m["slots"][0]))
    at_slots = laid(m)
    if m.get("literals") and apart(m):
        res += " and the linked strings are the disc's bytes at the addresses the entries hold"
    elif m.get("literals") and at_slots:
        res += ", the linked strings are the disc's bytes at the addresses the entries hold"
    elif m.get("literals"):
        res += ("%s the linked strings are the disc's bytes at 0x%08X"
                % ("," if m.get("file_toc") is not None else " and", m["strings"]))
    res += (" and the linked entries of the file's TOC hold what the disc's hold at their "
            "slots." if at_slots else
            " and the linked file's TOC is the disc's bytes at 0x%08X." % m["file_toc"]
            if m.get("file_toc") is not None else ".")
    lines.append(" * Result   : " + wrap(res, len(" * Result   : "), rest=" *            "))
    lines += [" *", " * The proof", " * ---------"]
    entries = "entry" if n_slots == 1 else "entries"
    one = len(m["callees"]) == 1
    if not n_slots and m["callees"]:
        intro = ("The candidate is compiled with the compiler that produced the retail build's "
                 "family, linked at the measured address with %s at %s retail address%s, and "
                 "compared with the retail bytes of the disc:" % (
                     "the callee" if one else "the callees", "its" if one else "their",
                     "" if one else "es"))
    elif not n_slots:
        intro = ("The candidate is compiled with the compiler that produced the retail build's "
                 "family, linked at the measured address, and compared with the retail bytes "
                 "of the disc:")
    elif m["callees"]:
        intro = ("The candidate is compiled with the compiler that produced the retail build's "
                 "family and linked at the measured address, with %s at %s retail address%s, "
                 "its TOC %s at the slot and the TOC base at the disc's; the code is compared "
                 "with the disc's bytes, and so %s:" % (
                     "the callee" if one else "the callees", "its" if one else "their",
                     "" if one else "es", entries,
                     "is the entry" if n_slots == 1 else "are the entries"))
    else:
        intro = ("The candidate is compiled with the compiler that produced the retail build's "
                 "family and linked at the measured address, with its TOC %s at the slot and "
                 "the TOC base at the disc's; the code is compared with the disc's bytes, and "
                 "so %s:" % (entries, "is the entry" if n_slots == 1 else "are the entries"))
    if m.get("compiler") == SECOND:
        second = "GCC %s, the second compiler of the retail build," % SECOND
        intro = intro.replace("the compiler that produced the retail build's family,", second)
        intro = intro.replace("the compiler that produced the retail build's family", second)
    if n_slots and apart(m):
        intro = intro.replace("its TOC entries at the slot", "its TOC entries at their slots")
    lines.append(" * " + para(intro))
    lines.append(" *")
    lines += [" *     python tools/verify_bodies.py --disc-only --tsv gate.tsv %s" % file_name(name, m)]
    if n_slots and apart(m):
        said = " *     disc: match: %d bytes at 0x%X, and its TOC entries at " % (size, a)
        said += ", ".join("0x%X" % x for x in sorted(m["slots"]))
        if m.get("literals"):
            said += ", and its strings at " + ", ".join(
                "0x%X" % int(x, 16) for x in sorted(m["literals"], key=lambda x: int(x, 16)))
        out, line = [], ""
        for word in said[len(" *     "):].split(" "):
            if line and len(line) + 1 + len(word) > 79:
                out.append(line)
                line = " *       " + word
            else:
                line = (line + " " + word) if line else " *     " + word
        lines += out + [line]
    else:
        lines.append(" *     disc: match: %d bytes at 0x%X" % (size, a)
                     + (", and its TOC entries at 0x%X" % m["slots"][0] if n_slots else ""))
    if m.get("literals") and not apart(m) and not at_slots:
        lines[-1] += ","
        lines.append(" *       and its strings at 0x%X" % m["strings"])
    if at_slots:
        parts = ["and its file's TOC entries at " + ", ".join(
            "0x%X" % e for e in sorted(e for e, _k in m["file_slots"]))]
        if m.get("literals"):
            parts.append("and its strings at " + ", ".join(
                "0x%X" % x for x in sorted(int(x, 16) for x in m["literals"])))
        for part in parts:
            lines[-1] += ","
            line = " *      "
            for word in part.split(" "):
                if len(line) + 1 + len(word) > 79:
                    lines.append(line)
                    line = " *      "
                line += " " + word
            lines.append(line)
    elif m.get("file_toc") is not None:
        lines[-1] += ","
        lines.append(" *       and its file's TOC at 0x%X" % m["file_toc"])
    lines += [" *", " * What the code does", " * ------------------", " * " + para(does)]
    # the extent
    if m.get("branches"):
        ends = "the extent ends with the last of its blocks, after the code of every test"
    else:
        ends = "the extent ends at the return"
    if info["calls"]:
        ext = ("A frame and %s call%s.  The start is in the module descriptor; %s, and every "
               "byte of it is compared." % (num(info["calls"]), "" if info["calls"] == 1
                                           else "s", ends))
        if m["callees"]:
            ext += ("  %s placed at the address%s the disc's own `bl` name%s, and the link "
                    "step applies the SDK's call rule."
                    % ("The callee is" if one else "The callees are",
                       "" if one else "es", "s" if one else ""))
        if info.get("pointer"):
            ext += ("  A call through a pointer owes nothing to the link step: the pointer is "
                    "the address of the function's descriptor, `bctrl` jumps to the address "
                    "in its first word with its second in `r2`, the callee's TOC, and the "
                    "caller's TOC waits in its save slot at `0x28(r1)`, where the compiler "
                    "stores it before the call and loads it back after (docs/ABI.md).")
        for alias, addr in m["callees"]:
            if addr in ctx.stubs:
                ext += ("  `%s` is not a function of the game but %s: the call goes through it, "
                        "and the link step writes the TOC restore after the call, as the disc has "
                        "it (docs/ABI.md, the stub groups and the import stubs)."
                        % (alias, "the import stub of a system library's function"
                           if addr in ctx.imports else "a TOC-adjusting stub the linker put "
                           "between the functions"))
    else:
        ext = ("A leaf: no frame and no call, so no call for the link step to rewrite.  The "
               "start is in the module descriptor; %s, and every byte of it is compared."
               % ends)
    if m.get("padding"):
        ext += ("  Its last %d bytes are a `nop` the assembler writes, and the disc has it "
                "before the next function: the compiler aligns on eight bytes %s "
                "(`.p2align 3`), the function's section takes that alignment, and its size "
                "is rounded to it." % (m["padding"], "the head of a loop and a label only a "
                                       "branch reaches" if info.get("loops") else
                                       "a label only a branch reaches"))
    lines += [" *", " * The extent", " * ----------", " * " + para(ext)]
    if n_slots:
        lines += [" *", " * The TOC", " * -------", " * " + para(toc_text(m, first_toc, ctx))]
    frame = frame_text(m["code"], lifted)
    if returned_structure(m["code"], name):
        frame = past_the_structure(frame)
    if frame:
        lines += [" *", " * The frame", " * ---------", " * " + para(frame)]
    # the hypotheses
    hyp = []
    if ALIASING in m["flags"]:
        hyp.append("The %s.  `%s` is the file's: the compiler keeps the loads and stores in "
                   "the order the source gives them, as the disc has them, and the same source "
                   "fails with every set of flags without it (docs/COMPILER.md, aliasing).%s"
                   % ("flags" if "-frename-registers" in m["flags"] else "flag", ALIASING,
                      "  `-frename-registers` is the file's too: the same source without it "
                      "fails." if "-frename-registers" in m["flags"] else ""))
    elif "-frename-registers" in m["flags"]:
        if info["calls"]:
            hyp.append("The flag.  `-frename-registers` is the file's: the prologue keeps the "
                       "link register out of `r0`, as the renaming pass does, and the same "
                       "source without the flag fails (docs/COMPILER.md, the link register).")
        else:
            hyp.append("The flag.  `-frename-registers` is the file's: the leaf's values sit in "
                       "the registers the renaming pass gives them, and the same source without "
                       "the flag fails (docs/COMPILER.md, the link register).")
    if m.get("readonly") is not None:
        hyp.append("The table. The indexed load gives its element width and the TOC gives "
                   "its address in read-only data. The array length and the meanings of "
                   "its elements remain unknown.")
    shared = {int(g, 16): n for g, n in (m.get("constants") or {}).items()}
    for g, entries in sorted(shared.items()):
        if entries:
            hyp.append("The constant.  `g_%08X` is in the read-only data, and %d entries of the "
                       "TOC hold its address: several files name it, so it is declared "
                       "`extern`, and the code reads it at run time.  Its extent and its "
                       "meaning remain unknown (docs/ABI.md, what a TOC entry holds)."
                       % (g, entries))
        else:
            hyp.append("The table.  `g_%08X` is in the read-only data, and the code adds a "
                       "variable to its address.  Its length and the meanings of its elements "
                       "remain unknown (docs/ABI.md, what a TOC entry holds)." % g)
    if NO_SUM in m["flags"]:
        hyp.append("The TOC. With `-mno-sum-in-toc`, the entry contains the global's base "
                   "and the code adds its offset. The source fails the gate without this option.")
    if COMPARE_TUNE in m["flags"]:
        hyp.append("The tuning. The compiler reproduces the comparison with POWER4 "
                   "tuning. The original build options are unknown (docs/COMPILER.md).")
    if FAST in m["flags"]:
        hyp.append("The math.  `%s` is the file's: only that option makes the compiler "
                   "write %s, and the same source without it fails (docs/COMPILER.md, "
                   "fast math)." % (FAST, "a `fsel` for a conditional expression"
                                    if "?" in m["code"] else "a square root in line, "
                                    "with no call for the cases it cannot compute"))
    hyp += arity_text(m, lifted, ctx)
    hyp += returns_text(m, ctx)
    if m.get("compiler") == SECOND:
        hyp.append("The compiler.  Only GCC %s, the compiler of the SDK's previous generation, "
                   "gives these bytes: the same source compiled with GCC 4.1.1, the one of the "
                   "game's own files, fails (docs/COMPILER.md, the second compiler)." % SECOND)
    if m["flags"].startswith("-O1"):
        hyp.append("The level.  Only `-O1` gives these bytes: the same source at `-O2` "
                   "fails (docs/COMPILER.md, the optimisation level is a property of the "
                   "file).")
    if m["slots"] and gapped(m):
        hyp.append("The file.  Other functions of the game's file read first the TOC "
                   "entries that lie between this function's; they are not written here, and "
                   "the gate places the function's own entries at their slots.")
    elif m["slots"] and m.get("reordered"):
        hyp.append("The order of the entries.  The disc lays the function's TOC entries in "
                   "another order than the one in which its code first reads them; what put "
                   "them in that order - another function of the game's file, or the "
                   "compiler's order of their first use - is not known, and the gate places "
                   "each at its slot.")
    elif m["slots"] and apart(m):
        hyp.append("The file.  Other functions of the game's file read first the strings "
                   "that lie between this function's; they are not written here, and the "
                   "gate places each of the function's own strings where the disc has it.")
    if MINIMAL_TOC in m["flags"] and m.get("file_toc") is None:
        hyp.append("The frame.  `%s` is the file's: the compiler keeps room in every frame "
                   "for r30, the pointer to the file's own TOC, and r31, whether the "
                   "function saves them or not, and this function's frame is 16 bytes "
                   "bigger than its saves need; the same source without it fails "
                   "(docs/COMPILER.md, the minimal TOC)." % MINIMAL_TOC)
    elif MINIMAL_TOC in m["flags"]:
        hyp.append("The TOC.  `%s` is the file's: the code reads its entries through a "
                   "pointer to the file's own TOC, which only that option writes, and the "
                   "same source without it fails (docs/COMPILER.md, the minimal TOC).  %s; "
                   "what the other functions of the game's file read is not reproduced here."
                   % (MINIMAL_TOC, "The entries it reads are the first of the file's TOC, where "
                      "a file that holds this function alone lays them" if not laid(m) else
                      "The gate lays the entries it reads at their slots"))
    structs = sorted(set(re.findall(r"^struct (\w+) \{$", m["code"], re.M)))
    word = next((s for s in structs if s.endswith("_word")), None)
    if word is not None:
        # passed by value: a word handed on whole, not what a pointer points to
        structs.remove(word)
        hyp.append("The word handed on whole.  The code loads a word, keeps it past a call "
                   "and hands it to a callee as it is: the compiler does so for a structure "
                   "of one word passed by value, and extends an `unsigned int`, or a 64-bit "
                   "integer, again.  `struct %s` stands for that structure, whose name and "
                   "fields are not known (docs/COMPILER.md, a word handed on whole)." % word)
    pair = next((s for s in structs if s.endswith("_pair")), None)
    if pair is not None:
        # passed by value too: two words in one register
        structs.remove(pair)
        said = ("The two words handed on in one register.  The code loads two words that "
                "lie next to each other and hands them to a callee in one register: the "
                "compiler does so for a structure of the two passed by value.  `struct %s` "
                "stands for that structure, whose name and fields are not known" % pair)
        if re.search(r"struct %s w\d+ = w\d+;" % pair, m["code"]):
            said += (".  The code also writes the two words to its frame, the last one "
                     "first, and loads the register from there.  The source copies the "
                     "structure it read, `w1` of `w0`: some functions of this form need "
                     "the copy, and others give the same bytes with one variable, so the "
                     "copy is not shown to be the authors'")
        hyp.append(said + " (docs/COMPILER.md, two words handed on in one register).")
    halves = next((s for s in structs if s.endswith("_halves")), None)
    if halves is not None:
        # passed by value too: two halfwords, kept in memory
        structs = [s for s in structs if s != halves and not s.endswith("_aligned")]
        hyp.append("The two halfwords.  The code hands a callee a word it keeps in its frame "
                   "first, or puts together there from two halfwords: the compiler does so "
                   "for a structure of two halfwords passed by value.  `struct %s` stands "
                   "for that structure, whose name and fields are not known "
                   "(docs/COMPILER.md, a structure of two halfwords)." % halves)
    item = next((s for s in structs if s.endswith("_item")), None)
    if item is not None and "%s_find(" % name in m["code"]:
        structs = [s for s in structs if s not in (item, "%s_table" % name)]
        hyp.append("The routine in line.  `%s_find` stands for a routine whose body the "
                   "compiler copied into its callers, this one among them: the low half of "
                   "a handle is an index in a table, and a mask made of the two "
                   "differences, not a test, gives 0 when the entry holds another handle.  "
                   "Written with a test, or without a routine, the same work gives other "
                   "bytes (docs/COMPILER.md, an entry looked up by its handle).  The disc "
                   "has no copy of the routine on its own, so its name, the types of the "
                   "table and of its entries, `struct %s_table` and `struct %s`, and the "
                   "fields the code does not reach are not known." % (name, name, item))
    returned = sorted(set(re.findall(r"^extern struct (\w+_l\d+) (\w+)\(", m["code"], re.M)))
    for tag, callee in returned:
        if tag in structs:
            structs.remove(tag)
        hyp.append("The returned structure.  `%s` returns `struct %s`: a structure comes "
                   "back in memory, at an address the caller hands over as a hidden first "
                   "argument, and the compiler gives it a slot after the locals, which the "
                   "size of the disc's frame shows.  Only the fields the code reads are "
                   "written; the structure's name and what else it holds are not known "
                   "(docs/COMPILER.md, a structure returned in memory)." % (callee, tag))
    made = next((s for s in structs if s.endswith("_handle")), None)
    if made is not None:
        structs.remove(made)
        makers = re.findall(r"^extern struct %s (\w+)\(" % made, m["code"], re.M)
        hyp.append("The object returned.  %s return%s `struct %s`, a class of one word with a "
                   "destructor of its own.  The caller hands over the address of a slot of "
                   "its frame as a hidden first argument, and the compiler gives the slot of "
                   "such a class the first place of the frame, as the disc has it; a plain "
                   "structure's comes after the locals, in C and in C++.  The destructor is "
                   "written empty, for the callers show nothing it does.  A copy constructor "
                   "instead gives the same bytes; which the class has, and its name, are not "
                   "known (docs/COMPILER.md, a small object returned in memory)."
                   % (listed(["`%s`" % x for x in makers]), "s" if len(makers) == 1 else "", made))
    elif m.get("language") in ("file", "other", "c"):
        hyp.append(language_said(m["language"]))
    elif m.get("cplusplus"):
        hyp.append("The language.  The file is C++, where a comparison is a `bool`: the "
                   "compiler computes it in a register, without a branch, then converts it.  "
                   "The same statements in C fail, for a comparison is an `int` there; a "
                   "conversion to `_Bool` written in C may give the same bytes "
                   "(docs/COMPILER.md, a comparison used as a value).")
    if m.get("cplusplus"):
        hyp.append(linkage_said())
    record = next((s for s in structs if s.endswith("_ivec4")), None)
    if record is not None and not re.search(r"\b%s\(" % record, m["code"]):
        # copied whole, never built: a record, not what a pointer points to
        structs.remove(record)
        hyp.append("The record.  `struct %s` is 16 bytes aligned on 16 that the code "
                   "copies whole: the compiler moves such a record in two registers that "
                   "follow each other, two `ld` and then two `std`, as the disc does, where "
                   "two doublewords copied apart take any two registers "
                   "(docs/COMPILER.md, a record copied whole).  Its fields are not known: "
                   "four `unsigned int` are written, and fields of four bytes or fewer give "
                   "the same bytes." % record)
        if re.search(r"^struct %s \{fn\}\(|^struct %s \w+\(" % (record, record), m["code"], re.M):
            hyp.append("The returned record.  The function returns `struct %s`: GCC passes "
                       "the address the caller receives it at as a hidden first argument, in "
                       "`r3`, and the function fills it and returns that address, as the disc "
                       "does; a function that takes the address as an argument of its own "
                       "and returns it gives other bytes (docs/COMPILER.md, a record copied "
                       "whole)." % record)
    given = returned_structure(m["code"], name)
    if given is not None and given in structs:
        structs.remove(given)
        hyp.append("The returned structure.  The function returns `struct %s`: GCC passes the "
                   "address the caller receives it at as a hidden first argument, in `r3`, and "
                   "%s.  It extends the address "
                   "first and copies it back last, as the disc does; it extends one the "
                   "function takes and returns last (docs/COMPILER.md, a structure returned in "
                   "memory).  Its fields' types are those the code writes; its name is not "
                   "known." % (given, "gives that place to the local every `return` names"
                               if "return out;" in m["code"] else
                               "each `return` writes its value there"))
    arrays = [s for s in structs if re.fullmatch(r"\w+_a\d+", s)]
    if arrays:
        structs = [s for s in structs if s not in arrays]
        hyp.append("The arrays.  The code adds a sign-extended index to a base and keeps a "
                   "displacement in the access: the element of an array member, which GCC "
                   "adds to its base in 64 bits, where a pointer plus an integer is summed on "
                   "32 bits and extended again (`clrldi`).  `struct %s` stand%s for what "
                   "holds the array: GCC keeps the part of a member's offset that is a "
                   "multiple of 16 with the index and the rest in the displacement, so the "
                   "offsets are chosen to give the disc's split (docs/COMPILER.md, an element "
                   "of an array member); the array's length, and the layout around it, are "
                   "not known, and `[1]` is written." % ("`, `struct ".join(arrays),
                                                          "" if len(arrays) > 1 else "s"))
    if structs:
        hyp.append("The types.  The widths of the loads and stores are the code's, and a "
                   "pointer and a 32-bit integer often give the same bytes.  `struct %s` "
                   "stand%s for what a pointer points to: only the fields the code reaches "
                   "are written, at their offsets, named by them, with padding between them; "
                   "the rest of the layout is unknown.  The code reaches the fields through "
                   "the structure because the compiler then keeps each field's offset in the "
                   "load or store that uses it, as the disc does; a byte pointer plus an "
                   "offset makes it compute the address apart when the code reaches the same "
                   "field twice." % ("`, `struct ".join(structs), "" if len(structs) > 1
                                     else "s"))
    elif EMPTY.search(m["code"]):
        hyp.append("The form and the types.  An empty body shows neither: `void (void)` is "
                   "written, and a function that takes arguments and ignores them gives the "
                   "same bytes.  Which function of the sources it is - a method with nothing "
                   "to do, an empty destructor, a hook - the code does not say.")
        if m["flags"].startswith("-O2"):
            hyp.append("The level.  `-O1` gives the same bytes: a function this small does not "
                       "show the level of its file.  `-O2` is written, the level of most of "
                       "the accepted bodies.")
    else:
        hyp.append("The types.  The widths of the loads and stores are the code's; `char *` "
                   "is written for the pointers, and a pointer and a 32-bit integer often give "
                   "the same bytes.  The objects' layouts are unknown, so the fields are "
                   "reached by their offsets.")
    if m.get("branches") and info.get("switches"):
        hyp.append("The `switch`.  The values each case holds are the code's.  The order of the "
                   "cases is one that gives the disc's layout of the blocks; the values are "
                   "plain numbers here, and the names the authors had for them are not known.")
    if m.get("branches") and info.get("tests"):
        hyp.append("The tests.  Each compare's width and signedness are the code's: `cmpw` is "
                   "a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a 64-bit one.  The "
                   "sense of each `if` and the order of its sides are those that give the "
                   "disc's layout of the blocks; another arrangement of the same logic gives "
                   "other bytes, but the authors' own spelling is not known.")
    cplusplus = m.get("cplusplus")
    joined = m.get("joined", "")
    if "&&" in joined:
        hyp.append(TESTS_JOINED)
    elif cplusplus and re.search(r"^\s*bool c\d+ = .+ && ", m["code"], re.M):
        hyp.append("The tests in one value.  `c0` holds the tests as one `bool`, which the "
                   "compiler lays out as the disc does; the same tests written in the `if` "
                   "give other bytes (docs/COMPILER.md, a test and a call as one truth "
                   "value).")
    elif re.search(r"^\s*_Bool c\d+ = .+ && ", m["code"], re.M):
        hyp.append("The tests in one value.  `c0` holds both conditions as one `_Bool`, "
                   "which the compiler lays out as the disc does: the side that returns "
                   "falls through with a copy of the epilogue of its own.  It lays out a C++ "
                   "`if (a && f(a))` so too, and C's `&&` in the `if`, or the tests as two "
                   "`if`s, otherwise (docs/COMPILER.md, a test and a call as one truth "
                   "value).")
    truth = "bool" if cplusplus else "_Bool"
    if re.search(r"^\s*(?:_Bool|bool) t\d+ = ", m["code"], re.M):
        hyp.append("The condition held first.  `t0` holds the tests an `if` joins as one "
                   "`%s` before the `if` reads it; the compiler then lays out the code the "
                   "tests reach as the disc does, and `a && b` written in the `if` gives other "
                   "bytes, in C as in C++ (docs/COMPILER.md, a condition held in a "
                   "variable)." % truth)
    if re.search(r"^extern [^(;]*\w\([^)]*\b(?:_Bool|bool)\b[^)]*\);$", m["code"], re.M):
        hyp.append("The truth value handed on.  The code computes `x != 0` without a branch "
                   "and keeps it as a doubleword, as the compiler hands on a `%s` "
                   "argument; for an `int` argument it computes the value as a word and "
                   "extends its sign.  The callee's parameter is written `%s`; its "
                   "declaration is not known." % (truth, truth))
    if "||" in joined and re.search(r"^ *goto e0;$", m["code"], re.M):
        hyp.append(CHECKS_JOINED)
    elif cplusplus and re.search(r"^ *goto e0;$", m["code"], re.M):
        hyp.append("The checks in one value.  `c0` holds the failures of the tests as one "
                   "`bool`, and the code they fail into comes once, at the end, after a "
                   "`goto`: the compiler then lays out the failure after the first test and "
                   "each later test away from it, as the disc does.  The same tests written in "
                   "the `if` give other bytes here (docs/COMPILER.md, checks that fail into "
                   "one block).")
    elif re.search(r"^ *goto e0;$", m["code"], re.M):
        hyp.append("The checks in one value.  `c0` holds the failures of the tests as one "
                   "`_Bool`, and the code they fail into comes once, at the end, after a "
                   "`goto`: the compiler then lays out the failure after the first test and "
                   "each later test away from it, as the disc does.  Generated bindings check "
                   "their arguments so - in C++, `if (!a || !b) goto error;`, whose condition "
                   "is a `bool` -; two `if`s, or C's `||` in the `if`, put the failure out of "
                   "the way (docs/COMPILER.md, checks that fail into one block).")
    if info.get("loops"):
        one = info["loops"] == 1
        hyp.append("The loop%s.  %s - `for` when it counts down the count register, `while` "
                   "when its test comes first, `do` ... `while` when the first round runs at "
                   "once - and the width and signedness of %s test are the code's, and give "
                   "the disc's layout of the blocks.  %s variables are the values a round "
                   "hands to the next, named by their order (`x`); the authors may have "
                   "walked the same values another way - an index rather than a pointer, a "
                   "count kept apart - that gives the same bytes."
                   % ("" if one else "s", "Its form" if one else "The form of each",
                      "its" if one else "each", "Its" if one else "The loops'"))
    if m.get("branches") and re.search(r"^\s*rv\d+ = ", m["code"], re.M):
        hyp.append("The result.  A variable holds the value each side gives, and one "
                   "`return` hands it on: on the disc, the sides' values meet before the "
                   "return.")
    as_struct = set(re.findall(r"^extern struct \w+ (g_[0-9A-F]{8})\[\];$", m["code"], re.M))
    if m["globals"] and as_struct:
        many = len(m["globals"]) > 1
        hyp.append("The global%s.  %s type%s not known: %s declared as an array of the "
                   "structure the code reaches, which places %s first field at %s address; "
                   "`g_` and the address on the disc make %s alias%s."
                   % ("s" if many else "", "Their" if many else "Its",
                      "s are" if many else " is", "a global the code reaches by fields is"
                      if many else "it is", "its", "its" if not many else "the global's",
                      "their" if many else "its", "es" if many else ""))
    elif m["globals"]:
        many = len(m["globals"]) > 1
        hyp.append("The global%s.  %s type%s not known: %s reached as bytes, and no structure "
                   "is invented for %s.  `g_` and the address on the disc make %s alias%s."
                   % ("s" if many else "", "Their" if many else "Its",
                      "s are" if many else " is", "each is" if many else "it is",
                      "any" if many else "it", "their" if many else "its", "es" if many else ""))
    if m.get("functions"):
        many = len(m["functions"]) > 1
        hyp.append("The function%s whose address the code takes.  %s type%s not known: "
                   "`void (void)` is written, and the address of a function is the same "
                   "whatever its type." % ("s" if many else "", "Their" if many else "Its",
                                           "s are" if many else " is"))
    if LOCAL.search(m["code"]):
        hyp.append("The locals.  Each address the code takes in its frame starts one local, "
                   "and the loads and stores from there up to the next are its fields; a "
                   "structure stands for a local with more than one, or for one larger than "
                   "what the code reaches.  The compiler places the locals by their sizes, so "
                   "the order of their declarations shows only between locals of one size.  "
                   "Their types and names are not known.")
    if "KF" in m.get("kinds", []):
        hyp.append("The constants.  `lfs` loads a single-precision float from the %s; the "
                   "literal is written as a `float`, and the gate compares the entry's bits."
                   % ("file's own TOC" if m.get("file_toc") is not None else "TOC"))
    if info["stores"] >= 2:
        hyp.append("The order of the stores.  The compiler's scheduler moves stores: the source "
                   "writes them in an order that gives the retail one, which need not be the "
                   "authors' order.")
    if info.get("pointer"):
        hyp.append("The function a pointer leads to.  Its type is written at the call, from "
                   "what the code hands over and uses; the code reaches the pointer by the "
                   "offsets it reads, and the table it is read from - a structure of "
                   "function pointers, or a C++ class's table of virtual functions - is not "
                   "named.")
    if info["calls"] - info.get("pointer", 0):
        hyp.append("The callees' prototypes.  They are read from what the code hands over and "
                   "uses: an argument a callee ignores, or a result nothing uses, does not show; "
                   "`void` is written for a result the code drops%s." % (
                       ", but where the program shows that the routine returns one"
                       if returns_text(m, ctx) else ""))
    if info["rtype"] == "void" and info["calls"]:
        hyp.append("The return.  `void` is written.  Handing on a 64-bit result gives the same "
                   "bytes and is not ruled out; an `int` or pointer result would be extended, and "
                   "the function would be longer.")
    hyp.append("The name.  `%s` is an alias: it says the place on the disc, the target, where "
               "it was found." % name if not name.startswith("sub_") or int(name[4:], 16) == a else
               "The name.  `%s` is the alias the function was coined with, from its address in "
               "the package (config/package-to-disc.tsv)." % name)
    lines += [" *", " * What is still a hypothesis", " * --------------------------", bullets(hyp)]
    lines += [" *", " * Reopening condition", " * -------------------",
              " * The source is a match; it is promoted.  If the build's compiler or its",
              " * flags ever change, the comparison has to be run again before the body",
              " * is counted.", " */", ""]
    return "\n".join(lines), title


# a function whose body is empty
EMPTY = re.compile(r"^void \w+\(void\)\n\{\n\}\n*\Z", re.M)


def arity_text(m: dict, lifted, ctx: Context) -> list[str]:
    """For each callee the code hands fewer arguments than the registers
    the caller wrote before the call, the measure that says so; for each
    it hands more than its own code reads, the registers that say so."""
    calls = lifted.calls.values() if isinstance(lifted.calls, dict) else lifted.calls
    written, unread = {}, {}
    for c in calls:
        if c.get("target") is not None and c.get("since"):
            written.setdefault(c["target"], set()).update(c["since"])
        if c.get("target") is not None and c.get("unread"):
            unread.setdefault(c["target"], set()).update(set(c["unread"]) - set(c.get("prepared", ())))
    out = []
    for alias, address in m["callees"]:
        decl = re.search(r"^extern [^;]*\b%s\(([^)]*)\);" % re.escape(alias), m["code"], re.M)
        if not decl or address not in written:
            continue
        given = 0 if decl.group(1).strip() in ("", "void") else decl.group(1).count(",") + 1
        known = ctx.arity(address)
        extra = sorted(i for i in unread.get(address, ()) if known is not None and known <= i < given)
        if extra:
            out.append("The arguments of `%s`.  The code hands it %s, more than the %s its own "
                       "code reads (docs/ABI.md, a routine's arity): no instruction reads what "
                       "the caller wrote in %s before the call, and the compiler keeps no value "
                       "nothing uses." % (alias, num(given), num(known) if known else "none",
                                          ", ".join("`r%d`" % (3 + i) for i in extra)))
            continue
        past = sorted(i for i in written[address] if i >= given)
        if known is None or given != known or not past:
            continue
        out.append("The arguments of `%s`.  The code hands it %s, as many as its own code "
                   "reads (docs/ABI.md, a routine's arity); what the caller wrote in %s is its "
                   "own." % (alias, num(given) if given else "none",
                             ", ".join("`r%d`" % (3 + i) for i in past)))
    return out


RETURNS = {"caller": "another caller reads `%s` after it calls it",
           "code": "its own code writes `%s` last, and nothing reads it before the return",
           "kept": "it calls nothing, works on a copy of its first argument and leaves "
                   "the argument itself in `%s`"}


def returns_text(m: dict, ctx: Context) -> list[str]:
    """For each callee whose result the code ignores though it is declared
    with one, what shows that the routine returns a value."""
    out = []
    code = m["code"][m["code"].rfind("\n{\n"):]
    for alias, address in m["callees"]:
        decl = re.search(r"^extern ([^;(]*?)\b%s\(" % re.escape(alias), m["code"], re.M)
        known = ctx.returns(address)
        calls = re.findall(r"\b%s\(" % re.escape(alias), code)
        if not decl or decl.group(1).strip() == "void" or not known or not calls \
                or len(re.findall(r"^ *%s\(" % re.escape(alias), code, re.M)) != len(calls):
            continue
        out.append("The result of `%s`, which the code ignores.  The routine returns a value: "
                   "%s (docs/COMPILER.md, an ignored result); the type of the value is not known."
                   % (alias, RETURNS[known[1]] % known[0]))
    return out


def body_file(name: str, m: dict, lifted: Lifted, first_toc: str | None,
              ctx: Context) -> tuple[str, str]:
    """(the file's text, its title); ValueError when a line is over 79."""
    LITERALS.clear()
    LITERALS.update({int(g, 16): t for g, t in m.get("literals", {}).items()})
    FUNCTIONS.clear()
    FUNCTIONS.update({desc: fname for fname, _fn, desc in m.get("functions", [])})
    # what the text says is read from the statements as the lifter writes them
    plain = dict(m, code=m["plain"]) if m.get("cplusplus") else m
    text, title = header(name, plain, lifted, first_toc, ctx)
    full = text + "\n" + style(m["code"])
    long_lines = [line for line in full.splitlines() if len(line) > 79]
    if long_lines:
        raise ValueError("%s: a line over 79 columns: %r" % (name, long_lines[0]))
    return full, title
