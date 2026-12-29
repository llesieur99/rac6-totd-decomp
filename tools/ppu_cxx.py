#!/usr/bin/env python3
"""The lifter's C written as C++.

C has no type for what some of the game's routines return, a class with a
destructor or a copy constructor of its own (ppu_handles), and a comparison
used as a value is a `bool` in C++ and an `int` in C.  A body that needs
either is a C++ file.  The lifter
writes C; `cplusplus` writes the same statements as C++: the externs and
the function in C linkage, `bool`, and a cast where C converts a pointer
silently and C++ refuses to.

A small reader of the lifter's own statements gives each expression its
type; `Unread` says a statement is not one of those.
"""

from __future__ import annotations

import itertools
import re

TOKEN = re.compile(r"""\s*(?:
    (?P<num>0[xX][0-9a-fA-F]+[uUlL]*|\d+\.\d*(?:[eE][-+]?\d+)?[fF]?|\d+(?:[eE][-+]?\d+)?[uUlLfF]*)
  | (?P<name>\{callee:[0-9A-F]+\}\w*|(?:\{fn\})?\w+)
  | (?P<text>"(?:[^"\\]|\\.)*"|'(?:[^'\\]|\\.)*')
  | (?P<op>->|<<=|>>=|<<|>>|<=|>=|==|!=|&&|\|\||\+\+|--|[-+*/%&|^]=|\.\.\.|[-+*/%&|^~!<>=?:;,.()\[\]{}])
)""", re.X)
WORDS = {"char", "short", "int", "long", "float", "double", "unsigned", "signed", "void", "_Bool",
         "bool", "struct", "const", "volatile", "union", "vector"}
LEVELS = [("||",), ("&&",), ("|",), ("^",), ("&",), ("==", "!="), ("<", ">", "<=", ">="),
          ("<<", ">>"), ("+", "-"), ("*", "/", "%")]
ASSIGN = {"=", "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>="}
ZERO, NUMBER, TEXT = "0", "number", "text"


class Unread(Exception):
    """A statement the reader has no rule for."""


def tokens(text: str) -> list[tuple[str, str]]:
    out, at = [], 0
    text = text.rstrip()
    while at < len(text):
        m = TOKEN.match(text, at)
        if m is None:
            raise Unread(text[at:at + 20])
        out.append((m.lastgroup, m[m.lastgroup]))
        at = m.end()
    return out


def plain(kind: str) -> str:
    """A type without its qualifiers, its stars together."""
    kind = re.sub(r"\b(?:const|volatile|extern|static|inline)\b", " ", kind)
    stars = kind.count("*")
    return " ".join(kind.replace("*", " ").split()) + (" " + "*" * stars if stars else "")


def pointer(kind) -> bool:
    return bool(kind) and (kind.endswith("*") or kind.endswith(")"))


def pointed(kind):
    if kind and kind.endswith("*"):
        return kind[:-1].rstrip()
    return None


def to_pointer(kind):
    return None if kind is None else kind + ("*" if kind.endswith("*") else " *")


class Scope:
    """The types the code declares."""

    def __init__(self):
        self.fields: dict[tuple, str] = {}
        self.names: dict[str, str] = {}
        self.calls: dict[str, tuple] = {}
        # what a call hands each parameter: {(routine, its place): types}
        self.handed: dict[tuple, set] = {}

    def params(self, name: str) -> list[str]:
        """The routine's parameters as its declaration writes them: one that
        receives a string takes a pointer to `const`, which C++ asks for."""
        out = list(self.calls[name][1])
        for i, kind in enumerate(out):
            found = self.handed.get((name, i), set())
            if kind == "void *" and TEXT in found:
                out[i] = "const char *" if found <= {TEXT, "char *", ZERO} else "const void *"
        return out


def converted(kind, found, text: str) -> str:
    """The expression `text` of type `found`, as C++ takes it for `kind`."""
    if kind is None or found == kind:
        return text
    atom = re.match(r"^[\w{}:.]+(?:(?:->|\.)\w+|\(\))*$", text) is not None \
        or re.match(r"^\{callee:[0-9A-F]+\}\([^()]*\)$", text) is not None \
        or closed(text)
    if pointer(kind):
        if found == ZERO or kind == "void *" and pointer(found) and "(*)" not in found:
            return text
        return "(%s)%s" % (kind, text if atom else "(%s)" % text)
    if pointer(found) and not kind.startswith("struct"):
        wide = kind if kind in ("int", "unsigned int", "long", "unsigned long",
                                "long long", "unsigned long long") else "unsigned int"
        return "(%s)%s" % (wide, text if atom else "(%s)" % text)
    return text


def closed(text: str) -> bool:
    """Whether the first parenthesis closes at the end."""
    if not text.startswith("("):
        return False
    depth = 0
    for i, c in enumerate(text):
        depth += (c == "(") - (c == ")")
        if depth == 0:
            return i == len(text) - 1
    return False


class Reader:
    """One expression: its type, and its text with the casts C++ wants."""

    def __init__(self, scope: Scope, toks: list):
        self.scope, self.toks, self.at = scope, toks, 0

    def peek(self, ahead: int = 0) -> str:
        i = self.at + ahead
        return self.toks[i][1] if i < len(self.toks) else ""

    def take(self, want: str | None = None) -> str:
        t = self.peek()
        if not t or want is not None and t != want:
            raise Unread("%r for %r" % (t, want))
        self.at += 1
        return t

    def whole(self):
        kind, text = self.comma()
        if self.at != len(self.toks):
            raise Unread(self.peek())
        return kind, text

    def comma(self):
        kind, text = self.assignment()
        while self.peek() == ",":
            self.take()
            kind, more = self.assignment()
            text += ", " + more
        return kind, text

    def assignment(self):
        kind, text = self.ternary()
        if self.peek() in ASSIGN:
            op = self.take()
            found, value = self.assignment()
            text = "%s %s %s" % (text, op, converted(kind, found, value) if op == "=" else value)
        return kind, text

    def ternary(self):
        kind, text = self.binary(0)
        if self.peek() != "?":
            return kind, text
        self.take()
        a, one = self.comma()
        self.take(":")
        b, two = self.ternary()
        if pointer(a) and pointer(b) and a != b:
            two = converted(a, b, two)
        elif pointer(a) and b != ZERO and not pointer(b):
            two = converted(a, b, two)
        elif pointer(b) and a != ZERO and not pointer(a):
            one, a = converted(b, a, one), b
        kind = b if a == ZERO and b != ZERO else a
        return kind, "%s ? %s : %s" % (text, one, two)

    def binary(self, level: int):
        if level == len(LEVELS):
            return self.unary()
        kind, text = self.binary(level + 1)
        while self.peek() in LEVELS[level]:
            op = self.take()
            other, more = self.binary(level + 1)
            if level in (5, 6):
                if pointer(kind) and pointer(other) and kind != other:
                    more = converted(kind, other, more)
                elif pointer(kind) and other not in (ZERO,) and not pointer(other):
                    more = converted(kind, other, more)
                elif pointer(other) and kind not in (ZERO,) and not pointer(kind):
                    text = converted(other, kind, text)
            text = "%s %s %s" % (text, op, more)
            if level < 7:
                kind = "bool" if level in (0, 1, 5, 6) else self.mixed(kind, other)
            elif op == "-" and pointer(kind) and pointer(other):
                kind = "int"
            elif op in "+-" and (pointer(kind) or pointer(other)):
                kind = kind if pointer(kind) else other
            else:
                kind = self.mixed(kind, other)
        return kind, text

    @staticmethod
    def mixed(a, b):
        for k in ("double", "float", "unsigned long long", "long long", "unsigned int"):
            if k in (a, b):
                return k
        return NUMBER if NUMBER in (a, b) or ZERO in (a, b) else "int"

    def kind_here(self):
        """The type written at the token, None when it is no type."""
        i, stars, words = self.at, 0, []
        while self.toks[i:] and self.toks[i][1] in WORDS:
            words.append(self.toks[i][1])
            i += 1
            if words[-1] == "struct":
                words.append(self.toks[i][1])
                i += 1
        if not words:
            return None
        while self.toks[i:] and self.toks[i][1] in ("*", "const"):
            words.append(self.toks[i][1])
            i += 1
        if self.toks[i:] and self.toks[i][1] == "(" and self.toks[i + 1][1] == "*":
            # a pointer to a function: its result, its parameters
            if self.toks[i + 2][1] != ")" or self.toks[i + 3][1] != "(":
                raise Unread("a type")
            depth, j = 0, i + 3
            while True:
                depth += (self.toks[j][1] == "(") - (self.toks[j][1] == ")")
                j += 1
                if not depth:
                    break
            inside = Reader(self.scope, self.toks[i + 4:j - 1])
            params = inside.params()
            self.at = j
            return "%s (*)(%s)" % (plain(" ".join(words)), ", ".join(params) or "void")
        self.at = i
        return plain(" ".join(words))

    def params(self) -> list[str]:
        out = []
        while self.at < len(self.toks):
            if self.peek() == "...":
                self.take()
                out.append("...")
            else:
                kind = self.kind_here()
                if kind is None:
                    raise Unread("a parameter")
                if kind != "void":
                    out.append("void *" if kind == "char *" else kind)
            if self.at < len(self.toks):
                self.take(",")
        return out

    def unary(self):
        t = self.peek()
        if t == "(" and self.peek(1) in WORDS:
            self.take()
            kind = self.kind_here()
            self.take(")")
            _found, text = self.unary()
            shown = kind if ")" in kind else re.sub(r"_Bool", "bool", kind)
            return kind, "(%s)%s" % (shown, text)
        if t in ("-", "~", "+"):
            self.take()
            kind, text = self.unary()
            return kind if kind != ZERO else NUMBER, t + text
        if t == "!":
            self.take()
            _k, text = self.unary()
            return "bool", "!" + text
        if t == "*":
            self.take()
            at = self.at
            kind, text = self.unary()
            if self.toks[at][1] == "(" and self.toks[at + 1][1] in WORDS and "(*)" not in kind:
                # what is read through a cast keeps its `const`
                end = next(i for i in range(at, len(self.toks)) if self.toks[i][1] == ")")
                was = " ".join(x for _g, x in self.toks[at + 1:end])
                shown = re.sub(r"\* (?=[*c])", "*", was)
                text = "(%s)%s" % (shown, text[text.index(")") + 1:])
            return pointed(kind), "*" + text
        if t == "&":
            self.take()
            kind, text = self.unary()
            return to_pointer(kind), "&" + text
        if t in ("++", "--"):
            self.take()
            kind, text = self.unary()
            return kind, t + text
        return self.postfix()

    def postfix(self):
        kind, text = self.primary()
        while True:
            t = self.peek()
            if t == "(":
                kind, text = self.call(kind, text)
            elif t == "[":
                self.take()
                _k, index = self.comma()
                self.take("]")
                kind, text = pointed(kind), "%s[%s]" % (text, index)
            elif t in ("->", "."):
                self.take()
                name = self.take()
                record = pointed(kind) if t == "->" else kind
                kind = self.scope.fields.get((record, name))
                text += t + name
            elif t in ("++", "--"):
                text += self.take()
            else:
                return kind, text

    def call(self, kind, text):
        self.take("(")
        args = []
        while self.peek() != ")":
            args.append(self.assignment())
            if self.peek() == ",":
                self.take()
        self.take(")")
        result, params = None, None
        if text in self.scope.calls:
            result, params = self.scope.calls[text]
        elif kind and "(*)" in kind:
            result, inside = kind.split(" (*)(", 1)
            params = [] if inside == "void)" else inside[:-1].split(", ")
        elif text.startswith("__builtin_"):
            result = "double" if not text.endswith("f") else "float"
        out = []
        for i, (found, value) in enumerate(args):
            want = params[i] if params is not None and i < len(params) and params[i] != "..." else None
            literal = value.startswith('"')
            if literal and want == "void *" and text not in self.scope.calls:
                value = "(char *)" + value      # a type written at the call
            self.scope.handed.setdefault((text, i), set()).add(TEXT if literal else found)
            if params is not None and i >= len(params) and "..." not in params:
                raise Unread("an argument the declaration does not have")
            out.append(converted(want, found, value))
        if params is not None and len(args) < len([p for p in params if p != "..."]):
            raise Unread("an argument is missing")
        return result, "%s(%s)" % (text, ", ".join(out))

    def primary(self):
        if self.at >= len(self.toks):
            raise Unread("an end")
        group, t = self.toks[self.at]
        self.at += 1
        if t == "(":
            kind, text = self.comma()
            self.take(")")
            return kind, "(%s)" % text
        if group == "num":
            if re.fullmatch(r"0[xX][0-9a-fA-F]+", t) and int(t, 16) >> 32:
                t += "LL"           # C++ of 1998 has no wider constant without it
            if re.fullmatch(r"0[xX]?0*[uUlL]*", t):
                return ZERO, t
            return ("float" if t[-1] in "fF" and not t.lower().startswith("0x") else
                    "double" if "." in t else NUMBER), t
        if group == "text":
            while self.at < len(self.toks) and self.toks[self.at][0] == "text":
                t += " " + self.take()          # one string in several literals
            return "char *", t
        if group == "name" and t not in WORDS:
            if t in self.scope.calls and self.peek() != "(":
                result, params = self.scope.calls[t]        # the function's address
                return "%s (*)(%s)" % (result, ", ".join(params) or "void"), t
            return self.scope.names.get(t), t
        raise Unread(t)


DECLARED = re.compile(r"^((?:(?:const|volatile|unsigned|signed|struct (?:\{fn\}_)?\w+|char|short|int|long|"
                      r"float|double|_Bool|bool|void)\s+)+\**\s*)(\w+)((?:\[\w+\])*)(?: = (.*))?;$")
NAME = r"(?:(?:\{callee:[0-9A-F]+\}|\{fn\})\w*|\w+)"
STRUCT = re.compile(r"^struct ((?:\{fn\}_)?\w+) \{\n(.*?)^\}([^\n]*);\n", re.M | re.S)
EXTERN = re.compile(r"^(extern )?((?:(?:\{fn\}_)?\w+ )+\**)(%s)\((.*?)\)((?: __attribute__\(\(.*\)\))*);$" % NAME)
FUNCTION = re.compile(r"^(static inline )?((?:(?:\{fn\}_)?\w+ )+\**)(%s)\(([^;]*)\)$" % NAME)


def array(kind: str, sizes: str) -> str:
    for _ in range(sizes.count("[")):
        kind = to_pointer(kind)
    return kind


def fields(scope: Scope, record: str, text: str) -> None:
    lines, i = [x.strip() for x in text.split("\n")], 0
    while i < len(lines):
        if lines[i] in ("union {", "struct {"):
            j = i + 1
            while not lines[j].startswith("}"):
                j += 1
            name = lines[j][1:].strip(" ;")
            inner = "%s.%s" % (record, name)
            scope.fields[record, name] = inner
            fields(scope, inner, "\n".join(lines[i + 1:j]))
            i = j + 1
            continue
        for part in re.findall(r"[^;]+;", lines[i]):
            m = DECLARED.match(part.strip())
            if m:
                scope.fields[record, m[2]] = array(plain(m[1]), m[3])
        i += 1


def parameters(text: str) -> list[tuple[str, str]]:
    """[(type, name)] of a definition's parameters."""
    out = []
    for part in ([] if text in ("", "void") else text.split(", ")):
        m = re.match(r"^(.*?)(\w+)((?:\[\w*\])?)$", part)
        if m is None or m[1].strip() in ("", "unsigned", "struct"):
            raise Unread(part)
        out.append((array(plain(m[1]), m[3]), m[2]))
    return out


def statement(scope: Scope, line: str, result: str) -> str:
    """One line of a function's body."""
    m = re.match(r"^( *)(.*)$", line)
    pad, text = m[1], m[2]

    def read(x: str):
        return Reader(scope, tokens(x)).whole()
    if text in ("", "{", "}", "} else {", "else", "do {", "for (;;) {", "break;", "continue;",
                "return;", ";") \
            or re.match(r"^(?:goto \w+;|\w+:;?|(?:case .*|default):(?: \{)?|/\*.*\*/)$", text):
        return line
    m = DECLARED.match(text)
    if m:
        kind = array(plain(m[1]), m[3])
        scope.names[m[2]] = kind
        if m[4] is None:
            return line
        found, value = read(m[4])
        return "%s%s%s = %s;" % (pad, m[1], m[2], converted(kind, found, value))
    m = re.match(r"^return (.*);$", text)
    if m:
        found, value = read(m[1])
        return "%sreturn %s;" % (pad, converted(result, found, value))
    m = re.match(r"^((?:\}? ?else )?if|while|switch|\} while) \((.*)\)( \{|;|)$", text)
    if m:
        return "%s%s (%s)%s" % (pad, m[1], read(m[2])[1], m[3])
    m = re.match(r"^for \((.*?); (.*?); (.*)\)( \{|)$", text)
    if m:
        first = statement(scope, m[1] + ";", result)[:-1] if m[1] else ""
        return "%sfor (%s; %s; %s)%s" % (pad, first, read(m[2])[1] if m[2] else "",
                                         read(m[3])[1] if m[3] else "", m[4])
    if text.endswith(";"):
        return "%s%s;" % (pad, read(text[:-1])[1])
    raise Unread(text)


# A comparison used as a value is an `int` in C and a `bool` in C++, which
# the compiler computes in a register before it converts and stores it.
MARK = "/* C++ */\n"
VALUE = re.compile(r"^ +(?!if |while |for |\} while |do )[^\n]*(?: [=!<>]= | [<>] |\(_Bool\)|\b_Bool )", re.M)


def with_cplusplus(found: list) -> list:
    """The variants, and after each that has a comparison for a value the
    same code to be compiled as C++ (`|cxx`)."""
    out = []
    for v in found:
        out.append(v)
        if VALUE.search(v[2]):
            out.append((v[0] + "|cxx", v[1], MARK + v[2]) + tuple(v[3:]))
    return out


# a line that goes to the block of C linkage in its place
LINKED = object()


# a line of a body that ends no statement, and the condition of one written
# without braces, which ends there
OPEN = re.compile(r"^ .*(?<![;{}:/])$")
CONDITION = re.compile(r"^ *(?:(?:\} )?else|(?:(?:\} )?else )?(?:if|while|for) \(.*\))$")


def unfolded(code: str) -> str:
    """The code with each statement, prototype and condition on one line, as
    the reader takes them; src/text folds them at 79 columns."""
    out: list[str] = []
    depth = 0
    for line in code.split("\n"):
        if depth:
            out[-1] += ("" if out[-1].endswith("(") else " ") + line.strip()
        elif out and OPEN.match(out[-1]) and not CONDITION.match(out[-1]):
            out[-1] += " " + line.strip()
        else:
            out.append(line)
            depth = 0
        plain_line = re.sub(r'"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'', "", line)
        depth += plain_line.count("(") - plain_line.count(")")
    return "\n".join(out)


HELD = re.compile(r"^( *)(?:_Bool|bool) (c\d+) = (.*);\n\1if \(\2\)", re.M)


def conditions(code: str) -> str:
    """The code with each condition the lifter holds in a truth value for C's
    sake, `bool c0 = a || b; if (c0)`, written in its `if`: the condition of
    a C++ `if` is a `bool`, and the compiler lays both out alike
    (docs/COMPILER.md, a test and a call as one truth value)."""
    def inside(m: re.Match) -> str:
        if len(re.findall(r"\b%s\b" % m[2], m.string)) != 2 * len(
                re.findall(r"\b(?:_Bool|bool) %s = " % m[2], m.string)):
            return m[0]                 # read again, or tested elsewhere
        return "%sif (%s)" % (m[1], m[3])
    return HELD.sub(inside, code)


REPORT = re.compile(r"^( *)if \((.*)\) \{\n"
                    r"(?: +[\w ]+[ *](?P<held>v\d+) = (?P<value>[^;\n]*);\n)?"
                    r" +(?:int \w+ = )?(?P<call>\w+\(.*\));\n\1\}(?! else)$", re.M)
FAILS = {" == ": " != ", " != ": " == ", " < ": " >= ", " >= ": " < ", " > ": " <= ", " <= ": " > "}


def outer_split(text: str, op: str) -> list[str]:
    """`text` cut at each `op` outside its parentheses and strings."""
    out, depth, at, i = [], 0, 0, 0
    while i < len(text):
        c = text[i]
        if c in "\"'":
            i += 1
            while text[i] != c:
                i += 2 if text[i] == "\\" else 1
        elif c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif depth == 0 and text.startswith(op, i):
            out.append(text[at:i])
            at = i + len(op)
            i = at - 1
        i += 1
    return out + [text[at:]]


def holds(failure: str) -> str:
    """The test that holds where `failure` does not."""
    parts = outer_split(failure, " || ")
    if len(parts) > 1:
        return " && ".join(holds(p) for p in parts)
    if len(outer_split(failure, " && ")) == 1:
        for op, other in FAILS.items():
            sides = outer_split(failure, op)
            if len(sides) == 2:
                return sides[0] + other + sides[1]
        if re.fullmatch(r"!\w+(?:\(.*\))?", failure):
            return failure[1:]
    return "!%s" % failure if re.fullmatch(r"\w+(?:\([^()]*\))?", failure) else "!(%s)" % failure


def checks(code: str, routine: str) -> str:
    """The code with each `if (failure) { routine(...); }` written as an
    assertion's macro expands, `(test) ? (void)0 : (void)routine(...);`: the
    condition is then no `if`'s, and C++ lays its tests out as C does those
    of an `if` (docs/COMPILER.md, checks that report)."""
    def one(m: re.Match) -> str:
        call = m["call"]
        if not call.startswith(routine + "("):
            return m[0]
        if m["held"]:
            if len(re.findall(r"\b%s\b" % m["held"], call)) != 1:
                return m[0]
            call = re.sub(r"\b%s\b" % m["held"], lambda _x: m["value"], call)
        test = holds(m[2])
        shown = test if re.fullmatch(r"\w+(?:\([^()]*\))?", test) else "(%s)" % test
        return "%s%s ? (void)0 : (void)%s;" % (m[1], shown, call)
    return REPORT.sub(one, code)


def joined(code: str) -> str:
    """What joins the tests of the conditions `conditions` writes in their
    `if`: "&&", "||", both or neither."""
    found = {op for m in HELD.finditer(code) if conditions(m[0]) != m[0]
             for op in re.findall(r"&&|\|\|", m[3])}
    return " ".join(sorted(found))


def cplusplus(code: str) -> str | None:
    """The code as C++; None when a statement of it is not read."""
    try:
        return written(code)
    except (Unread, IndexError):
        return None


def written(code: str) -> str:
    scope = Scope()
    for m in STRUCT.finditer(code):
        fields(scope, "struct " + m[1], m[2])
    out, linked, body, result = [], [], False, ""
    ours = set(re.findall(r"^(?!extern |static )(?:(?:\{fn\}_)?\w+ )+\**(%s)\([^;]*\)\n\{$" % NAME, code, re.M))
    for line in code.split("\n"):
        if body:
            if line == "}":
                body = False
                scope.names = dict(outside)
            elif line != "{":
                line = statement(scope, line, result)
            out.append(line)
            continue
        m = EXTERN.match(line)
        if m:
            if m[3] in ours:
                # a function of this file: its own types, `(void)` as written
                scope.calls[m[3]] = (plain(m[2]), [k for k, _n in parameters(m[4])])
                linked.append(line)
            else:
                kind = plain(m[2])
                params = Reader(scope, tokens(m[4])).params() if m[4] else []
                scope.calls[m[3]] = (kind, params)
                linked.append((kind, m[3], m[5]))
            out.append(LINKED)
            continue
        m = re.match(r"^extern (.*?)(\w+)((?:\[\w*\])*);$", line)
        if m:
            scope.names[m[2]] = array(plain(m[1]), m[3])
            linked.append(line)
            out.append(LINKED)
            continue
        m = FUNCTION.match(line)
        if m and not line.startswith((" ", "typedef")):
            result = plain(m[2])
            given = parameters(m[4])
            scope.calls[m[3]] = (result, [k for k, _n in given])
            outside = dict(scope.names)
            scope.names.update((n, k) for k, n in given)
            body = True
            out.append(line if m[1] else 'extern "C" ' + line)
            continue
        out.append(line)
    text, rest = [], iter(linked)
    for alike, lines in itertools.groupby(out, key=lambda x: x is LINKED):
        if not alike:
            text += lines
            continue
        text.append('extern "C" {')
        for _line in lines:
            x = next(rest)
            text.append(x if isinstance(x, str) else "extern %s%s%s(%s)%s;"
                        % (x[0], "" if x[0].endswith("*") else " ", x[1],
                           ", ".join(scope.params(x[1])) or "void", x[2]))
        text.append("}")
    return re.sub(r"\b_Bool\b", "bool", "\n".join(text))
