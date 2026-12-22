#!/usr/bin/env python3
"""Write the destructors of C++ classes: find them through the vtables of
the disc, draft each class's source in the forms of hierarchy its code
can come from, and write the files of src/text for the forms the gate
matches.

The steps, in the order they are run (every path below is the default):

    python tools/class_bodies.py drafts
    python tools/verify_bodies.py --disc-only --src work/classes/drafts/<form> \\
        --tsv work/classes/drafts/<form>.tsv          (for each form it lists)
    python tools/class_bodies.py pick
    python tools/verify_bodies.py --disc-only --src work/classes/chosen \\
        --tsv work/classes/chosen.tsv
    python tools/verify_bodies.py --disc-only --src work/classes/controls/<folder> \\
        --tsv work/classes/controls/<folder>.tsv      (slot, entries, callee, rename)
    python tools/class_bodies.py write

* `drafts` reads every vtable of the disc whose first two slots hold the
  descriptors of functions no file of src/text claims: the destructor of
  the complete object (`D1`) and the deleting destructor (`D0`).  A
  destructor stores vtable pointers - the TOC entries it reads hold the
  address 8 bytes past the start of a vtable - and the deleting one calls
  `operator delete`.  What it stores says where the class sits:
  - one pointer, a root's: the class derives from that root, whose
    destructor is inline, either directly (form `root`) or through one
    or two classes whose own stores the compiler drops (forms `hidden`
    and `hidden2`);
  - two pointers, a root's and a middle class's: the class derives from
    the middle class, which derives from the root through one or two
    classes whose stores are dropped (forms `middle` and `middle2`).
    Those classes are declared with inline destructors only, or with a
    key function too, an override of the root's first method (forms
    `middle_keyed` and `middle2_keyed`): then the file emits neither
    their vtables nor their destructors, and so writes its TOC entries in
    the order the class's own destructors name them - the middle class's
    first;
  - its own pointer: the class is a root (form `own`), or it calls the
    destructor of a base that is not inline (form `call`).
  Each form is a draft of its own, with the shared classes in
  `classes.h`; the gate decides between them.  A class whose vtable
  another destructor stores is set aside: its destructor is inline in
  the others, so its own copies are emitted by the file that holds its
  key function, which this tool does not write.  So are a class below
  a class that has a file of its own, which defines its destructor
  (`classes.h` would declare that one with an inline destructor), a
  function the package's placement table places, a call to a base that is not a class of the disc, and a
  deleting destructor that calls another routine than the one most of
  them call, directly or through a stub: `operator delete`.  The
  functions are bounded by the starts of the catalogue and those the
  module descriptor names, as tools/todo.py bounds them; a destructor
  they do not bound within 24 instructions is not read, and its class's
  file claims the other one.  A class whose TOC entries do not follow
  each other - other functions of the game's file read the ones between
  them first - is drafted with a `Slots` line, which the gate places each
  entry at, and without the keyed forms, whose order of the entries the
  gate then does not tell apart.  With `--complete`, a class whose file
  this tool wrote claims one of its destructors only is drafted again
  with both.
* `pick` keeps, for each class, the form whose draft the gate matched -
  and, for the classes below one middle class, the form most of them
  take, since the middle class is declared once - and writes the files
  in `chosen/` and the negative controls: the slot moved by one entry;
  the vtable a TOC entry holds moved by four bytes; the callee moved by
  four bytes; and, measured rather than required to fail, the flags
  without `-frename-registers`.
* `write` checks that the gate matched every file of `chosen/` and
  refused every required control, and writes the files of src/text with
  their header, the classes the files share in `src/text/classes.h`, and
  the rows of src/README.md in `rows.md`.  It does not overwrite a file it
  did not write itself; with `--complete`, it rewrites the file of a
  class that claims one destructor, which it wrote before.

Everything but the files of src/text stays in the work directory, which
git ignores: the drafts name addresses of the game's executable.

Exit status: 0, 1 when a step finds nothing to do, 2 on a usage error.
"""
from __future__ import annotations

import argparse
import collections
import csv
import json
import os
import re
import struct
import sys
from dataclasses import dataclass, field, asdict

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import body_text  # noqa: E402
import verify_bodies as vb  # noqa: E402
import todo  # noqa: E402
from ppu_elf import PpuElf  # noqa: E402
from ppu_modules import descriptor  # noqa: E402

DEFAULT_WORK = os.path.join(vb.ROOT, "work", "classes")
HEADER = "classes.h"
FLAGS = "-O2 -falign-functions=4 -frename-registers -fno-rtti -fno-exceptions -ffunction-sections"
RENAME = "-frename-registers"
FORMS = ("root", "hidden", "hidden2", "middle", "middle2", "middle_keyed", "middle2_keyed",
         "own", "call")
# the classes whose own stores the compiler drops, between a root and what is below it
DROPPED = {"root": 0, "hidden": 1, "hidden2": 2, "middle": 1, "middle2": 2,
           "middle_keyed": 1, "middle2_keyed": 2}
# the forms below a middle class; in the keyed ones, the classes whose stores
# are dropped are declared with a key function (Model.dropped)
MIDDLE = ("middle", "middle2", "middle_keyed", "middle2_keyed")
KEYED = ("middle_keyed", "middle2_keyed")
DROPPED_CLASS = re.compile(r"_base\d*$")
NUMBERS = {1: "one", 2: "two"}
CONTROLS = ("slot", "entries", "callee", "rename")
REQUIRED = ("slot", "entries", "callee")    # the gate must refuse these; rename is measured
LWZ = 32
LD_R2 = 0xE8410028              # ld r2, 40(r1): the TOC restored after a stub
MAX_WORDS = 24
KIND_TEXT = {"D1": "the destructor of the complete object", "D0": "the deleting destructor"}


# ---------------------------------------------------------------- memory
class Memory:
    """The words of the executable, and its function descriptors."""

    def __init__(self, elf: PpuElf):
        self.elf = elf
        pairs = descriptor(elf)
        self.code = {elf.entry + 8 * i: f for i, (f, _m) in enumerate(pairs)}
        self.toc = {f: m for f, m in pairs}
        self.descriptor_of = {f: d for d, f in self.code.items()}

    def word(self, address: int) -> int | None:
        try:
            return struct.unpack(">I", self.elf.read_vaddr(address, 4))[0]
        except Exception:   # an address outside the image
            return None

    def read(self, address: int, size: int) -> bytes:
        return self.elf.read_vaddr(address, size)

    def data_words(self):
        """(address, word) of every word of the data segments."""
        for ph in self.elf.program_headers():
            if not ph.is_load or ph.flags & 1 or not ph.filesz or not ph.vaddr:
                continue
            data = self.elf.read_vaddr(ph.vaddr, ph.filesz)
            for offset in range(0, len(data) - 3, 4):
                yield ph.vaddr + offset, struct.unpack_from(">I", data, offset)[0]


# ---------------------------------------------------------------- reading code
def toc_loads(words: list[int], toc: int) -> list[tuple[int, int]] | None:
    """The TOC slots the words load with `lwz rX, d(r2)`, in order; None
    when another instruction takes r2 as its base."""
    out = []
    for w in words:
        if (w >> 26) in todo.D_FORM and ((w >> 16) & 0x1F) == 2:
            if (w >> 26) != LWZ:
                return None
            d = w & 0xFFFF
            out.append(toc + (d - 0x10000 if d & 0x8000 else d))
    return out


def is_vptr(mem, value: int | None) -> bool:
    """True when `value` is 8 bytes past the start of a vtable: two zero
    words (offset to top, type information) before it, a descriptor at it."""
    if value is None or value < 8:
        return False
    return mem.word(value - 8) == 0 and mem.word(value - 4) == 0 and mem.word(value) in mem.code


@dataclass
class Dtor:
    kind: str                       # "D1" or "D0"
    address: int
    size: int
    toc: int
    loads: list                     # [slot, value] of the TOC entries read, in order
    calls: list
    claimed: str | None = None      # the file of src/text that claims it


@dataclass
class Family:
    vtable: int
    dtors: dict = field(default_factory=dict)   # kind -> Dtor
    stores: list = field(default_factory=list)  # the vtables stored, in load order
    slots: list = field(default_factory=list)
    toc: int = 0
    delete: int | None = None
    delete_stub: bool = False       # the call to delete restores r2 after it
    delete_target: int | None = None    # where the stub branches, or the callee itself
    base_call: int | None = None
    base_class: int | None = None
    forms: list = field(default_factory=list)
    unread: dict = field(default_factory=dict)  # kind -> [address, span or None]


def stub_target(mem, address: int) -> int | None:
    """Where a stub branches: `std r2,40(r1)`, `addis r2,r2,hi`,
    `addi r2,r2,lo`, `b target` - the call into another TOC group."""
    w = [mem.word(address + 4 * i) for i in range(4)]
    if w[0] != 0xF8410028 or (w[1] >> 16) != 0x3C42 or (w[2] >> 16) != 0x3842             or (w[3] & 0xFC000003) != 0x48000000:
        return None
    li = w[3] & 0x03FFFFFC
    if li & 0x02000000:
        li -= 0x04000000
    return address + 12 + li


def read_dtor(mem, kind: str, address: int, span: int, claimed: str | None) -> Dtor | None:
    words = todo.body_words(mem.read(address, span))
    if not words or len(words) > MAX_WORDS or todo.BLR not in words:
        return None
    toc = mem.toc.get(address)
    loads = toc_loads(words, toc) if toc else None
    if not loads:
        return None
    entries = [[slot, mem.word(slot)] for slot in loads]
    if not all(is_vptr(mem, value) for _slot, value in entries):
        return None
    return Dtor(kind, address, 4 * len(words), toc, entries,
                todo.call_targets(words, address), claimed)


def vtables(mem) -> dict[int, tuple[int, int | None]]:
    """vtable address -> (D1, D0): every place of the data whose two
    previous words are zero and which holds a descriptor."""
    out = {}
    for address, value in mem.data_words():
        if value in mem.code and mem.word(address - 8) == 0 and mem.word(address - 4) == 0:
            d0 = mem.word(address + 4)
            out[address - 8] = (mem.code[value], mem.code.get(d0))
    return out


def methods(mem, vtable: int, starts: list[int]) -> list[int]:
    """The descriptors after the two destructors, up to the next vtable."""
    following = [s for s in starts if s > vtable]
    end = following[0] if following else vtable + 4096
    out, address = [], vtable + 16
    while address < end and mem.word(address) in mem.code:
        out.append(mem.word(address))
        address += 4
    return out


def survey(mem, catalogue: list[int], files: dict[int, str], placed: set[int]):
    """(families by vtable, reasons the others were set aside, the vtable
    starts)."""
    spans = {a: (catalogue[i + 1] if i + 1 < len(catalogue) else a + 4 * MAX_WORDS) - a
             for i, a in enumerate(catalogue)}
    found = vtables(mem)
    families, skipped = {}, collections.Counter()
    for vt, (d1, d0) in sorted(found.items()):
        dtors, unread = {}, {}
        for kind, address in (("D1", d1), ("D0", d0)):
            dtor = None
            if address in spans:
                dtor = read_dtor(mem, kind, address, spans[address], files.get(address))
            if dtor:
                dtors[kind] = dtor
            else:
                unread[kind] = [address, spans.get(address)]
        if not dtors or all(d.claimed for d in dtors.values()):
            continue
        family = Family(vt, dtors, unread=unread)
        stores = {tuple(v for _s, v in d.loads) for d in dtors.values()}
        if len(stores) != 1:
            skipped["the two destructors store different pointers"] += 1
            continue
        family.stores = [v - 8 for v in next(iter(stores))]
        first = dtors.get("D1") or dtors["D0"]
        family.slots = [s for s, _v in first.loads]
        family.toc = first.toc
        if d0 in spans:
            words = todo.body_words(mem.read(d0, spans[d0]))
            if todo.BLR in words:           # the deleting destructor ends at its return
                words = words[:words.index(todo.BLR) + 1]
            calls = todo.call_targets(words, d0)
            family.delete = calls[-1] if calls else None
            after = [words[i + 1] for i, w in enumerate(words[:-1])
                     if (w & 0xFC000003) == 0x48000001]
            family.delete_stub = bool(after) and after[-1] == LD_R2
            if family.delete is not None:
                family.delete_target = stub_target(mem, family.delete) or family.delete
        if "D1" in dtors and dtors["D1"].calls:
            family.base_call = dtors["D1"].calls[0]
        elif "D0" in dtors and len(dtors["D0"].calls) == 2:
            family.base_call = dtors["D0"].calls[0]
        families[vt] = family
    stored = collections.Counter()
    for vt, family in families.items():
        for s in family.stores:
            if s != vt:
                stored[s] += 1
    roots = {f.stores[0] for f in families.values() if len(f.stores) == 1}
    for family in families.values():
        if len(family.stores) == 2:
            p, q = family.stores
            derives = (p in families and q in families[p].stores) or (q in roots and p not in roots)
            if derives:        # p derives from q: q is the root
                family.stores.reverse()
                family.slots.reverse()
    targets = collections.Counter(f.delete_target for f in families.values()
                                  if f.delete_target is not None)
    operator_delete = targets.most_common(1)[0][0] if targets else None
    starts = sorted(set(found) | set(stored))
    by_d1 = {d1: vt for vt, (d1, _d0) in found.items()}
    out = {}
    for vt, family in families.items():
        reason = None
        unclaimed = [d for d in family.dtors.values() if not d.claimed]
        if any(d.address in placed for d in unclaimed):
            reason = "the package's placement table places it"
        elif stored[vt]:
            reason = "a base: other destructors store its vtable pointer"
        elif family.delete is None:
            reason = "no call to operator delete"
        elif family.delete_target != operator_delete:
            reason = "its deleting destructor calls a routine other than operator delete"
        elif any(os.path.basename(files.get(a, "")) == name(c) + ".cpp"
                 for c in family.stores if c != vt for a in found.get(c, ())):
            # classes.h would declare it with its destructor inline
            reason = "a class it derives from has a file of its own"
        elif len(family.stores) == 1 and family.stores[0] != vt and family.base_call is None:
            family.forms = ["root", "hidden", "hidden2"]
        elif len(family.stores) == 2 and vt not in family.stores and family.base_call is None:
            family.forms = list(MIDDLE)
        elif family.stores == [vt] and family.base_call is None:
            family.forms = ["own"]
        elif family.stores == [vt] and family.base_call in by_d1 and by_d1[family.base_call] != vt:
            family.base_class = by_d1[family.base_call]
            if family.base_class in families and not stored[family.base_class]:
                reason = "its base is a class this tool writes too"
            else:
                family.forms = ["call"]
        else:
            reason = "a form this tool does not draft"
        if not reason and apart(family):
            # each entry placed at its own slot (verify_bodies, the `Slots`
            # line): the order of the entries tells no form from another
            family.forms = [f for f in family.forms if f not in KEYED]
        if reason:
            skipped[reason] += 1
        else:
            out[vt] = family
    return out, skipped, starts


def apart(family: Family) -> bool:
    """Whether the TOC entries the destructors read do not follow each other."""
    slots = sorted(family.slots)
    return any(b - a != 4 for a, b in zip(slots, slots[1:]))


# ---------------------------------------------------------------- names
def name(vtable: int) -> str:
    return "class_%X" % vtable


BUILTIN = {"void": "v", "bool": "b", "char": "c", "unsigned char": "h", "short": "s",
           "unsigned short": "t", "int": "i", "unsigned int": "j", "long": "l",
           "unsigned long": "m", "float": "f", "double": "d"}


def mangle_type(text: str) -> str:
    text = " ".join(text.replace("*", " * ").split())
    if text.endswith("*"):
        inner = text[:-1].strip()
        if inner.endswith(" const"):
            return "PK" + mangle_type(inner[:-6])
        if inner.startswith("const "):
            return "PK" + mangle_type(inner[6:])
        return "P" + mangle_type(inner)
    if text in BUILTIN:
        return BUILTIN[text]
    return "%d%s" % (len(text), text)


def mangle(cls: str, member: str, params: str | None = None) -> str:
    """The mangled symbol of a member function without qualifiers; `member`
    is a name or D0, D1, D2; `params` the text between the parentheses."""
    if member in ("D0", "D1", "D2"):
        return "_ZN%d%s%sEv" % (len(cls), cls, member)
    args = [a.strip() for a in (params or "").split(",") if a.strip()]
    tail = "".join(mangle_type(a) for a in args) or "v"
    return "_ZN%d%s%d%sE%s" % (len(cls), cls, len(member), member, tail)


def vtable_symbol(cls: str) -> str:
    return "_ZTV%d%s" % (len(cls), cls)


# ---------------------------------------------------------------- the header
CLASS_LINE = re.compile(r"^class (\w+)(?: : public (\w+))? \{", re.M)
METHOD_LINE = re.compile(r"^    virtual (?!~)[^;(]*?\b(\w+)\(([^)]*)\);", re.M)


@dataclass
class Decl:
    name: str
    base: str | None
    text: str
    methods: list            # [(member, params)] in declaration order
    slots: dict = field(default_factory=dict)   # member -> its slot after the destructors


def parse_header(text: str) -> dict[str, Decl]:
    """The classes a header declares, with their methods."""
    out = {}
    matches = list(CLASS_LINE.finditer(text))
    for index, match in enumerate(matches):
        end = text.find("};", match.start())
        body = text[match.start():end + 2]
        found = [(m.group(1), m.group(2)) for m in METHOD_LINE.finditer(body)]
        out[match.group(1)] = Decl(match.group(1), match.group(2), body, found,
                                   {member: i for i, (member, _p) in enumerate(found)})
    return out


def class_text(cls: str, base: str | None, inline: bool, methods_: list, comment: str) -> str:
    lines = ["/* %s */" % comment] if comment else []
    lines.append("class %s%s {" % (cls, " : public %s" % base if base else ""))
    lines.append("public:")
    lines.append("    virtual ~%s()%s" % (cls, " {}" if inline else ";"))
    lines += ["    virtual void %s(%s);" % (m, p) for m, p in methods_]
    lines.append("};")
    return "\n".join(lines) + "\n"


def dropped_name(cls: str, k: int) -> str:
    """The k-th class above `cls` whose store is dropped: `_base`, `_base2`..."""
    return cls + "_base" + ("" if k == 1 else str(k))


def dropped_text(top: str, cls: str, count: int) -> tuple[str, str]:
    """(the declarations, the class `cls` derives from) of the classes
    between `top` and `cls` that only a file needs."""
    texts, base = [], top
    for k in range(count, 0, -1):
        here = dropped_name(cls, k)
        texts.append(class_text(here, base, True, [], ""))
        base = here
    return "\n".join(texts) + ("\n" if texts else ""), base


def method_name(mem, descriptor_address: int) -> str:
    return "method_%X" % mem.code[descriptor_address]


class Model:
    """The classes the drafts need, declared once."""

    def __init__(self, mem, starts: list[int], existing: dict[str, Decl]):
        self.mem, self.starts, self.existing = mem, starts, existing
        self.new: dict[str, Decl] = {}
        self.order: list[str] = []

    def decl(self, cls: str) -> Decl:
        return self.existing.get(cls) or self.new[cls]

    def add(self, decl: Decl) -> None:
        if decl.name not in self.existing and decl.name not in self.new:
            self.new[decl.name] = decl
            self.order.append(decl.name)

    def root(self, vt: int) -> str:
        cls = name(vt)
        ms = methods(self.mem, vt, self.starts)
        if ms:
            key = [(method_name(self.mem, ms[0]), "")]
            comment = "vtable at 0x%08X; its key function is its first method" % vt
        else:
            key = []
            comment = "vtable at 0x%08X; no virtual function but its destructors" % vt
        self.add(Decl(cls, None, class_text(cls, None, True, key, comment), key,
                      {m: 0 for m, _p in key}))
        return cls

    def dropped(self, top: str, cls: str, count: int, key: list | None = None) -> str:
        """Declare the classes between `top` and `cls` whose stores are
        dropped; returns the one `cls` derives from.  With `key`, each is
        declared with that method, an override of the root's, as its key
        function: its vtable and its destructors are then another file's."""
        base = top
        comment = "a base of %s%s, whose own store is dropped" % (
            cls, ", with a key function" if key else "")
        for k in range(count, 0, -1):
            here = dropped_name(cls, k)
            self.add(Decl(here, base, class_text(here, base, True, key or [], comment), key or []))
            base = here
        return base

    def middle(self, root_vt: int, vt: int, count: int, keyed: bool = False) -> str | None:
        """The middle class at `vt` below the root at `root_vt`, with the
        `count` classes between them whose stores are dropped, keyed or
        not (`dropped`); None when the form cannot be drafted: keyed, with
        a root that has no method to override, or with one of those
        classes declared already the other way."""
        root = self.root(root_vt)
        cls = name(vt)
        rms = self.decl(root).methods
        if keyed and not rms:
            return None
        for k in range(1, count + 1):
            known = self.existing.get(dropped_name(cls, k))
            if known is not None and bool(known.methods) != keyed:
                return None
        base = self.dropped(root, cls, count, rms[:1] if keyed else None)
        own = methods(self.mem, vt, self.starts)
        theirs = methods(self.mem, root_vt, self.starts)
        first = next((i for i, d in enumerate(own) if i >= len(theirs) or theirs[i] != d), None)
        if first is None:
            key, slots = [], {}
            comment = "vtable at 0x%08X; no method of its own" % vt
        else:
            if first == 0 and rms:
                key = [rms[0]]
            else:
                key = [(method_name(self.mem, own[first]), "")]
            slots = {key[0][0]: first}
            comment = "vtable at 0x%08X; its key function is its first own method" % vt
        self.add(Decl(cls, base, class_text(cls, base, True, key, comment), key, slots))
        return cls

    def call_base(self, vt: int) -> str:
        cls = name(vt)
        self.add(Decl(cls, None, class_text(
            cls, None, False, [],
            "vtable at 0x%08X; its destructor is not inline" % vt), []))
        return cls

    def globals(self, cls: str) -> list[tuple[str, int]]:
        """The methods the chain of `cls` declares, at their descriptors:
        each is the slot of the class's vtable, or of its root's."""
        out = []
        chain = []
        c = cls
        while c:
            chain.append(c)
            c = self.decl(c).base if (c in self.existing or c in self.new) else None
        root = chain[-1]
        root_methods = [m for m, _p in self.decl(root).methods]
        for c in chain:
            if DROPPED_CLASS.search(c) or not (c in self.existing or c in self.new):
                continue
            vt = int(c.split("_")[1], 16)
            decl = self.decl(c)
            for member, params in decl.methods:
                index = decl.slots.get(member)
                if index is None:
                    index = root_methods.index(member) if member in root_methods else 0
                out.append((mangle(c, member, params), self.mem.word(vt + 16 + 4 * index)))
        return out

    def header(self, existing_text: str) -> str:
        """The header: the existing text with the new classes before its end."""
        blocks = "\n".join(self.new[c].text for c in self.order)
        if not blocks:
            return existing_text
        marker = "\n#endif"
        at = existing_text.rfind(marker)
        return existing_text[:at].rstrip("\n") + "\n\n" + blocks + existing_text[at:]


# ---------------------------------------------------------------- the drafts
@dataclass
class Draft:
    vtable: int
    form: str
    classes: str            # the classes the file declares itself
    globals: list
    callees: list


def draft(model: Model, family: Family, form: str) -> Draft | None:
    vt = family.vtable
    cls = name(vt)
    callees = [("_ZdlPv", family.delete)]
    if form in ("root", "hidden", "hidden2"):
        root = model.root(family.stores[0])
        globals_ = [(vtable_symbol(root), family.stores[0])] + model.globals(root)
        above, base = dropped_text(root, cls, DROPPED[form])
        text = above + class_text(cls, base, False, [], "")
    elif form in MIDDLE:
        a, m = family.stores
        mid = model.middle(a, m, DROPPED[form], form in KEYED)
        if mid is None:
            return None
        globals_ = [(vtable_symbol(name(a)), a), (vtable_symbol(mid), m)] + model.globals(mid)
        text = class_text(cls, mid, False, [], "")
    elif form == "own":
        globals_ = [(vtable_symbol(cls), vt)]
        text = class_text(cls, None, False, [], "")
    elif form == "call":
        base = model.call_base(family.base_class)
        globals_ = [(vtable_symbol(cls), vt)]
        callees = [(mangle(base, "D2"), family.base_call)] + callees
        text = class_text(cls, base, False, [], "")
    else:
        raise ValueError(form)
    seen, unique = set(), []
    for g in globals_:
        if g[0] not in seen:
            seen.add(g[0])
            unique.append(g)
    return Draft(vt, form, text, unique, callees)


def claimed_dtors(family: Family) -> list[Dtor]:
    return [family.dtors[k] for k in ("D1", "D0") if k in family.dtors
            and not family.dtors[k].claimed]


def claim_lines(family: Family, d: Draft, flags: str = FLAGS) -> list[str]:
    """The fields the gate reads, without the comment's frame."""
    cls = name(family.vtable)
    out = []
    for dtor in claimed_dtors(family):
        out += ["Symbol   : `%s`, %s" % (mangle(cls, dtor.kind), KIND_TEXT[dtor.kind]),
                "Address  : 0x%08X" % dtor.address,
                "Extent   : 0x%08X .. 0x%08X (%d bytes, %d instructions)"
                % (dtor.address, dtor.address + dtor.size, dtor.size, dtor.size // 4)]
    for symbol, address in d.callees:
        out.append("Callee   : `%s`, at 0x%08X (disc)" % (symbol, address))
    out.append("TOC      : 0x%08X (disc), the base the module descriptor" % family.toc)
    out.append("           gives the functions")
    if apart(family):
        listed = body_text.slot_list(sorted(family.slots), len(" * Slots    : "), " " * 11)
        listed[0] = "Slots    : " + listed[0]
        listed[-1] += " (disc), the slots of"
        out += listed + ["           the TOC entries the destructors read"]
    else:
        out.append("Slot     : 0x%08X (disc), the TOC entr%s the destructors read"
                   % (min(family.slots), "ies" if len(family.slots) > 1 else "y"))
    for symbol, address in d.globals:
        out.append("Global   : `%s`, at 0x%08X (disc)" % (symbol, address))
    return out


def flag_lines(flags: str) -> list[str]:
    words = flags.split()
    first = " ".join(words[:4])
    return ["Flags    : " + first, "           " + " ".join(words[4:])]


def draft_file(family: Family, d: Draft, flags: str = FLAGS) -> str:
    lines = ["/*", " * Package  : not claimed"]
    lines += [" * " + line for line in claim_lines(family, d) + flag_lines(flags)]
    lines += [" */", "", '#include "%s"' % HEADER, ""]
    cls = name(family.vtable)
    return "\n".join(lines) + "\n" + d.classes + "\n%s::~%s()\n{\n}\n" % (cls, cls)


def read_existing_header(src: str) -> str:
    path = os.path.join(src, HEADER)
    if os.path.exists(path):
        with open(path, encoding="utf-8") as handle:
            return handle.read()
    return "#ifndef CLASSES_H\n#define CLASSES_H\n\n#endif\n"


def write_text(path: str, text: str) -> None:
    with open(path, "w", encoding="utf-8", newline="\n") as handle:
        handle.write(text)


def clear(folder: str) -> None:
    """Empty a folder of the files this tool writes there."""
    os.makedirs(folder, exist_ok=True)
    for entry in os.listdir(folder):
        if entry.endswith((".cpp", ".h", ".tsv")):
            os.remove(os.path.join(folder, entry))


# ---------------------------------------------------------------- steps
def load(args) -> tuple[Memory, dict[int, Family], collections.Counter, list[int]]:
    with open(args.disc, "rb") as handle:
        mem = Memory(PpuElf(handle.read(), args.disc))
    # the starts that size the functions: the catalogue's and the module
    # descriptor's, as tools/todo.py takes them
    catalogue = todo.read_catalogue(vb.CATALOGUES["disc"])
    segment = mem.elf.segment_for(catalogue[0])
    catalogue = todo.bounded_starts(catalogue, set(mem.toc), segment.vaddr,
                                    segment.vaddr + segment.filesz)
    claims, _problems = vb.read_claims(args.src)
    files = {c.disc: c.file for c in claims if c.disc is not None}
    placed = {disc for _p, (disc, _a, _r, _e) in vb.read_table(vb.TABLE).items() if disc}
    families, skipped, starts = survey(mem, catalogue, files, placed)
    if getattr(args, "complete", False):
        # a class whose own file claims one destructor: drafted with both
        for vt, family in families.items():
            for d in family.dtors.values():
                if d.claimed is not None and os.path.basename(d.claimed) == name(vt) + ".cpp":
                    d.claimed = None
    return mem, families, skipped, starts


def save_families(path: str, families: dict[int, Family], starts: list[int]) -> None:
    write_text(path, json.dumps({"starts": starts,
                                 "families": {"%X" % vt: asdict(f) for vt, f in families.items()}},
                                indent=0))


def load_families(path: str) -> tuple[dict[int, Family], list[int]]:
    with open(path, encoding="utf-8") as handle:
        data = json.load(handle)
    out = {}
    for key, f in data["families"].items():
        f["dtors"] = {k: Dtor(**v) for k, v in f["dtors"].items()}
        out[int(key, 16)] = Family(**f)
    return out, data["starts"]


def cmd_drafts(args) -> int:
    mem, families, skipped, starts = load(args)
    save_families(os.path.join(args.work, "families.json"), families, starts)
    existing_text = read_existing_header(args.src)
    counts = collections.Counter()
    for form in FORMS:
        folder = os.path.join(args.work, "drafts", form)
        clear(folder)
        model = Model(mem, starts, parse_header(existing_text))
        for vt, family in sorted(families.items()):
            if form in family.forms:
                d = draft(model, family, form)
                if d is None:
                    continue
                write_text(os.path.join(folder, name(vt) + ".cpp"), draft_file(family, d))
                counts[form] += 1
        write_text(os.path.join(folder, HEADER), model.header(existing_text))
    print("classes: %d to draft; set aside: %s" % (len(families), dict(skipped)))
    print("drafts: %s" % dict(counts))
    if not families:
        return 1
    print("gate each form: python tools/verify_bodies.py --disc-only --src %s --tsv %s"
          % (os.path.join(args.work, "drafts", "<form>"),
             os.path.join(args.work, "drafts", "<form>.tsv")))
    return 0


def read_gate(path: str) -> dict[str, dict[str, str]]:
    """file -> {disc address: result} of a gate TSV."""
    out = collections.defaultdict(dict)
    if os.path.exists(path):
        with open(path, encoding="utf-8") as handle:
            for row in csv.DictReader(handle, delimiter="\t"):
                out[row["file"]][row["disc"]] = row["disc_result"]
    return out


def matched(results: dict[str, str]) -> bool:
    return bool(results) and all(r.startswith("match") for r in results.values())


def built(results: dict[str, str]) -> bool:
    """Whether the gate had code to compare: a file that was not built
    proves nothing, for a negative control as for a claim."""
    return bool(results) and not any(r.startswith("compile/link failed") for r in results.values())


def refused(results: dict[str, str]) -> bool:
    """Whether the gate compared a negative control and refused it."""
    return built(results) and not matched(results)


def stale(tsv: str, folder: str, files: dict[str, str]) -> list[str]:
    """The files the gate's results do not speak of: the folder holds
    another text now, or one written after the results."""
    if not os.path.exists(tsv):
        return sorted(files)
    judged = os.path.getmtime(tsv)
    out = []
    for file, text in sorted(files.items()):
        path = os.path.join(folder, file)
        if not os.path.exists(path) or os.path.getmtime(path) > judged:
            out.append(file)
            continue
        with open(path, encoding="utf-8", newline="") as handle:
            if handle.read() != text:
                out.append(file)
    return out


def fill(folder: str, files: dict[str, str]) -> None:
    """Make a folder hold these files and no other of this tool's.  One
    that has its text already is left alone, with the date it has."""
    os.makedirs(folder, exist_ok=True)
    for entry in os.listdir(folder):
        if entry.endswith((".cpp", ".h")) and entry not in files:
            os.remove(os.path.join(folder, entry))
    for file, text in files.items():
        path = os.path.join(folder, file)
        if os.path.exists(path):
            with open(path, encoding="utf-8", newline="") as handle:
                if handle.read() == text:
                    continue
        write_text(path, text)


def choose(family: Family, gates: dict[str, dict]) -> tuple[str | None, dict[str, str]]:
    """The form the gate matched, and the first failure of each other form."""
    file = name(family.vtable) + ".cpp"
    chosen, others = None, {}
    for form in family.forms:
        results = gates.get(form, {}).get(file, {})
        if matched(results) and chosen is None:
            chosen = form
        elif matched(results):
            others[form] = "match"
        else:
            failing = [r for r in results.values() if not r.startswith("match")]
            others[form] = failing[0] if failing else "not gated"
    return chosen, others


def controls_of(text: str) -> dict[str, str]:
    """The negative controls of one file, by folder."""
    head, sep, code = text.partition("*/")
    out = {}
    out["slot"] = re.sub(r"(\* Slot     : 0x)([0-9A-F]+)",
                         lambda m: m.group(1) + "%08X" % (int(m.group(2), 16) + 4), head) + sep + code
    listed = vb.TOC_SLOTS.search(head)
    if listed:
        # every slot moved by one entry
        moved = re.sub(r"0x([0-9A-F]+)", lambda m: "0x%08X" % (int(m.group(1), 16) + 4),
                       listed.group(1))
        out["slot"] = head[:listed.start(1)] + moved + head[listed.end(1):] + sep + code
    entries = re.sub(r"(\* Global   : `_ZTV\w+`, at 0x)([0-9A-F]+)",
                     lambda m: m.group(1) + "%08X" % (int(m.group(2), 16) + 4), head, count=1)
    if entries != head:
        out["entries"] = entries + sep + code
    moved = r"_ZdlPv" if re.search(r"\* Symbol   : `_ZN\w+D0Ev`", head) else r"_ZN\w+D2Ev"
    callee = re.sub(r"(\* Callee   : `%s`, at 0x)([0-9A-F]+)" % moved,
                    lambda m: m.group(1) + "%08X" % (int(m.group(2), 16) + 4), head)
    if callee != head:
        out["callee"] = callee + sep + code
    rename = head.replace(RENAME + " ", "").replace(" " + RENAME, "")
    if rename != head:
        out["rename"] = rename + sep + code
    return out


def picks_and_model(args):
    mem_path = args.disc
    with open(mem_path, "rb") as handle:
        mem = Memory(PpuElf(handle.read(), mem_path))
    families, starts = load_families(os.path.join(args.work, "families.json"))
    gates = {form: read_gate(os.path.join(args.work, "drafts", form + ".tsv")) for form in FORMS}
    picks = {}
    for vt, family in sorted(families.items()):
        form, others = choose(family, gates)
        if form:
            picks[vt] = (form, others)
    # one declaration per middle class: keep the form most of its classes take
    votes = collections.defaultdict(collections.Counter)
    for vt, (form, _o) in picks.items():
        if form in MIDDLE:
            votes[families[vt].stores[1]][form] += 1
    for vt in list(picks):
        form = picks[vt][0]
        if form in MIDDLE:
            best = votes[families[vt].stores[1]].most_common(1)[0][0]
            if form != best:
                del picks[vt]
    existing_text = read_existing_header(args.src)
    model = Model(mem, starts, parse_header(existing_text))
    drafts = {vt: draft(model, families[vt], form) for vt, (form, _o) in sorted(picks.items())}
    return mem, families, picks, model, drafts, existing_text


def cmd_pick(args) -> int:
    _mem, families, picks, model, drafts, existing_text = picks_and_model(args)
    if not picks:
        print("the gate matched none of the drafts")
        return 1
    folder = os.path.join(args.work, "chosen")
    clear(folder)
    counts = collections.Counter()
    for c in CONTROLS:
        clear(os.path.join(args.work, "controls", c))
    for vt, d in drafts.items():
        text = draft_file(families[vt], d)
        write_text(os.path.join(folder, name(vt) + ".cpp"), text)
        for c, control in controls_of(text).items():
            write_text(os.path.join(args.work, "controls", c, name(vt) + ".cpp"), control)
            counts[c] += 1
    header = model.header(existing_text)
    for f in [folder] + [os.path.join(args.work, "controls", c) for c in CONTROLS]:
        write_text(os.path.join(f, HEADER), header)
    write_text(os.path.join(args.work, "picks.json"),
               json.dumps({"%X" % vt: p for vt, p in picks.items()}, indent=0))
    print("chosen: %d classes, %s" % (len(picks), dict(collections.Counter(p[0] for p in picks.values()))))
    print("controls: %s" % dict(counts))
    return 0


# ---------------------------------------------------------------- the text
def wrap(text: str, first: str = " * ", rest: str = " * ", width: int = 74) -> list[str]:
    """The text in lines of at most `width` characters; the two spaces
    after a sentence, and the spaces that align a field, are kept."""
    out, line, fresh, pending = [], first, True, ""
    for token in text.split(" "):
        if token == "":
            pending += " "
            continue
        sep = "" if fresh else " " + pending
        if not fresh and len(line) + len(sep) + len(token) > width:
            out.append(line)
            line, sep = rest, ""
        line += sep + token
        fresh, pending = False, ""
    out.append(line)
    return out


def para(text: str) -> list[str]:
    return wrap(text) + [" *"]


def bullet(text: str) -> list[str]:
    return wrap(text, " * * ", " *   ")


def gate_line(result: str) -> str:
    """The gate's line, folded under 80 columns."""
    out, line = [], ""
    for word in ("disc: " + result).split(" "):
        if line and len(line) + 1 + len(word) > 79:
            out.append(line)
            line = " *       " + word
        else:
            line = (line + " " + word) if line else " *     " + word
    return "\n".join(out + [line])


def describe(mem, family: Family, form: str, model: Model) -> str:
    vt = family.vtable
    if form in ("root", "hidden", "hidden2"):
        return ("the destructor of the complete object stores the vtable pointer of the class's "
                "root, `%s`, and the deleting destructor does the same and frees the object"
                % name(family.stores[0]))
    if form in MIDDLE:
        return ("the destructor of the complete object stores two vtable pointers, its base's, "
                "`%s`, and the root's, `%s`; the deleting destructor does the same and frees "
                "the object" % (name(family.stores[1]), name(family.stores[0])))
    if form == "own":
        return ("the destructor of the complete object stores the class's own vtable pointer, "
                "and the deleting destructor does the same and frees the object")
    return ("the destructor of the complete object stores the class's own vtable pointer and "
            "calls its base's destructor, and the deleting destructor does the same and frees "
            "the object")


def failure_text(failure: str) -> str:
    """A gate failure, said in a clause."""
    if failure.startswith("difference"):
        return "the draft does not match (%s)" % failure.split(" (")[0]
    if failure.startswith("size"):
        return "the draft does not match (%s)" % failure
    if "overlaps" in failure:
        return ("the draft's code does not fit its extent: its sections overlap at the link")
    if "undefined reference" in failure:
        return "the draft does not link: it names a symbol the link does not place"
    return "the draft does not compile or link"


def names(cls: str, count: int) -> str:
    out = ["`%s`" % dropped_name(cls, k) for k in range(count, 0, -1)]
    return out[0] if len(out) == 1 else ", ".join(out[:-1]) + " and " + out[-1]


def form_text(family: Family, form: str, others: dict[str, str]) -> list[str]:
    cls = name(family.vtable)
    count = DROPPED.get(form, 0)
    measured, too = [], []
    for other, failure in sorted(others.items(), key=lambda kv: FORMS.index(kv[0])):
        if other in DROPPED and failure != "not gated":
            n = DROPPED[other]
            between = ("between them" if len(family.stores) == 1 else
                       "between `%s` and the root" % name(family.stores[1]))
            what = ("with the class directly below the root" if n == 0 else
                    "with one class %s" % between if n == 1 else
                    "with %s classes %s" % (NUMBERS[n], between))
            if other in MIDDLE:
                what += (", declared with a key function" if other in KEYED else
                         ", declared without a key function")
            if failure == "match":
                too.append(what)
            else:
                measured.append("%s, %s" % (what, failure_text(failure)))
    tail = ("  The form is measured: " + "; ".join(measured) + ".") if measured else ""
    if too:
        tail += ("  The draft %s matches too: the code does not tell the forms apart, and the "
                 "file takes the one with fewer classes." % " and ".join(too))
    if form == "root":
        return para("The class derives from `%s`, whose destructor is inline: the class's own "
                    "store of its vtable pointer comes first and the compiler drops it, so the "
                    "root's is the store that is left.%s" % (name(family.stores[0]), tail))
    if form in ("hidden", "hidden2"):
        return para("The class derives from `%s` through %s of its own, %s, whose destructor%s "
                    "inline too.  Nothing else shows %s: %s dropped like the class's own, and "
                    "no code reads %s." % (
                        name(family.stores[0]), "a class" if count == 1 else "%s classes" % NUMBERS[count],
                        names(cls, count), " is" if count == 1 else "s are",
                        "that class" if count == 1 else "those classes",
                        "its store is" if count == 1 else "their stores are",
                        "its vtable" if count == 1 else "their vtables") + tail)
    if form in MIDDLE:
        a, m = name(family.stores[0]), name(family.stores[1])
        return para("The class derives from `%s`, and `%s` from `%s` through %s whose store%s "
                    "dropped, %s.  The destructor stores `%s`'s pointer through the object "
                    "pointer and the root's through a copy of it the compiler zero-extends "
                    "(`clrldi`), so neither store is dropped.%s"
                    % (m, m, a, "a class" if count == 1 else "%s classes" % NUMBERS[count],
                       " is" if count == 1 else "s are", names(m, count), m, tail))
    if form == "own":
        return para("The class is a root: no base's destructor stores a vtable pointer after "
                    "its own, so its own store is the one that is left.")
    base = name(family.base_class)
    return para("The class derives from `%s`, whose destructor is not inline: the destructor "
                "calls it, at 0x%08X, after storing its own vtable pointer.  The call names the "
                "destructor of the base object, `%s`, which the disc keeps under the address "
                "of the base's destructor of the complete object."
                % (base, family.base_call, mangle(base, "D2")))


def key_text(family: Family, form: str, model: Model) -> str:
    """What the declarations say of where the bases' vtables come from."""
    if form in ("own", "call"):
        return ("The vtable.  The class's destructor is its key function: the file emits the "
                "class's vtable, which the destructors store, and the gate places it at its "
                "disc address.")
    root = name(family.stores[0])
    keyed = bool(model.decl(root).methods)
    parts = []
    if keyed:
        parts.append("`%s` is declared with a key function, its first method: its vtable and "
                     "its own destructors come from the file that defines it, not from this one"
                     % root)
    else:
        parts.append("`%s` has no virtual function but its destructors, so no key function: "
                     "the file emits its vtable and its destructors too, as every file that "
                     "needs them does, and claims neither; the linker keeps one copy" % root)
    if form in KEYED:
        count = DROPPED[form]
        parts.append("%s %s declared with a key function too, an override of `%s`'s first "
                     "method: the destructors read the TOC entry of `%s`'s vtable pointer "
                     "before the root's, and the compiler writes a file's TOC entries in the "
                     "order its functions first name them; a destructor of %s emitted in the "
                     "file would name the root's first, so %s and %s destructors are another "
                     "file's" % (names(name(family.stores[1]), count),
                                 "is" if count == 1 else "are", root, name(family.stores[1]),
                                 "that class" if count == 1 else "those classes",
                                 "its vtable" if count == 1 else "their vtables",
                                 "its" if count == 1 else "their"))
    if form in MIDDLE:
        mid = name(family.stores[1])
        if model.decl(mid).methods:
            parts.append("`%s` is declared with one, its first method of its own, and its "
                         "destructors are elsewhere on the disc" % mid)
        else:
            parts.append("`%s` has no method of its own, so no key function: the file emits "
                         "its vtable and its destructors and claims neither" % mid)
    return "The bases' vtables.  " + ".  ".join(parts) + "."


def body_file(mem, family: Family, form: str, others: dict, d: Draft, model: Model,
              gate_rows: dict[str, str], rename: dict[str, str]) -> str:
    vt = family.vtable
    cls = name(vt)
    dtors = claimed_dtors(family)
    total = sum(x.size for x in dtors)
    nfun = {1: "function are", 2: "two functions are"}[len(dtors)]
    lines = ["/*", " * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)", " *"]
    lines += para("The destructors of the class whose vtable is at 0x%08X: %s."
                  % (vt, describe(mem, family, form, model)))
    lines += [" * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,",
              " *            rebuilt PPU ELF"]
    lines += wrap("Package  : not claimed.  The pairing of the two builds (docs/TARGET.md) does "
                  "not place %s, and a match in the package is not claimed"
                  % ("them" if len(dtors) > 1 else "it"), " * ", " *            ")
    lines += [" * " + line for line in claim_lines(family, d)]
    lines += [" * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),",
              " *            target ppu-lv2 - the published sources of the SDK 1.9.0",
              " *            generation"]
    lines += [" * " + line for line in flag_lines(FLAGS)]
    if apart(family):
        lines += wrap("Result   : **byte-exact on the disc**, the target.  The %d bytes of the "
                      "%s reproduced at %s, and the linked TOC entries hold what the disc's "
                      "hold at their slots."
                      % (total, nfun, "their addresses" if len(dtors) > 1 else "its address"),
                      " * ", " *            ")
    else:
        lines += wrap("Result   : **byte-exact on the disc**, the target.  The %d bytes of the "
                      "%s reproduced at %s, and the linked TOC entr%s what the disc's hold%s "
                      "at 0x%08X."
                      % (total, nfun, "their addresses" if len(dtors) > 1 else "its address",
                         "ies hold" if len(family.slots) > 1 else "y holds",
                         "" if len(family.slots) > 1 else "s", min(family.slots)),
                      " * ", " *            ")
    lines += [" *", " * The proof", " * ---------"]
    lines += para("The file is compiled once, each function in a section of its own, and "
                  "linked once with each claimed function's section at its address, the "
                  "callees and the globals at theirs, the TOC entries %s and the TOC "
                  "base at the disc's; each function is compared with the disc's bytes, and so "
                  "are the entries:" % ("at their slots" if apart(family) else "from the slot"))
    lines.append(" *     python tools/verify_bodies.py --disc-only --tsv gate.tsv %s.cpp" % cls)
    for dtor in dtors:
        lines.append(gate_line(gate_rows["0x%X" % dtor.address]))
    lines += [" *", " * What the code does", " * ------------------"]
    lines += form_text(family, form, others)
    if family.delete_stub:
        lines += para("The deleting destructor does the same, then hands the object to "
                      "`operator delete`, at 0x%08X, through the stub at 0x%08X: `operator "
                      "delete` has a TOC of its own, and `r2` is restored after the call."
                      % (family.delete_target, family.delete))
    else:
        lines += para("The deleting destructor does the same, then hands the object to "
                      "`operator delete`, at 0x%08X, in the same TOC group, so the call is "
                      "followed by a `nop`." % family.delete)
    lines += [" * The extent", " * ----------"]
    lines += para("Each start is in the module descriptor and in the class's vtable; each "
                  "extent ends at the function's return, and every byte of it is compared.")
    lines += [" * The class", " * ---------"]
    own_methods = methods(mem, vt, model.starts)
    lines += para("The class's vtable is at 0x%08X on the disc: a zero offset-to-top, a zero "
                  "type-information word, the descriptors of the destructor of the complete "
                  "object and of the deleting destructor%s.  The destructors read the vtable "
                  "pointer%s from the TOC: %s."
                  % (vt, ", then %d more" % len(own_methods) if own_methods else
                     ", and nothing after them", "s" if len(family.slots) > 1 else "",
                     "; ".join("the entry at 0x%08X holds 0x%08X, 8 bytes past the start of "
                               "`%s`'s vtable" % (s, v + 8, name(v))
                               for s, v in zip(family.slots, family.stores))))
    for kind in ("D1", "D0"):
        other = family.dtors.get(kind)
        if other and other.claimed:
            lines += para("%s is claimed by `%s`, written before this class was: the file "
                          "emits its own copy, which is not claimed here."
                          % (KIND_TEXT[kind][0].upper() + KIND_TEXT[kind][1:],
                             other.claimed.replace("\\", "/")))
    for kind, (address, span) in sorted(family.unread.items(), reverse=True):
        what = KIND_TEXT[kind][0].upper() + KIND_TEXT[kind][1:]
        if span is None:
            why = "the catalogue does not list its start"
        elif span > 4 * MAX_WORDS:
            why = ("the next start the catalogue lists is 0x%08X, %d instructions on, and the "
                   "tool reads a destructor of at most %d" % (address + span, span // 4, MAX_WORDS))
        else:
            why = "its code is not the form the tool reads"
        lines += para("%s, at 0x%08X, is not claimed: %s." % (what, address, why))
    lines += [" * What is still a hypothesis", " * --------------------------"]
    renamed = [r for r in rename.values() if not r.startswith("match")]
    if renamed:
        flag = ("`-frename-registers` is measured: without it the comparison fails (%s)."
                % renamed[0].split(" (")[0])
    else:
        flag = "`-frename-registers` is the flag of the deleting destructors of the other files."
    lines += bullet("The flags.  %s  `-fno-rtti` is the vtables': their type-information words "
                    "are zero.  `-fno-exceptions` keeps the file from naming the exception "
                    "runtime, which the link does not place; it is not measured on the code.  "
                    "`-ffunction-sections` places each function; it changes no instruction." % flag)
    lines += bullet("The names.  `%s` and the other classes are named after the addresses of "
                    "their vtables on the disc; a name ending in `_base` or `_base2` stands for a class only "
                    "the code's form shows; `method_` and an address names the method whose code "
                    "is there.  They are aliases, and the symbols the gate places are their "
                    "mangled forms." % cls)
    lines += bullet("The declarations.  The destructors touch no field, so the classes' layouts "
                    "are unknown beyond the vtable pointer.  The methods the classes declare give "
                    "them their key functions; a prototype is `void ()` unless a file shows the "
                    "code's (classes.h).  The class's other methods are not declared, and the "
                    "vtable the file emits, which holds only what the declarations give, is not "
                    "compared.")
    lines += bullet(key_text(family, form, model))
    if apart(family):
        lines += bullet("The file.  The TOC entries the destructors read do not follow each "
                        "other: the compiler writes a file's entries in the order of their "
                        "first use, and other functions of the game's file read first the "
                        "entries that lie between them.  They are not written here; the gate "
                        "places each entry at the slot whose entry holds the same value on the "
                        "disc.")
    lines += bullet("The other destructor.  The compiler also emits the destructor of the base "
                    "object, the same code as the complete object's under another symbol; the "
                    "disc keeps one copy, and only the complete object's is claimed.")
    lines += [" *", " * Reopening condition", " * -------------------"]
    lines += wrap("The source is a match; it is promoted.  If the build's compiler or its flags "
                  "ever change, the comparison has to be run again before the bodies are "
                  "counted.")
    lines += [" */", "", '#include "%s"' % HEADER, ""]
    return "\n".join(lines) + "\n" + d.classes + "\n%s::~%s()\n{\n}\n" % (cls, cls)


def cmd_write(args) -> int:
    mem, families, picks, model, drafts, existing_text = picks_and_model(args)
    gate = read_gate(os.path.join(args.work, "chosen.tsv"))
    controls = {c: read_gate(os.path.join(args.work, "controls", c + ".tsv")) for c in CONTROLS}
    problems = []
    files = []
    for vt, d in drafts.items():
        file = name(vt) + ".cpp"
        if not matched(gate.get(file, {})):
            problems.append("%s: the gate did not match it in chosen/" % file)
            continue
        text = draft_file(families[vt], d)
        for c in controls_of(text):
            results = controls[c].get(file, {})
            if c in REQUIRED and not refused(results):
                problems.append("%s: the control %s did not fail" % (file, c))
        files.append((vt, d))
    if problems:
        print("\n".join(problems[:20]), file=sys.stderr)
        print("%d problem(s); nothing written" % len(problems), file=sys.stderr)
        return 2
    mine_path = os.path.join(args.work, "written.json")
    mine = set()
    if os.path.exists(mine_path):
        with open(mine_path, encoding="utf-8") as handle:
            mine = set(json.load(handle))
    def own(vt) -> bool:
        """A file this tool wrote for the class, which `--complete` rewrites."""
        with open(os.path.join(args.src, name(vt) + ".cpp"), encoding="utf-8") as handle:
            text = re.sub(r"\s*\n \* ", " ", handle.read())
        return "The destructors of the class whose vtable is at 0x%08X" % vt in text
    taken = [name(vt) for vt, _d in files
             if os.path.exists(os.path.join(args.src, name(vt) + ".cpp")) and name(vt) not in mine
             and not (args.complete and own(vt))]
    if taken:
        print("error: %d files exist in %s, and this tool did not write them: %s"
              % (len(taken), args.src, ", ".join(taken[:5])), file=sys.stderr)
        return 2
    rows = []
    for vt, d in files:
        family = families[vt]
        form, others = picks[vt]
        file = name(vt) + ".cpp"
        text = body_file(mem, family, form, others, d, model, gate[file],
                         controls["rename"].get(file, {}))
        if args.dry:
            print(text)
            return 0
        write_text(os.path.join(args.src, file), text)
        dtors = claimed_dtors(family)
        rows.append("| [`text/%s`](text/%s) | %s of a class (C++) | %s | - | %d | "
                    "**byte-exact on the disc** |"
                    % (file, file, "the destructors" if len(dtors) > 1 else "a destructor",
                       ", ".join("`0x%X`" % x.address for x in dtors),
                       sum(x.size for x in dtors)))
    write_text(os.path.join(args.src, HEADER), model.header(existing_text))
    write_text(mine_path, json.dumps(sorted(mine | {name(vt) for vt, _d in files}), indent=0))
    write_text(os.path.join(args.work, "rows.md"), "\n".join(rows) + "\n")
    print("%d written, %d functions; the rows of src/README.md are in %s"
          % (len(files), sum(len(claimed_dtors(families[vt])) for vt, _d in files),
             os.path.join(args.work, "rows.md")))
    return 0


# ---------------------------------------------------------------- main
def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    common = argparse.ArgumentParser(add_help=False)
    common.add_argument("--work", default=DEFAULT_WORK, help="the work directory")
    common.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    common.add_argument("--src", default=vb.SRC, help="the directory of the accepted sources")
    common.add_argument("--complete", action="store_true",
                        help="draft again, and rewrite, the classes whose file claims one destructor")
    steps = parser.add_subparsers(dest="step", required=True)
    steps.add_parser("drafts", parents=[common], help="find the classes, write the drafts")
    steps.add_parser("pick", parents=[common], help="keep the matched forms, write the controls")
    write = steps.add_parser("write", parents=[common], help="write the files of src/text")
    write.add_argument("--dry", action="store_true", help="print one file, write nothing")
    args = parser.parse_args(argv)
    os.makedirs(args.work, exist_ok=True)
    return {"drafts": cmd_drafts, "pick": cmd_pick, "write": cmd_write}[args.step](args)


if __name__ == "__main__":
    sys.exit(main())
