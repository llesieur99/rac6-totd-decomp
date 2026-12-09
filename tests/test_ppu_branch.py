"""Tests for the lifter of functions with branches: tools/ppu_branch.py, and
what the chain does with its bodies (body_text.py, lift_bodies.py).

Every instruction here is written for the test: generic PowerPC, no byte of
the game.  Neither the compiler nor the retail executable is needed: what
is tested is how blocks are found, how paths are followed and put back
together as structured C, and which functions the lifter gives up on.
"""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import body_text  # noqa: E402
import lift_bodies  # noqa: E402
import ppu_branch  # noqa: E402

BLR = 0x4E800020
ADDRESS = 0x10000
CR7_EQ = 4 * 7 + 2
CR6_EQ = 4 * 6 + 2


class FakeTarget:
    bases = {}

    def entry(self, slot):
        raise KeyError(slot)


def bc(at, target, true, bi):
    """A conditional branch: taken when the bit `bi` is set (`true`) or
    clear."""
    return 0x40000000 | ((12 if true else 4) << 21) | (bi << 16) | ((target - at) & 0xFFFC)


def bclr(true, bi):
    """A conditional return."""
    return 0x4C000020 | ((12 if true else 4) << 21) | (bi << 16)


def program(*items):
    """(word, text) rows from (text) or (text, word builder) items; a
    builder gets the instruction's address."""
    rows = []
    for k, item in enumerate(items):
        at = ADDRESS + 4 * k
        if isinstance(item, tuple):
            text, make = item
            rows.append((make(at), text))
        else:
            rows.append((BLR if item == "blr" else 0, item))
    return rows


def codes(rows):
    fn, variants = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget())
    return fn, [code for _key, _flags, code in variants]


# a guard: one field or another, as the argument is null or not
GUARD = program("cmpwi cr7,r4,0",
                ("beq cr7,0x18", lambda at: bc(at, ADDRESS + 0x18, True, CR7_EQ)),
                "lwz r0,104(r4)",
                "stw r0,0(r3)",
                "blr",
                "nop",
                "stw r4,0(r3)",
                "blr")
# a conditional return before a store through a loaded pointer
EARLY = program("lwz r0,176(r3)",
                "cmpwi cr7,r0,0",
                "clrldi r9,r0,32",
                ("beqlr cr7", lambda at: bclr(True, CR7_EQ)),
                "stw r4,20(r9)",
                "blr")
# two conditional returns on one field: a || b
EITHER = program("lwz r0,1200(r3)",
                 "cmpwi cr7,r0,6",
                 "cmpwi cr6,r0,2",
                 ("beqlr cr7", lambda at: bclr(True, CR7_EQ)),
                 ("beqlr cr6", lambda at: bclr(True, CR6_EQ)),
                 "li r4,6",
                 "stw r4,1200(r3)",
                 "blr")
# a value the two paths disagree on, returned after they meet
CHOICE = program("cmpwi cr7,r3,0",
                 "li r3,1",
                 ("beq cr7,0x10", lambda at: bc(at, ADDRESS + 0x10, True, CR7_EQ)),
                 "li r3,2",
                 "blr")


class BlocksTest(unittest.TestCase):
    def test_has_branch(self):
        self.assertTrue(ppu_branch.has_branch(GUARD))
        self.assertTrue(ppu_branch.has_branch(EARLY))
        self.assertFalse(ppu_branch.has_branch(program("stw r4,0(r3)", "blr")))

    def test_blocks_and_post_dominators(self):
        blocks = ppu_branch.blocks(GUARD, ADDRESS)
        self.assertEqual(sorted(blocks), [ADDRESS, ADDRESS + 8, ADDRESS + 0x14, ADDRESS + 0x18])
        self.assertEqual(blocks[ADDRESS].succ, [ADDRESS + 8, ADDRESS + 0x18])
        live = ppu_branch.reachable(blocks, ADDRESS)
        self.assertNotIn(ADDRESS + 0x14, live)          # the padding after a return
        ipdom = ppu_branch.postdominators(blocks, live)
        self.assertEqual(ipdom[ADDRESS], ppu_branch.EXIT)

    def test_the_padding_of_the_section(self):
        rows = program("lwz r0,28(r3)",
                       "li r3,0",
                       "cmpwi cr7,r0,7",
                       ("beq cr7,0x18", lambda at: bc(at, ADDRESS + 0x18, True, CR7_EQ)),
                       "extsw r3,r3",
                       "blr",
                       "li r3,1",
                       "extsw r3,r3",
                       "blr")
        # a label after a return: the section is aligned on eight bytes
        self.assertEqual(ppu_branch.section_padding(rows, ADDRESS, "-O2 -falign-functions=4"), 4)
        self.assertEqual(ppu_branch.section_padding(rows, ADDRESS, "-O1 -falign-functions=4"), 0)
        # eight instructions, already a multiple of eight bytes
        self.assertEqual(ppu_branch.section_padding(GUARD, ADDRESS, "-O2"), 0)
        # a label reached by falling through too is not aligned
        self.assertEqual(ppu_branch.section_padding(CHOICE[:4] + EITHER[:5], ADDRESS, "-O2"), 0)

    def test_a_branch_backwards_is_a_loop(self):
        rows = program("addi r3,r3,1",
                       "cmpwi cr7,r3,9",
                       ("bne cr7,0x0", lambda at: bc(at, ADDRESS, False, CR7_EQ)),
                       "blr")
        self.assertEqual(codes(rows), (None, []))

    def test_a_value_that_depends_on_the_path(self):
        rows = program("cmpwi cr7,r4,0",
                       "li r0,0",
                       ("blt cr7,0xc", lambda at: bc(at, ADDRESS + 0x10, True, 4 * 7)),
                       "oris r0,r4,1",
                       "stw r0,0(r3)",
                       "blr")
        self.assertEqual(codes(rows), (None, []))


class StructureTest(unittest.TestCase):
    def test_if_else(self):
        fn, cs = codes(GUARD)
        self.assertEqual(len(fn.items), 2)
        self.assertEqual(fn.items[1][0], "if")
        self.assertTrue(any("if (p1 != 0) {" in c and "} else {" in c for c in cs))
        self.assertTrue(any("if (p1 == 0) {" in c for c in cs))

    def test_a_conditional_return_is_an_if_without_else(self):
        _fn, cs = codes(EARLY)
        first = cs[0]
        self.assertIn("if (v0 != 0) {", first)
        self.assertNotIn("else", first)
        self.assertTrue(any("return;" in c for c in cs))     # the early return form

    def test_two_tests_that_lead_to_one_side(self):
        fn, cs = codes(EITHER)
        terms = fn.items[1][1]
        self.assertEqual(len(terms), 2)
        self.assertTrue(any(" != 6 && " in c for c in cs))
        self.assertTrue(any(" == 6 || " in c for c in cs))

    def test_a_returned_value_on_each_side_or_in_a_variable(self):
        fn, cs = codes(CHOICE)
        self.assertIsNotNone(fn.joined)
        self.assertTrue(any("return 1;" in c and "return 2;" in c for c in cs))
        self.assertTrue(any("rv0 = 1;" in c and "rv0 = 2;" in c and "return rv0;" in c
                            for c in cs))


class StructsTest(unittest.TestCase):
    def test_the_fields_of_a_pointer(self):
        _fn, cs = codes(EITHER)
        named = [c for c in cs if "struct {fn}_s0 {" in c]
        self.assertTrue(named)
        self.assertIn("    char pad_0[0x4b0];\n    unsigned int f_4b0;\n", named[0])
        self.assertIn("p0->f_4b0 = 6;", named[0])

    def test_overlapping_fields_keep_the_casts(self):
        node = ppu_branch.Node
        p0 = node("P", 0)
        events = [("load", node("L", "unsigned int", p0, 8)),
                  ("store", "unsigned char", p0, 9, node("K", 1))]
        structs, _loaded = ppu_branch.struct_fields(events, [], [], ppu_branch.KeyedSet())
        self.assertEqual(structs, {})


class TextTest(unittest.TestCase):
    CODE = ("void sub_10000(char *p0, char *p1)\n{\n"
            "    if (p1 != 0) {\n"
            "        *(unsigned int *)(p0 + 0x0) = *(unsigned int const *)(p1 + 0x64);\n"
            "    } else {\n"
            "        *(unsigned int *)(p0 + 0x0) = p1;\n"
            "    }\n}\n")

    def test_code_tree(self):
        tree = body_text.code_tree(self.CODE, "sub_10000")
        self.assertEqual(len(tree), 1)
        self.assertEqual(tree[0][:2], ("if", "p1 != 0"))
        self.assertEqual(len(tree[0][2]), 1)
        self.assertEqual(len(tree[0][3]), 1)

    def test_describe(self):
        m = {"code": self.CODE, "callees": []}
        title, does, info = body_text.describe_branches("sub_10000", m)
        self.assertEqual(title, "A setter with one test: it writes two fields.")
        self.assertIn("It tests `p1 != 0`: when it holds, it writes one field; otherwise", does)
        self.assertEqual(info["tests"], 1)

    def test_describe_stores_through_a_loaded_pointer(self):
        code = ("void sub_10000(struct s1 *p0, int p1)\n{\n"
                "    if (((p0->f_c)->f_40 & 0xFFFF) != p1) {\n"
                "        (p0->f_c)->f_42 = (p0->f_c)->f_40;\n"
                "        (p0->f_c)->f_48 = 0;\n"
                "    }\n}\n")
        title, does, _info = body_text.describe_branches("sub_10000", {"code": code,
                                                                       "callees": []})
        self.assertEqual(title, "A setter with one test: it writes two fields.")
        self.assertIn("when it holds, it writes two fields.", does)

    def test_describe_returned_values(self):
        code = ("int sub_10000(char *p0)\n{\n"
                "    if (*(unsigned int const *)(p0 + 0x1C) == 7) {\n"
                "        return 1;\n    } else {\n        return 0;\n    }\n}\n")
        _title, does, _info = body_text.describe_branches("sub_10000", {"code": code,
                                                                        "callees": []})
        self.assertEqual(does, "It tests `*(const unsigned int *)(p0 + 0x1C) == 7`: when it "
                               "holds, it returns `1`; otherwise it returns `0`. It returns "
                               "an `int`.")

    def test_control_of_a_structure(self):
        draft = ("/*\n * Address  : 0x00010000\n */\n\nstruct f_s0 {\n"
                 "    char pad_0[0x10];\n    unsigned int f_10;\n};\n")
        found = lift_bodies.controls_of(draft)
        self.assertIn("char pad_0[0x14];", found["other"])
        self.assertNotIn("test", found)

    def test_control_of_a_test(self):
        draft = ("/*\n * Address  : 0x00010000\n */\n\nvoid f(int p0, char *p1)\n{\n"
                 "    if (p1 << 2 != 0 && p0 <= 4) {\n        p1[0] = 1;\n    }\n"
                 "    if (p0 == 1) {\n        p1[1] = 1;\n    }\n}\n")
        found = lift_bodies.controls_of(draft)
        self.assertIn("    if (p1 << 2 == 0 && p0 <= 4) {", found["test"])
        self.assertIn("    if (p0 == 1) {", found["test"])


if __name__ == "__main__":
    unittest.main()
