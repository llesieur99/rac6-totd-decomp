"""The text of the files tools/class_files.py writes: what the comment of
a class's file says of its method, its destructors and its declarations.

Everything said is read from the disc, from the draft or from the gate's
results; what a method does is taken from the C file it had before.
"""
from __future__ import annotations

import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import class_bodies as cb  # noqa: E402

COMPILER = [" * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),",
            " *            target ppu-lv2 - the published sources of the SDK 1.9.0",
            " *            generation"]
# the bullets of a C file that a class's file says its own way
RESTATED = ("The name.", "The flag.", "The flags.", "The level.", "The file.", "The frame.",
            "The pairing.", "The order of the entries.")
COUNT = {1: "one", 2: "two", 3: "three", 4: "four", 5: "five", 6: "six", 7: "seven", 8: "eight",
         9: "nine", 10: "ten"}


def number(n: int) -> str:
    return COUNT.get(n, str(n))


def listed(items: list[str]) -> str:
    return items[0] if len(items) == 1 else ", ".join(items[:-1]) + " and " + items[-1]


def quoted(names: list[str]) -> str:
    return listed(["`%s`" % n for n in names])


def kept_bullets(method) -> list[str]:
    """The hypotheses of the method's C file the new file keeps."""
    _, _, tail = method.head.partition(" * What is still a hypothesis\n")
    section = re.split(r"\n \*\n \* Reopening condition", tail)[0]
    out = []
    for item in re.split(r"^ \* \* ", section, flags=re.M)[1:]:
        text = " ".join(" ".join(re.sub(r"^ \*", "", line) for line in item.splitlines()).split())
        if not text.startswith(RESTATED):
            out.append(re.sub(r"([.:;]) (?=[A-Z`])", lambda m: m[1] + ("  " if m[1] == "." else " "),
                              text))
    return out


# ---------------------------------------------------------------- the class
def places(members: list[tuple]) -> str:
    """The members of the class itself, in one sentence."""
    inline: dict[int, list[int]] = {}
    calls: dict[int, list[int]] = {}
    out = []
    for offset, kind, which in members:
        (inline if kind == "class" else calls).setdefault(which, []).append(offset)
    for which, at in inline.items():
        out.append("%s at %s, of a class whose inline destructor stores the vtable pointer of `%s`"
                   % ("the member" if len(at) == 1 else "the %s members" % number(len(at)),
                      listed(["0x%X" % a for a in at]), cb.name(which)))
    for which, at in calls.items():
        out.append("%s at %s, whose destructor is the routine at 0x%08X, called"
                   % ("the member" if len(at) == 1 else "the %s members" % number(len(at)),
                      listed(["0x%X" % a for a in at]), which))
    return "; ".join(out)


def class_paragraphs(s, vt: int, decls) -> list[str]:
    """What the destructors do, and what it says of the class."""
    tree, cls = s.disc.tree, cb.name(vt)
    evs, members = tree.events[vt], tree.members(vt) or []
    chain = decls.chain(cls)[1:]
    out = []
    calls = any(k == "call" for k, _a, _b in evs)
    kept = ("store", 0, vt) in evs
    if not chain:
        out.append("The class is a root: no other vtable pointer is stored at the start of the "
                   "object after its own.")
    else:
        up, root = tree.above(vt), tree.root[vt]
        hidden = []
        for name in chain:
            if name == cb.name(up):
                break
            hidden.append(name)
        text = "The class derives from `%s`" % cb.name(up)
        if hidden:
            text += (" through %s, %s, whose pointer%s the destructor does not store: the code "
                     "does not say which %s"
                     % ("another class" if len(hidden) == 1 else
                        "%s other classes" % number(len(hidden)), quoted(hidden),
                        "" if len(hidden) == 1 else "s",
                        "it is" if len(hidden) == 1 else "they are"))
        text += ".  "
        if up == root:
            text += ("The destructor and those above it, inline in it, each store their class's "
                     "vtable pointer; the root's comes last")
            text += (", and the compiler drops the ones before it." if not kept else
                     ".  The class's own store is kept too: a call follows it, and the routine "
                     "called may read the object." if calls else
                     ".  The class's own store is kept too.")
        else:
            text += ("The destructor and those above it, inline in it, each store their class's "
                     "vtable pointer.  With two classes or more between it and the root, the "
                     "compiler leaves two pointers of the classes above at the start of the object: "
                     "the parent's, stored through the object pointer, and the root's, `%s`, through "
                     "a copy of it the compiler zero-extends (docs/COMPILER.md, the classes above a "
                     "class)." % cb.name(root))
            if kept:
                text += ("  The class's own store is kept: a call follows it, and the routine "
                         "called may read the object." if calls else
                         "  The class's own store is kept.")
        out.append(text)
    if members:
        out.append("The class has %s: %s.  A class destroys its members from the last to the "
                   "first, then its base." % (
                       "a member with a destructor" if len(members) == 1 else
                       "%s members with a destructor" % number(len(members)), places(members)))
    above = []
    up = tree.above(vt)
    while up is not None:
        theirs = tree.members(up) or []
        if theirs:
            above.append("`%s` has %s" % (cb.name(up), places(theirs)))
        up = tree.above(up)
    if above:
        out.append("The members of the classes above are destroyed after: %s." % "; ".join(above))
    return out


def measured(pick) -> str:
    """How the drafts that differ in one respect failed."""
    said = []
    for respect, value, failure in pick.others:
        if respect == "hidden":
            what = "with %s class%s of its own above the class" % (
                "no" if value == 0 else number(value), "" if value == 1 else "es")
        elif respect == "members":
            depths = {"%s%s" % ("of the class whose pointer is stored" if d == 0 else
                                "of a class %s below that one" % number(d),
                                "" if keyed or d == 0 else " without a key function")
                      for _w, (d, keyed) in value}
            if len(depths) != 1:
                continue
            what = "with each member %s" % depths.pop()
        else:
            continue
        said.append("%s, %s" % (what, cb.failure_text(failure)))
    return "The form is measured: %s." % "; ".join(said[:3]) if said else ""


def vtable_bullet(s, vt: int, decls) -> str:
    """Where the vtables of the other classes the file declares come from."""
    cls = cb.name(vt)
    others = [n for n in decls.needed(cls) if n != cls and not n.startswith("object_")]
    keyed = [n for n in others if decls.get(n).methods]
    free = [n for n in others if n not in keyed]
    parts = []
    if keyed:
        parts.append("%s %s declared with a key function: %s vtable%s and destructors come from "
                     "other files, not from this one" % (
                         quoted(keyed), "is" if len(keyed) == 1 else "are",
                         "its" if len(keyed) == 1 else "their", "" if len(keyed) == 1 else "s"))
    if free:
        one = len(free) == 1
        parts.append("%s %s no virtual function but %s destructors, so no key function: the file "
                     "emits %s vtable%s and destructors too, as every file that needs them does, "
                     "and claims neither; the linker keeps one copy" % (
                         quoted(free), "has" if one else "have", "its" if one else "their",
                         "its" if one else "their", "" if one else "s"))
    return "The other vtables.  " + ".  ".join(p[0].upper() + p[1:] if p[0] != "`" else p
                                              for p in parts) + "." if parts else ""


# ---------------------------------------------------------------- the file
def flag_bullet(d, controls: dict[str, dict[str, str]]) -> str:
    out = []
    for control, flag in (("rename", "-frename-registers"), ("alias", "-fno-strict-aliasing")):
        if flag not in d.flags:
            continue
        failing = [r for r in controls[control].values() if not r.startswith("match")]
        if failing:
            out.append("`%s` is measured: without it the comparison fails (%s)."
                       % (flag, failing[0].split(" (")[0]))
        elif controls[control]:
            out.append("`%s` is written, the flag of the other files of its kind: without it the "
                       "functions give the same bytes." % flag)
    out.append("`-fno-rtti` is the vtables': their type-information words are zero.  "
               "`-fno-exceptions` keeps the file from naming the exception runtime, which the link "
               "does not place; it is not measured on the code.  `-ffunction-sections` places each "
               "function; it changes no instruction.")
    return "The flags.  " + "  ".join(out)


def title(s, vt: int, d) -> str:
    n = len(d.claims) - bool(d.method)
    if d.method:
        return ("The class whose vtable is at 0x%08X: `%s`, a virtual method of its own, and %s "
                "the compiler emits in the file that defines it."
                % (vt, d.member, "the two destructors" if n == 2 else "a destructor"))
    if n == 2:
        return ("The destructors of the class whose vtable is at 0x%08X: the destructor of the "
                "complete object, and the deleting destructor, which does the same and frees the "
                "object." % vt)
    return "A destructor of the class whose vtable is at 0x%08X: %s." % (vt, d.claims[-1][3])


def body_file(s, vt: int, gate: dict[str, str], controls: dict[str, dict[str, str]]) -> str:
    """The file of src/text of the class at `vt`.  `s` holds the settled
    drafts, `gate` the results of its functions, `controls` those of the
    two flags' controls."""
    d, decls, mem = s.drafts[vt], s.declarations(vt), s.disc.mem
    tree, cls = s.disc.tree, cb.name(vt)
    many, total = len(d.claims), sum(c[2] for c in d.claims)
    lines = ["/*", " * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)", " *"]
    lines += cb.para(title(s, vt, d))
    lines += [" * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,",
              " *            rebuilt PPU ELF"]
    lines += cb.wrap("Package  : not claimed.  The pairing of the two builds (docs/TARGET.md) does "
                     "not place %s, and a match in the package is not claimed"
                     % ("them" if many > 1 else "it"), " * ", " *            ")
    lines += [" * " + x for x in d.claim_lines(decls)] + COMPILER + [" * " + x for x in d.flag_lines()]
    lines += cb.wrap("Result   : **byte-exact on the disc**, the target.  The %d bytes of the %s "
                     "reproduced at %s, and the linked TOC entr%s what the disc's hold%s at %s."
                     % (total, "function are" if many == 1 else "%s functions are" % number(many),
                        "its address" if many == 1 else "their addresses",
                        "y holds" if len(d.slots) == 1 else "ies hold",
                        "s" if len(d.slots) == 1 else "",
                        "its slot" if len(d.slots) == 1 else "their slots"), " * ", " *            ")
    lines += [" *", " * The proof", " * ---------"]
    lines += cb.para("The file is compiled once, each function in a section of its own, and linked "
                     "once with each claimed function's section at its address, the callees and the "
                     "globals at theirs, the TOC entries at their slots and the TOC base at the "
                     "disc's; each function is compared with the disc's bytes, and so are the "
                     "entries:")
    lines.append(" *     python tools/verify_bodies.py --disc-only --tsv gate.tsv %s.cpp" % cls)
    for _symbol, address, _size, _what in d.claims:
        lines.append(cb.gate_line(gate["0x%X" % address]))
    lines += [" *", " * What the code does", " * ------------------"]
    functions = tree.slots[vt]
    if d.method:
        slot = functions.index(d.function)
        up = tree.above(vt)
        theirs = tree.slots[up] if up is not None else []
        text = "`%s` is the %s function the class's vtable names after the destructors" % (
            d.member, ordinal(slot - 1))
        if up is not None:
            text += (", where `%s`'s has another: an override" if slot < len(theirs) else
                     ", past the end of `%s`'s: a method of the class's own") % cb.name(up)
        lines += cb.para(text + ".")
        said = d.method.said()
        if said:
            hand = ("  Its first argument is the object, which the body keeps as `%s`."
                    % d.method.object[1] if d.method.object else "")
            lines += cb.para(said + hand)
        elif d.method.object:
            lines += cb.para("Its first argument, `%s`, is the object." % d.method.object[1])
    paragraphs = class_paragraphs(s, vt, decls)
    pick = s.picks.get(vt)
    form = measured(pick) if pick else ""
    if form:
        paragraphs[-1] += "  " + form
    for text in paragraphs:
        lines += cb.para(text)
    target = tree.real(d.delete)
    lines += cb.para("The deleting destructor does the same as the other, then hands the object to "
                     "`operator delete`, at 0x%08X%s" % (
                         target, ", through the stub at 0x%08X: `operator delete` has a TOC of its "
                         "own, and `r2` is restored after the call." % d.delete
                         if target != d.delete else ", in the same TOC group, so the call is "
                         "followed by a `nop`."))
    lines += [" * The extent", " * ----------"]
    lines += cb.para("Each start is in the module descriptor and in the class's vtable; each extent "
                     "ends with the function's last instruction, and every byte of it is compared.")
    lines += [" * The class", " * ---------"]
    more = len(functions) - 2
    lines += cb.para("The class's vtable is at 0x%08X on the disc: a zero offset-to-top, a zero "
                     "type-information word, the descriptors of the destructor of the complete "
                     "object and of the deleting destructor%s."
                     % (vt, ", then %d more" % more if more else ", and nothing after them"))
    for kind, address in zip(("D1", "D0"), functions[:2]):
        if any(address == c[1] for c in d.claims):
            continue
        what = cb.KIND_TEXT[kind][0].upper() + cb.KIND_TEXT[kind][1:]
        claim = s.disc.claims.get(address)
        if claim and claim.file != cls + ".cpp":
            lines += cb.para("%s is claimed by `src/text/%s`, written before this class was: the "
                             "file emits its own copy, which is not claimed here."
                             % (what, claim.file))
        else:
            lines += cb.para("%s, at 0x%08X, is not claimed: the tool does not read its extent."
                             % (what, address))
    lines += [" * What is still a hypothesis", " * --------------------------"]
    lines += cb.bullet(flag_bullet(d, controls))
    lines += cb.bullet(
        "The names.  `%s` and the other classes are named after the addresses of their vtables on "
        "the disc; a name ending in `_base` or `_base2` stands for a class only the code's form "
        "shows, `_member` or `_held` for the class of a member, `object_` and an address for a "
        "class known by its destructor, `method_` and an address names the method whose code is "
        "there.  They are aliases, and the symbols the gate places are their mangled forms." % cls)
    if d.method:
        lines += cb.bullet(
            "The method.  The file that defines a class's key function - its first virtual function "
            "that is not inline - emits the class's vtable and its inline destructors.  Which of "
            "the class's methods that is, the code does not say: this one is declared first.")
        for item in kept_bullets(d.method):
            lines += cb.bullet(item)
    lines += cb.bullet(
        "The declarations.  The classes' layouts are unknown beyond the vtable pointer%s: what lies "
        "between is padding.  A method's prototype is the code's when a file gives the evidence, "
        "and `void ()` otherwise (classes.h).  The class's other methods are not declared, and the "
        "vtable the file emits, which holds only what the declarations give, is not compared."
        % (" and the members that have a destructor" if any(
            tree.members(v) for v in lineage(tree, vt)) else ""))
    other = vtable_bullet(s, vt, decls)
    if other:
        lines += cb.bullet(other)
    lines += cb.bullet(
        "The other destructor.  The compiler also emits the destructor of the base object, the same "
        "code as the complete object's under another symbol; the disc keeps one copy, and only the "
        "complete object's is claimed.")
    lines += [" *", " * Reopening condition", " * -------------------"]
    lines += cb.wrap("The source is a match; it is promoted.  If the build's compiler or its flags "
                     "ever change, the comparison has to be run again before the bodies are "
                     "counted.")
    source = d.source(False, decls, s.shared(vt), [n for n in s.local[vt] if n != cls])
    return "\n".join(lines + [" */", ""]) + "\n" + source


def lineage(tree, vt: int) -> list[int]:
    out = [vt]
    while tree.above(out[-1]) is not None:
        out.append(tree.above(out[-1]))
    return out


def ordinal(n: int) -> str:
    words = {1: "first", 2: "second", 3: "third", 4: "fourth", 5: "fifth", 6: "sixth",
             7: "seventh", 8: "eighth", 9: "ninth", 10: "tenth"}
    if n in words:
        return words[n]
    return "%d%s" % (n, "th" if 10 <= n % 100 <= 20 else {1: "st", 2: "nd", 3: "rd"}.get(n % 10, "th"))
