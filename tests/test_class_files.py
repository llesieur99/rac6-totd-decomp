"""Tests for tools/class_files.py and tools/class_text.py, which write the
file of a C++ class: a method of its own and its two destructors.

Every word here is written for the test, no byte of the game: a small
memory with vtables and generic PowerPC code, and C files made up for it.
Neither the compiler nor the retail executable is needed: what is tested
is how the destructors say what a class is made of, how a C function
becomes a method, how the classes are declared once, and what the files
claim.
"""

import collections
import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import class_bodies as cb  # noqa: E402
import class_files as cf  # noqa: E402
import class_text  # noqa: E402
import verify_bodies as vb  # noqa: E402
from test_class_bodies import BLR, LD_R2, TOC, FakeMemory, bl, lwz, stw, world  # noqa: E402

ROOT, MIDDLE, LEAF, HOLDER = 0xA0000, 0xA0200, 0xA0300, 0xA0400
METHOD = 0x12F00

C_FILE = """/*
 * A function made up for the test
 *
 * Address  : 0x00012F00
 * Extent   : 0x00012F00 .. 0x00012F0C (12 bytes, 3 instructions)
 * Package  : not claimed
 * Callee   : `sub_15100`, at 0x00015100 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * What the code does
 * ------------------
 * It calls `sub_15100` and passes it its first
 * argument.
 *
 * The extent
 * ----------
 * Made up.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  Said again by the class's file.
 * * The types.  The widths are the code's.
 * * The name.  An alias.
 *
 * Reopening condition
 * -------------------
 * None.
 */

struct made_up {
    char *f_0;
};

extern char *sub_15100(char *, unsigned int);

void sub_12F00(struct made_up *p0, int p1)
{
    char *r0 = sub_15100(p0, p1);
    p0->f_0 = r0;
}
"""


def addi(rt, ra, d):
    return (14 << 26) | (rt << 21) | (ra << 16) | (d & 0xFFFF)


def clrldi(ra, rs):
    return (30 << 26) | (rs << 21) | (ra << 16) | 0x20


def tree_world():
    """The world of test_class_bodies, the leaf's method, and a class that
    holds an object of the root's kind at 0x10 and one of another at 0x20."""
    mem, catalogue = world()
    delete = 0x10000
    method = mem.function(METHOD, [BLR])
    mem.words[0x13038] = stw(7, 3)          # the root's pointer, into the object
    inherited = mem.word(MIDDLE + 0x10)
    mem.put(LEAF + 0x10, inherited, method)
    mem.function(0x15100, [BLR])
    # the member at 0x10, then the root's part of the object
    d1 = [addi(10, 3, 0x10), lwz(9, TOC + 0x10), stw(9, 10), stw(9, 3)] + \
        [addi(3, 3, 0x20), bl(0x16014, 0x15100), LD_R2, BLR]
    d0 = [0x7C7F1B78, addi(10, 3, 0x10), lwz(9, TOC + 0x10), stw(9, 10), stw(9, 3),
          addi(3, 31, 0x20), bl(0x16058, 0x15100), LD_R2, clrldi(3, 31), bl(0x16064, delete),
          LD_R2, BLR]
    first = mem.function(0x16000, d1)
    second = mem.function(0x16040, d0)
    own = mem.function(0x15F00, [BLR])
    mem.put(HOLDER, 0, 0, first, second, own)
    words = {}
    for vt, functions in cb.vtables(mem).items():
        for a in functions:
            body, at = [], a
            while True:
                body.append(mem.word(at))
                if body[-1] == BLR:
                    break
                at += 4
            words[a] = body
    return mem, cf.Tree(mem, words)


HEADER = """/* the shared classes */

#ifndef CLASSES_H
#define CLASSES_H

/* vtable at 0x000A0000; its key function is its first method */
class class_A0000 {
public:
    virtual ~class_A0000() {}
    virtual void method_10100();
};

#endif
"""


class EventsTest(unittest.TestCase):
    def test_stores_and_calls(self):
        mem, tree = tree_world()
        self.assertEqual(tree.events[LEAF], [("store", 0, MIDDLE), ("store", 0, ROOT)])
        self.assertEqual(tree.events[HOLDER],
                         [("store", 0x10, ROOT), ("store", 0, ROOT), ("call", 0x15100, 0x20)])

    def test_other_code(self):
        mem = FakeMemory()
        mem.function(0x100, [stw(5, 3), BLR])           # a store of something else
        self.assertIsNone(cf.events(mem, 0x100, [stw(5, 3), BLR]))
        self.assertIsNone(cf.events(mem, 0x100, [0x2C030000, BLR]))     # a compare
        self.assertIsNone(cf.events(mem, 0x999, [BLR]))     # no TOC base known


class TreeTest(unittest.TestCase):
    def test_parents(self):
        _mem, tree = tree_world()
        self.assertEqual(tree.parent[LEAF], MIDDLE)
        self.assertEqual(tree.root[LEAF], ROOT)
        self.assertEqual(tree.above(MIDDLE), ROOT)
        self.assertEqual(tree.depth(LEAF), 2)
        self.assertEqual(tree.derived, {MIDDLE, ROOT})

    def test_members(self):
        _mem, tree = tree_world()
        self.assertEqual(tree.members(HOLDER), [(0x10, "class", ROOT), (0x20, "object", 0x15100)])
        self.assertEqual(tree.members(LEAF), [])

    def test_methods(self):
        _mem, tree = tree_world()
        self.assertEqual(tree.defines(HOLDER), [0x15F00])

    def test_nested(self):
        def held(*offsets):
            return [(o, "class", ROOT) for o in offsets]
        self.assertEqual(cf.nested(held(108, 280, 452, 624)), ())
        self.assertEqual(cf.nested(held(108, 280, 452, 624, 732)), (624,))
        self.assertEqual(cf.nested(held(108)), ())


class CppTest(unittest.TestCase):
    def test_method(self):
        m = cf.Method(C_FILE, "sub_12F00")
        self.assertEqual(m.object, ("struct made_up *", "p0"))
        self.assertEqual(m.params, [("int", "p1")])
        self.assertIn("sub_15100((char *)p0, p1)", m.body)
        self.assertNotIn("extern", m.before)
        self.assertEqual(m.said(), "It calls `sub_15100` and passes it its first argument.")
        self.assertEqual(m.field("Callee"), [("sub_15100", 0x15100)])

    def test_casts(self):
        before = "extern char *f(char *);\nextern void g(unsigned int);\n"
        body = ("    struct a *r0 = f(p0);\n    g(p0);\n    r1 = 0x5E3;\n    r1 = 0;\n"
                "    ((int (*)(char *, int))p1->f_0)(p1, 2);\n}\n")
        out = cf.with_casts(before, [("char *", "p0"), ("struct b *", "p1"), ("char *", "r1")], body)
        self.assertIn("struct a *r0 = (struct a *)f(p0);", out)
        self.assertIn("g((unsigned int)p0);", out)
        self.assertIn("r1 = (char *)0x5E3;", out)
        self.assertIn("r1 = 0;", out)
        self.assertIn("->f_0)((char *)p1, 2);", out)

    def test_handed_on(self):
        before, params = cf.handed_on("extern void f(int);\n", [("int", "p0")], "    f(p0);\n")
        self.assertEqual((before, params), ("extern void f(char *);\n", [("char *", "p0")]))
        kept = cf.handed_on("extern void f(int);\n", [("int", "p0")], "    f(p0 + 1);\n")
        self.assertEqual(kept[1], [("int", "p0")])

    def test_mangle(self):
        self.assertEqual(cf.mangle("class_1", "m", ""), "_ZN7class_11mEv")
        self.assertEqual(cf.mangle("class_1", "m", "int, source *"), "_ZN7class_11mEiP6source")
        self.assertEqual(cf.mangle("class_1", "m", "char *, char *, struct s *, s *"),
                         "_ZN7class_11mEPcS0_P1sS2_")


class HeaderTest(unittest.TestCase):
    def test_true_parent(self):
        _mem, tree = tree_world()
        text = cf.declaration
        blocks = {"class_A0000": text("class_A0000", None, [("void", "method_10100", "")], "", "")}
        blocks["class_A0300_base2"] = text("class_A0300_base2", "class_A0000", [], "", "")
        blocks["class_A0300_base"] = text("class_A0300_base", "class_A0300_base2", [], "", "")
        blocks["class_A0300"] = text("class_A0300", "class_A0300_base", [("void", "method_12F00", "")],
                                     "", "")
        out, changed = cf.corrected(tree, blocks)
        self.assertEqual(changed, ["class_A0300"])
        self.assertEqual(cf.Declaration(out["class_A0300"]).base, "class_A0200")
        self.assertIn("class_A0200_base", out)
        self.assertNotIn("class_A0300_base", out)

    def test_order(self):
        _mem, tree = tree_world()
        header = cf.Header(HEADER)
        blocks = {"class_B": cf.declaration("class_B", "class_A0000", [], "", "")}
        blocks.update(header.blocks)
        text = header.text(tree, blocks)
        self.assertLess(text.index("class class_A0000 {"), text.index("class class_B :"))
        self.assertTrue(text.rstrip().endswith("#endif"))


class DraftTest(unittest.TestCase):
    def disc(self, src):
        mem, tree = tree_world()
        disc = cf.Disc.__new__(cf.Disc)
        disc.mem, disc.tree, disc.src = mem, tree, src
        cb.write_text(os.path.join(src, "sub_12F00.c"), C_FILE)
        cb.write_text(os.path.join(src, cb.HEADER), HEADER)
        claims, _problems = vb.read_claims(src)
        disc.claims = {c.disc: c for c in claims}
        disc.alone = collections.Counter(c.file for c in claims)
        disc.placed = set()
        disc.sizes = {a: 4 * len(w) for a, w in tree.words.items()}
        disc.header = cf.Header(HEADER)
        disc.blocks, disc.changed = cf.corrected(tree, disc.header.blocks)
        return disc

    def test_method_and_destructors(self):
        with tempfile.TemporaryDirectory() as src:
            disc = self.disc(src)
            self.assertEqual(disc.methods(LEAF), [METHOD])
            pick = cf.Pick(METHOD, cf.Way(rename=True).__dict__ | {"members": []})
            settled = cf.Settled(disc, {LEAF: pick})
            self.assertEqual(settled.left, {})
            text = settled.text(LEAF)
            claims = vb.parse_claims("class_A0300.cpp", text)
            self.assertEqual([c.disc for c in claims], [METHOD, 0x13000, 0x13020])
            self.assertEqual(claims[0].symbol, "_ZN11class_A030012method_12F00Ei")
            self.assertIn("void class_A0300::method_12F00(int p1)", text)
            self.assertIn("struct made_up *p0 = (struct made_up *)this;", text)
            self.assertIn('extern "C" {', text)
            # the parent, which no file declared, is in the header now
            self.assertIn("class class_A0200 : public class_A0200_base", settled.header())
            self.assertNotIn("class class_A0300 ", settled.header())
            controls = cf.controls_of(text)
            self.assertEqual(sorted(controls), ["alias", "callee", "entries", "rename", "slot"])
            self.assertNotIn("-fno-strict-aliasing", controls["alias"].partition("*/")[0])

    def test_other_prototype(self):
        # an override whose code reads an argument the class above does not declare
        with tempfile.TemporaryDirectory() as src:
            disc = self.disc(src)
            disc.tree.slots[LEAF].remove(0x12100)
            with self.assertRaises(ValueError):
                disc.draft(LEAF, METHOD, cf.Way())

    def test_text(self):
        with tempfile.TemporaryDirectory() as src:
            disc = self.disc(src)
            pick = cf.Pick(METHOD, cf.Way(rename=True).__dict__ | {"members": []})
            settled = cf.Settled(disc, {LEAF: pick})
            d = settled.drafts[LEAF]
            gate = {"0x%X" % c[1]: "match: %d bytes at 0x%X" % (c[2], c[1]) for c in d.claims}
            text = class_text.body_file(settled, LEAF, gate, {
                "rename": {"0x13020": "difference at 0x13021 (+1 bytes in)"},
                "alias": {"0x12F00": "match: 12 bytes at 0x12F00"}})
            head = text.partition("*/")[0]
            flat = " ".join(" ".join(line[2:] for line in head.splitlines()).split())
            self.assertEqual(len(vb.parse_claims("class_A0300.cpp", text)), 3)
            self.assertIn("The class derives from `class_A0200`.", flat)
            self.assertIn("It calls `sub_15100` and passes it its first argument.", flat)
            self.assertIn("The types. The widths are the code's.", flat)
            self.assertNotIn("Said again", flat)
            self.assertIn("without it the comparison fails (difference at 0x13021)", flat)
            self.assertIn("without it the functions give the same bytes", flat)
            self.assertTrue(all(len(line) <= 80 for line in head.splitlines()))

    def test_out_of_line(self):
        with tempfile.TemporaryDirectory() as src:
            disc = self.disc(src)
            d = disc.draft(HOLDER, None, cf.Way(rename=True))
            self.assertEqual([c[1] for c in d.claims], [0x16000, 0x16040])
            self.assertIn("class_A0000_member m_10;", d.block)
            self.assertIn("object_15100 m_20;", d.block)
            self.assertIn(("_ZN12object_15100D1Ev", 0x15100), d.callees)
            # others derive from the middle class: its destructor is inline
            with self.assertRaises(ValueError):
                disc.draft(MIDDLE, None, cf.Way())

    def test_a_file_below_a_class_that_changes(self):
        """A file that defines its class's destructor is written again when
        the class above it changes, though other classes derive from it."""
        with tempfile.TemporaryDirectory() as src:
            disc = self.disc(src)
            cb.write_text(os.path.join(src, "class_A0200.cpp"), "/* */\n" + """
class class_A0200 : public class_A0000 {
public:
    virtual ~class_A0200();
};

class_A0200::~class_A0200()
{
}
""")
            self.assertTrue(disc.outside(MIDDLE))
            self.assertEqual(cf.Settled(disc, {}).rewritten, [])
            disc.changed = ["class_A0000"]
            settled = cf.Settled(disc, {})
            self.assertEqual(settled.rewritten, [MIDDLE])
            self.assertEqual(len(settled.drafts[MIDDLE].claims), 2)


if __name__ == "__main__":
    unittest.main()
