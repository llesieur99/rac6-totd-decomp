"""Tests for tools/class_bodies.py, the chain that writes the destructors
of C++ classes.

Every word here is written for the test: a small memory with vtables,
descriptors and generic PowerPC code, no byte of the game.  Neither the
compiler nor the retail executable is needed: what is tested is how the
destructors and their classes are found, how the forms of hierarchy are
drafted and declared once, how the gate reads the claims, and how the
negative controls are made.
"""

import os
import struct
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import class_bodies as cb  # noqa: E402
import verify_bodies as vb  # noqa: E402

BLR = 0x4E800020
NOP = 0x60000000
LD_R2 = 0xE8410028
STD_R2 = 0xF8410028
TOC = 0x90000
OPD = 0x80000                      # the module descriptor: (function, TOC) pairs


def lwz(rt, slot):
    return (32 << 26) | (rt << 21) | (2 << 16) | ((slot - TOC) & 0xFFFF)


def stw(rs, ra):
    return (36 << 26) | (rs << 21) | (ra << 16)


def bl(at, target):
    return 0x48000001 | ((target - at) & 0x03FFFFFC)


class FakeMemory:
    """Words at addresses, functions behind descriptors."""

    def __init__(self):
        self.words = {}
        self.code, self.toc = {}, {}
        self.data = set()

    def function(self, address, words):
        """A function and its descriptor; returns the descriptor's address."""
        descriptor = OPD + 8 * len(self.code)
        self.code[descriptor] = address
        self.toc[address] = TOC
        for i, w in enumerate(words):
            self.words[address + 4 * i] = w
        return descriptor

    def put(self, address, *values, data=True):
        for i, v in enumerate(values):
            self.words[address + 4 * i] = v
            if data:
                self.data.add(address + 4 * i)

    def word(self, address):
        return self.words.get(address, 0)

    def read(self, address, size):
        return b"".join(struct.pack(">I", self.word(address + i)) for i in range(0, size, 4))

    def data_words(self):
        for address in sorted(self.data):
            yield address, self.words[address]


def d1(at, slot):
    return [lwz(11, slot), stw(11, 3), BLR]


def d0(at, slot, delete, stub=True):
    return [0x7C691B78, lwz(4, slot), 0xF821FF91, 0x7CA802A6, 0x78630020, 0xF8A10080,
            stw(4, 9), bl(at + 28, delete), LD_R2 if stub else NOP, 0xE8010080,
            0x38210070, 0x7C0803A6, BLR]


def world():
    """A root with one method, a leaf whose destructors store the root's
    vtable pointer, and a middle class with a leaf below it."""
    mem = FakeMemory()
    delete = 0x10000                # a stub into operator delete's TOC group, at 0x15000
    mem.function(delete, [STD_R2, 0x3C420001, 0x3842FF00,
                          0x48000000 | ((0x15000 - 0x1000C) & 0x03FFFFFC)])
    mem.function(0x15000, [BLR])
    method = mem.function(0x10100, [BLR])
    root_d1 = mem.function(0x10200, d1(0x10200, TOC + 0x10))
    root_d0 = mem.function(0x10300, d0(0x10300, TOC + 0x10, delete))
    # the root's vtable at 0xA0000: two zero words, its destructors, a method
    mem.put(0xA0000, 0, 0, root_d1, root_d0, method)
    mem.put(TOC + 0x10, 0xA0008, data=False)
    # a leaf, vtable at 0xA0100, which stores the root's vtable pointer
    leaf_d1 = mem.function(0x11000, d1(0x11000, TOC + 0x10))
    leaf_d0 = mem.function(0x11010, d0(0x11010, TOC + 0x10, delete))
    mem.put(0xA0100, 0, 0, leaf_d1, leaf_d0)
    # a middle class, vtable at 0xA0200, its own method; a leaf below it
    middle_method = mem.function(0x12100, [BLR])
    middle_d1 = mem.function(0x12000, d1(0x12000, TOC + 0x10))
    middle_d0 = mem.function(0x12010, d0(0x12010, TOC + 0x10, delete))
    mem.put(0xA0200, 0, 0, middle_d1, middle_d0, middle_method)
    mem.put(TOC + 0x20, 0xA0008, 0xA0208, data=False)
    pair_d1 = mem.function(0x13000, [0x786A0020, lwz(8, TOC + 0x20), lwz(9, TOC + 0x24),
                                     stw(9, 3), stw(8, 10), BLR])
    pair_d0 = mem.function(0x13020, [0x7C691B78, lwz(7, TOC + 0x20), lwz(10, TOC + 0x24),
                                     0xF821FF91, 0x7C8802A6, stw(10, 9), stw(7, 11),
                                     bl(0x1303C, delete), LD_R2, 0xE8010080, 0x38210070,
                                     0x7C0803A6, BLR])
    mem.put(0xA0300, 0, 0, pair_d1, pair_d0)
    catalogue = [delete, 0x10100, 0x10200, 0x10300, 0x11000, 0x11010, 0x12000, 0x12010,
                 0x12100, 0x13000, 0x13020, 0x14000, 0x15000, 0x15100]
    return mem, catalogue


class NamesTest(unittest.TestCase):
    def test_mangle(self):
        self.assertEqual(cb.mangle("class_841830", "D1"), "_ZN12class_841830D1Ev")
        self.assertEqual(cb.mangle("class_8562F0", "method_61B6D0", "int, source *"),
                         "_ZN12class_8562F013method_61B6D0EiP6source")
        self.assertEqual(cb.mangle("class_A0000", "method_10100", ""),
                         "_ZN11class_A000012method_10100Ev")
        self.assertEqual(cb.mangle_type("const char *"), "PKc")
        self.assertEqual(cb.vtable_symbol("class_8562F0"), "_ZTV12class_8562F0")

    def test_stub_target(self):
        mem, _catalogue = world()
        self.assertEqual(cb.stub_target(mem, 0x10000), 0x15000)
        self.assertIsNone(cb.stub_target(mem, 0x15000))

    def test_toc_loads(self):
        self.assertEqual(cb.toc_loads([lwz(9, TOC - 4), stw(9, 3), BLR], TOC), [TOC - 4])
        # a store through r2 is not a destructor's
        self.assertIsNone(cb.toc_loads([stw(9, 2), BLR], TOC))


class SurveyTest(unittest.TestCase):
    def setUp(self):
        self.mem, self.catalogue = world()
        self.families, self.skipped, self.starts = cb.survey(self.mem, self.catalogue, {}, set())

    def test_forms(self):
        leaf = self.families[0xA0100]
        self.assertEqual(leaf.forms, ["root", "hidden", "hidden2"])
        self.assertEqual(leaf.stores, [0xA0000])
        self.assertEqual(leaf.delete, 0x10000)
        self.assertTrue(leaf.delete_stub)
        self.assertEqual(sorted(leaf.dtors), ["D0", "D1"])
        self.assertEqual(leaf.dtors["D1"].size, 12)
        pair = self.families[0xA0300]
        self.assertEqual(pair.forms, ["middle", "middle2", "middle_keyed", "middle2_keyed"])
        self.assertEqual(pair.stores, [0xA0000, 0xA0200])
        self.assertEqual(pair.slots, [TOC + 0x20, TOC + 0x24])

    def test_bases_are_set_aside(self):
        # the root and the middle class are stored by other destructors
        self.assertNotIn(0xA0000, self.families)
        self.assertNotIn(0xA0200, self.families)
        self.assertEqual(self.skipped["a base: other destructors store its vtable pointer"], 2)

    def test_claimed_and_placed(self):
        families, _s, _st = cb.survey(self.mem, self.catalogue,
                                      {0x11000: "a.c", 0x11010: "a.c"}, set())
        self.assertNotIn(0xA0100, families)
        families, skipped, _st = cb.survey(self.mem, self.catalogue, {}, {0x11000})
        self.assertNotIn(0xA0100, families)
        self.assertEqual(skipped["the package's placement table places it"], 1)

    def test_a_class_below_one_with_a_file_of_its_own(self):
        # the middle class's file defines its destructor: classes.h cannot
        # declare it inline for the class below it; a C file that claims
        # the root's destructor declares no class
        families, skipped, _st = cb.survey(self.mem, self.catalogue,
                                           {0x12000: "text/class_A0200.cpp",
                                            0x10200: "text/sub_10200.c"}, set())
        self.assertNotIn(0xA0300, families)
        self.assertIn(0xA0100, families)
        self.assertEqual(skipped["a class it derives from has a file of its own"], 1)

    def test_another_routine_than_operator_delete(self):
        mem, catalogue = world()
        other = mem.function(0x14000, d1(0x14000, TOC + 0x10))
        other_d0 = mem.function(0x14010, d0(0x14010, TOC + 0x10, 0x15100))
        mem.function(0x15100, [BLR])
        mem.put(0xA0400, 0, 0, other, other_d0)
        catalogue = sorted(set(catalogue) | {0x14010, 0x14100})
        families, skipped, _st = cb.survey(mem, catalogue, {}, set())
        self.assertEqual(families[0xA0100].delete_target, 0x15000)
        self.assertNotIn(0xA0400, families)
        self.assertEqual(skipped["its deleting destructor calls a routine other than "
                                 "operator delete"], 1)

    def test_a_destructor_the_catalogue_does_not_bound(self):
        mem, catalogue = world()
        # code the catalogue does not start follows the deleting destructor
        mem.put(0x11044, *([0x38600000] * 30 + [BLR]), data=False)
        families, _s, _st = cb.survey(mem, catalogue, {}, set())
        leaf = families[0xA0100]
        self.assertEqual(sorted(leaf.dtors), ["D1"])
        self.assertEqual(leaf.unread["D0"][0], 0x11010)
        self.assertEqual(leaf.delete_target, 0x15000)

    def test_entries_that_do_not_follow(self):
        self.mem.put(TOC + 0x30, 0xA0208, data=False)
        self.mem.words[0x13008] = lwz(9, TOC + 0x30)
        families, _skipped, starts = cb.survey(self.mem, self.catalogue, {}, set())
        family = families[0xA0300]
        self.assertTrue(cb.apart(family))
        # the order of the entries tells no keyed form from the others
        self.assertFalse(set(family.forms) & set(cb.KEYED))
        text = cb.draft_file(family, cb.draft(cb.Model(self.mem, starts, {}), family,
                                              family.forms[0]))
        claims = vb.parse_claims("class_A0300.cpp", text)
        self.assertEqual(claims[0].slots["disc"], sorted(family.slots))
        self.assertTrue(all(len(x) <= 79 for x in text.splitlines()))
        # the slot control moves every slot by one entry
        moved = vb.parse_claims("class_A0300.cpp", cb.controls_of(text)["slot"])
        self.assertEqual(moved[0].slots["disc"], [x + 4 for x in sorted(family.slots)])

    def test_methods(self):
        self.assertEqual(cb.methods(self.mem, 0xA0000, self.starts), [self.mem.words[0xA0010]])
        self.assertEqual(cb.methods(self.mem, 0xA0100, self.starts), [])


EXISTING = """/* header */
#ifndef CLASSES_H
#define CLASSES_H

struct source {
    char pad[64];
    int value;
};

class class_A0000 {
public:
    virtual ~class_A0000() {}
    virtual void method_10100(int, source *);
};

#endif
"""


class DraftTest(unittest.TestCase):
    def setUp(self):
        self.mem, catalogue = world()
        self.families, _s, self.starts = cb.survey(self.mem, catalogue, {}, set())

    def model(self, text="#ifndef CLASSES_H\n#define CLASSES_H\n\n#endif\n"):
        return cb.Model(self.mem, self.starts, cb.parse_header(text))

    def test_root_is_declared_once_with_its_key_function(self):
        model = self.model()
        a = cb.draft(model, self.families[0xA0100], "root")
        b = cb.draft(model, self.families[0xA0100], "hidden")
        self.assertEqual(model.order, ["class_A0000"])
        self.assertIn("virtual void method_10100();", model.new["class_A0000"].text)
        self.assertIn(("_ZTV11class_A0000", 0xA0000), a.globals)
        self.assertIn(("_ZN11class_A000012method_10100Ev", self.mem.words[0xA0010]), a.globals)
        self.assertIn("class class_A0100 : public class_A0000 {", a.classes)
        self.assertIn("class class_A0100_base : public class_A0000 {", b.classes)
        self.assertIn("    virtual ~class_A0100_base() {}", b.classes)
        header = model.header("#ifndef CLASSES_H\n#define CLASSES_H\n\n#endif\n")
        self.assertTrue(header.rstrip().endswith("#endif"))
        self.assertEqual(header.count("class class_A0000 {"), 1)

    def test_a_middle_class_overrides_the_root_s_first_method(self):
        model = self.model(EXISTING)
        d = cb.draft(model, self.families[0xA0300], "middle")
        self.assertNotIn("class_A0000", model.new)          # declared already
        middle = model.new["class_A0200"].text
        self.assertIn("class class_A0200 : public class_A0200_base {", middle)
        self.assertIn("virtual void method_10100(int, source *);", middle)
        self.assertIn(("_ZN11class_A020012method_10100EiP6source", self.mem.words[0xA0210]),
                      d.globals)
        self.assertIn(("_ZTV11class_A0200", 0xA0200), d.globals)
        model = self.model(EXISTING)
        cb.draft(model, self.families[0xA0300], "middle2")
        self.assertIn("class class_A0200_base2 : public class_A0000 {",
                      model.new["class_A0200_base2"].text)
        self.assertIn("class class_A0200_base : public class_A0200_base2 {",
                      model.new["class_A0200_base"].text)

    def test_the_dropped_classes_keyed(self):
        # declared with a key function, an override of the root's first
        # method, the classes between emit neither their vtables nor their
        # destructors in the file, and are given no global
        model = self.model(EXISTING)
        d = cb.draft(model, self.families[0xA0300], "middle2_keyed")
        for cls in ("class_A0200_base2", "class_A0200_base"):
            text = model.new[cls].text
            self.assertIn("    virtual ~%s() {}" % cls, text)
            self.assertIn("    virtual void method_10100(int, source *);", text)
            self.assertIn("with a key function, whose own store is dropped", text)
        self.assertFalse([g for g in d.globals if "_base" in g[0]])
        # declared already without one: the keyed form is not drafted
        existing = EXISTING.replace("#endif", "class class_A0200_base : public class_A0000 {\n"
                                    "public:\n    virtual ~class_A0200_base() {}\n};\n\n#endif")
        self.assertIsNone(cb.draft(self.model(existing), self.families[0xA0300], "middle_keyed"))

    def test_the_root_is_first_whatever_the_load_order(self):
        mem, catalogue = world()
        # the pair's destructors load the middle class's entry first
        mem.put(TOC + 0x20, 0xA0208, 0xA0008, data=False)
        families, _s, _st = cb.survey(mem, catalogue, {}, set())
        self.assertEqual(families[0xA0300].stores, [0xA0000, 0xA0200])
        self.assertEqual(families[0xA0300].slots, [TOC + 0x24, TOC + 0x20])

    def test_two_dropped_classes(self):
        d = cb.draft(self.model(), self.families[0xA0100], "hidden2")
        self.assertIn("class class_A0100_base2 : public class_A0000 {", d.classes)
        self.assertIn("class class_A0100_base : public class_A0100_base2 {", d.classes)
        self.assertIn("class class_A0100 : public class_A0100_base {", d.classes)

    def test_the_gate_reads_the_claim(self):
        family = self.families[0xA0100]
        text = cb.draft_file(family, cb.draft(self.model(), family, "hidden"))
        claims = vb.parse_claims("class_A0100.cpp", text)
        self.assertEqual([c.symbol for c in claims], ["_ZN11class_A0100D1Ev", "_ZN11class_A0100D0Ev"])
        self.assertEqual([c.disc for c in claims], [0x11000, 0x11010])
        self.assertIn("-ffunction-sections", claims[0].flags)
        self.assertEqual(claims[0].slot["disc"], TOC + 0x10)
        self.assertIn('#include "classes.h"', text)
        self.assertTrue(text.rstrip().endswith("class_A0100::~class_A0100()\n{\n}"))

    def test_a_claimed_destructor_is_left_out(self):
        mem, catalogue = world()
        families, _s, starts = cb.survey(mem, catalogue, {0x11000: "text/sub_11000.c"}, set())
        family = families[0xA0100]
        text = cb.draft_file(family, cb.draft(cb.Model(mem, starts, {}), family, "root"))
        self.assertEqual([c.disc for c in vb.parse_claims("x.cpp", text)], [0x11010])


class PickTest(unittest.TestCase):
    def test_choose(self):
        family = cb.Family(0xA0100, forms=["root", "hidden", "hidden2"])
        gates = {"root": {"class_A0100.cpp": {"0x11000": "difference at 0x11003 (+3 bytes in)",
                                              "0x11010": "match: 52 bytes"}},
                 "hidden": {"class_A0100.cpp": {"0x11000": "match: 12 bytes",
                                                "0x11010": "match: 52 bytes"}}}
        form, others = cb.choose(family, gates)
        self.assertEqual(form, "hidden")
        self.assertEqual(others, {"root": "difference at 0x11003 (+3 bytes in)",
                                  "hidden2": "not gated"})

    def test_controls(self):
        mem, catalogue = world()
        families, _s, starts = cb.survey(mem, catalogue, {}, set())
        family = families[0xA0100]
        text = cb.draft_file(family, cb.draft(cb.Model(mem, starts, {}), family, "root"))
        controls = cb.controls_of(text)
        self.assertEqual(sorted(controls), ["callee", "entries", "rename", "slot"])
        for folder, control in controls.items():
            claims = vb.parse_claims("class_A0100.cpp", control)
            self.assertEqual(len(claims), 2, folder)
            self.assertNotEqual(control, text)
        self.assertEqual(vb.parse_claims("c.cpp", controls["slot"])[0].slot["disc"], TOC + 0x14)
        self.assertIn("at 0x000A0004 (disc)", controls["entries"])
        self.assertIn("`_ZdlPv`, at 0x00010004", controls["callee"])
        self.assertNotIn("-frename-registers", controls["rename"].partition("*/")[0])


class GateTest(unittest.TestCase):
    """What the results of the gate prove, and of which files."""

    def test_refused(self):
        good, other = "match: 8 bytes at 0x100", "difference at 0x104 (+4 bytes in)"
        gone = "compile/link failed: no such file"
        self.assertTrue(cb.refused({"0x100": good, "0x200": other}))
        self.assertFalse(cb.refused({"0x100": good}))
        self.assertFalse(cb.refused({}))
        self.assertFalse(cb.refused({"0x100": gone}))
        self.assertFalse(cb.refused({"0x100": other, "0x200": gone}))

    def test_stale(self):
        with tempfile.TemporaryDirectory() as work:
            folder, tsv = os.path.join(work, "chosen"), os.path.join(work, "chosen.tsv")
            files = {"a.cpp": "int a;\n", "b.cpp": "int b;\n"}
            cb.fill(folder, files)
            self.assertEqual(cb.stale(tsv, folder, files), ["a.cpp", "b.cpp"])   # never judged
            cb.write_text(tsv, "file\tdisc\tdisc_result\n")
            for i, path in enumerate([os.path.join(folder, f) for f in files] + [tsv]):
                os.utime(path, (1000 + i, 1000 + i))
            self.assertEqual(cb.stale(tsv, folder, files), [])
            self.assertEqual(cb.stale(tsv, folder, dict(files, **{"b.cpp": "int c;\n"})), ["b.cpp"])
            os.utime(os.path.join(folder, "a.cpp"), (2000, 2000))   # written after the results
            self.assertEqual(cb.stale(tsv, folder, files), ["a.cpp"])

    def test_fill(self):
        with tempfile.TemporaryDirectory() as work:
            cb.fill(work, {"a.cpp": "int a;\n", "b.cpp": "int b;\n"})
            os.utime(os.path.join(work, "a.cpp"), (1000, 1000))
            cb.write_text(os.path.join(work, "notes.txt"), "kept\n")
            cb.fill(work, {"a.cpp": "int a;\n", "c.cpp": "int c;\n"})
            self.assertEqual(sorted(os.listdir(work)), ["a.cpp", "c.cpp", "notes.txt"])
            self.assertEqual(os.path.getmtime(os.path.join(work, "a.cpp")), 1000)


class TextTest(unittest.TestCase):
    def test_body_file(self):
        mem, catalogue = world()
        families, _s, starts = cb.survey(mem, catalogue, {}, set())
        family = families[0xA0100]
        model = cb.Model(mem, starts, {})
        d = cb.draft(model, family, "hidden")
        rows = {"0x11000": "match: 12 bytes at 0x11000, and its TOC entries at 0x90010",
                "0x11010": "match: 52 bytes at 0x11010, and its TOC entries at 0x90010"}
        text = cb.body_file(mem, family, "hidden",
                            {"root": "difference at 0x11003 (+3 bytes in)"}, d, model, rows,
                            {"0x11010": "difference at 0x1101F (+15 bytes in)"})
        claims = vb.parse_claims("class_A0100.cpp", text)
        self.assertEqual([c.disc for c in claims], [0x11000, 0x11010])
        flat = " ".join(" ".join(line[2:] for line in text.splitlines()).split())
        self.assertIn("**byte-exact on the disc**", text)
        self.assertIn("disc: match: 12 bytes at 0x11000", text)
        self.assertIn("with the class directly below the root, the draft does not match (difference at 0x11003", flat)
        self.assertIn("without it the comparison fails (difference at 0x1101F", flat)
        self.assertIn("`operator delete`, at 0x00015000, through the stub at 0x00010000", flat)
        head = text.partition("*/")[0]
        prose = [line for line in head.splitlines() if not line.startswith(" *     ")]
        self.assertTrue(all(len(line) <= 76 for line in prose), head)
        self.assertIn(" * Result   : **byte-exact", text)
        self.assertIn("The flags.  `-frename-registers`", text)


if __name__ == "__main__":
    unittest.main()
