"""Tests for the lifter of functions with branches: tools/ppu_branch.py, and
what the chain does with its bodies (body_text.py, lift_bodies.py).

Every instruction here is written for the test: generic PowerPC, no byte of
the game.  Neither the compiler nor the retail executable is needed: what
is tested is how blocks are found, how paths are followed and put back
together as structured C, and which functions the lifter gives up on.
"""

import itertools
import os
import sys
import re
import unittest
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import body_text  # noqa: E402
import lift_bodies  # noqa: E402
import ppu_branch  # noqa: E402
import ppu_inline  # noqa: E402
import ppu_lift  # noqa: E402

BLR = 0x4E800020


class SignedScale(unittest.TestCase):
    def setUp(self):
        self.source = """struct {fn}_s0 {
    int f_0;
    float f_4;
};
extern struct {fn}_s0 g_00002000[];

float {fn}(float f0)
{
    if (g_00002000->f_0 != 0) {
        return ((-1.0f * (g_00002000->f_4 + 0.5f)) * f0);
    } else {
        return ((1.0f * (g_00002000->f_4 + 0.5f)) * f0);
    }
}
"""

    def test_only_the_sign_varies(self):
        text = ppu_branch.signed_scale(self.source)
        self.assertIn("float scale = g_00002000->f_4;", text)
        self.assertIn("g_00002000->f_0 != 0 ? -1.0f : 1.0f;", text)
        self.assertIn("return ((direction * (scale + 0.5f)) * f0);", text)
        reversed_sign = self.source.replace("-1.0f", "1.0f", 1).replace(
            "else {\n        return ((1.0f", "else {\n        return ((-1.0f")
        self.assertIn("? 1.0f : -1.0f;", ppu_branch.signed_scale(reversed_sign))

    def test_no_factoring_of_different_expressions_or_effects(self):
        for change in (self.source.replace("0.5f", "0.25f", 1),
                       self.source.replace("float f_4;", "int f_4;"),
                       self.source.replace("        return", "        f0++;\n        return", 1),
                       self.source.replace("->f_4", "->f_8", 1),
                       self.source.replace("-1.0f", "1.0f")):
            self.assertIsNone(ppu_branch.signed_scale(change))


class FormsTest(unittest.TestCase):
    """The same code written as another source would: text to text."""

    def written(self, *body, result="int"):
        return "%s {fn}(char *p0, int p1)\n{\n%s}\n" % (
            result, "".join("    %s\n" % x for x in body))

    def test_a_block_two_tests_fail_into(self):
        code = self.written("if (p0 != 0) {", "    int r1 = {callee:20000}(p0);",
                            "    if (r1 == 0) {", "        {callee:30000}(1);", "    }",
                            "} else {", "    {callee:30000}(1);", "}", "return 0;")
        self.assertIn("    if (p0 == 0 || {callee:20000}(p0) == 0) {\n        {callee:30000}(1);\n    }\n",
                      ppu_branch.asserted(code))
        # another block on the other side
        self.assertIsNone(ppu_branch.asserted(code.replace("(1)", "(2)", 1)))

    def test_a_value_and_a_call_tested_by_an_inline_function(self):
        code = self.written("if (p0 != 0) {", "    int r1 = {callee:20000}(p0);",
                            "    if (r1 == 0) {", "        {callee:30000}(1);", "    }",
                            "} else {", "    {callee:30000}(1);", "}", "return 0;")
        self.assertIn("    _Bool t0 = 0;\n    if (p0 != 0) {\n"
                      "        t0 = {callee:20000}(p0) != 0;\n    }\n"
                      "    if (!t0) {\n        {callee:30000}(1);\n    }\n", ppu_branch.checked(code))
        self.assertIsNone(ppu_branch.checked(self.written("if (p0 != 0) {", "    return 1;", "}",
                                                          "return 0;")))

    def test_the_last_of_the_terms(self):
        self.assertEqual(ppu_branch.last_term("a != 0 && f(b && c) && d"), ("a != 0 && f(b && c)", "d"))
        self.assertEqual(ppu_branch.last_term("a || b"), (None, "a || b"))
        self.assertEqual(ppu_branch.last_term("a == 0"), (None, "a == 0"))

    def test_a_test_returned_as_a_byte(self):
        code = self.written("if (p1 == 3) {", "    return (unsigned char)0;", "} else {",
                            "    return (unsigned char)1;", "}")
        self.assertIn("    unsigned char b1 = p1 != 3;\n    return b1;\n", ppu_branch.tested(code))
        self.assertIsNone(ppu_branch.tested(code.replace("(unsigned char)0", "(unsigned char)1")))

    def test_the_result_held_in_a_variable(self):
        code = self.written("if (p0 != 0) {", "    {callee:20000}(p0);", "    if (!(f0 >= 1.0f)) {",
                            "        return 0;", "    } else {", "        return 1;", "    }",
                            "} else {", "    return 0;", "}")
        self.assertEqual(ppu_branch.one_result(code), self.written(
            "int z = 0;", "if (p0 != 0) {", "    {callee:20000}(p0);", "    if (f0 >= 1.0f) {",
            "        z = 1;", "    }", "}", "return z;"))

    def test_a_way_that_returns_early(self):
        code = self.written("if (p0 == 0) {", "    return 0;", "}", "{callee:20000}(p0);",
                            "return (unsigned char)1;")
        self.assertEqual(ppu_branch.one_result(code), self.written(
            "unsigned char z = 0;", "if (p0 != 0) {", "    {callee:20000}(p0);", "    z = 1;", "}",
            "return z;"))

    def test_no_result_to_hold(self):
        for body in (("return 0;",),                                    # one return
                     ("if (p0 == 0) {", "    return p1;", "}", "return r1;"),   # no constant
                     ("while (p1 != 0) {", "    if (p0 == 0) {", "        return 0;", "    }",
                      "}", "return 1;")):                               # from within a loop
            self.assertIsNone(ppu_branch.one_result(self.written(*body)))

    def test_the_other_way_round(self):
        self.assertEqual(ppu_branch.opposite("!(a >= b)"), "a >= b")
        self.assertEqual(ppu_branch.opposite("a == 0"), "a != 0")
        self.assertEqual(ppu_branch.opposite("!(a) || !(b)"), "!(!(a) || !(b))")

    def test_a_counter_tested_on_what_the_round_leaves(self):
        code = self.written("int x1 = 0;", "_Bool again1;", "do {", "    {callee:20000}(x1);",
                            "    again1 = x1 != 59;", "    x1++;", "} while (again1);", "return 0;")
        self.assertIn("        x1++;\n    } while (x1 < 0x3c);\n", ppu_branch.tested_after(code))
        self.assertNotIn("again1", ppu_branch.tested_after(code))
        self.assertIsNone(ppu_branch.tested_after(code.replace("x1++", "x1--")))

    def test_a_variable_stepped_where_its_next_value_is_read(self):
        code = self.written("do {", "    p1 = p1 + *(int const *)(x1 + 4);", "    x1 += 4;",
                            "} while (p1 < 9);", "return p1;")
        self.assertIn("        x1 += 4;\n        p1 = p1 + *(int const *)x1;\n    } while",
                      ppu_branch.stepped(code))
        self.assertIsNone(ppu_branch.stepped(code.replace("x1 + 4", "x1 + 8")))


ADDRESS = 0x10000
CR7_EQ = 4 * 7 + 2
CR6_EQ = 4 * 6 + 2
CR6_LT = 4 * 6
CR7_GT = 4 * 7 + 1
CR7_LT = 4 * 7


def branch(at, target):
    """An unconditional branch."""
    return 0x48000000 | ((target - at) & 0x03FFFFFC)


def bdnz(at, target):
    """A branch back while the count register, less one, is not zero."""
    return 0x42000000 | ((target - at) & 0xFFFC)


class FakeTarget:
    bases = {}
    arities = {}
    pure = {}
    results = {}

    def entry(self, slot):
        raise KeyError(slot)

    def arity(self, callee):
        return None

    def named(self, callee):
        return None

    def float_arity(self, callee):
        return None

    def read_positions(self, callee):
        return None

    def struct_args(self, callee):
        return set()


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


class ReturnTest(unittest.TestCase):
    def test_a_constant_is_returned_though_the_code_writes_f1(self):
        rows = program("cmpwi cr7,r4,0",
                       ("beq cr7,0x18", lambda at: bc(at, ADDRESS + 0x18, True, CR7_EQ)),
                       "lfs f1,0(r4)", "stfs f1,0(r3)", "li r3,1", "blr", "li r3,0", "blr")
        _fn, variants = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget())
        self.assertTrue(variants[0][0].startswith("r3|"))
        self.assertIn("return 1;", variants[0][2])
        self.assertIn("return 0;", variants[0][2])

    def test_a_pointer_one_way_and_a_word_the_other(self):
        # one path returns a pointer it reads through, the other a sum
        rows = program("cmpwi cr7,r4,0",
                       ("beq cr7,0x20", lambda at: bc(at, ADDRESS + 0x20, True, CR7_EQ)),
                       "lwz r9,0(r3)", "clrldi r11,r9,32", "lwz r0,4(r11)", "stw r0,0(r3)",
                       "clrldi r3,r9,32", "blr",
                       "lwz r9,4(r3)", "lwz r11,8(r3)", "add r3,r9,r11", "clrldi r3,r3,32", "blr")
        self.assertTrue([c for c in codes(rows)[1] if "\nunsigned int {fn}(" in c
                         and "return v0;" in c and " + " in c])


class HeldTest(unittest.TestCase):
    def test_a_load_used_after_a_call_is_held(self):
        # r31 keeps the word loaded before the call, stored after it
        rows = program("mflr r0", "std r0,16(r1)", "stdu r1,-128(r1)", "std r30,112(r1)",
                       "std r31,120(r1)", "mr r30,r3", "cmpwi cr7,r4,0",
                       ("beq cr7,0x30", lambda at: bc(at, ADDRESS + 0x30, True, CR7_EQ)),
                       "lwz r31,4(r3)", ("bl f", lambda at: 0x48000001 | ((0x20000 - at) & 0x03FFFFFC)),
                       "nop", "stw r31,0(r30)",
                       "ld r30,112(r1)", "ld r31,120(r1)", "addi r1,r1,128", "ld r0,16(r1)",
                       "mtlr r0", "blr")
        _fn, variants = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget())
        self.assertIn("|ptr|", variants[0][0])
        code = variants[0][2]
        self.assertIn("unsigned int v0 = *(unsigned int const *)(p0 + 0x4);", code)
        self.assertLess(code.index("v0 ="), code.index("{callee:20000}(", code.index("{fn}(")))


class PreparedTest(unittest.TestCase):
    def test_a_register_written_before_a_branch(self):
        # r4 is written before the branch, for the call on the other side:
        # the call that reads one argument is handed one
        first, one, two = 0x20000, 0x20100, 0x20200

        class Measured(FakeTarget):
            def arity(self, callee):
                return {first: 1, one: 1, two: 2}[callee]

            def float_arity(self, callee):
                return 0

            def read_positions(self, callee):
                return set(range(self.arity(callee)))

        def call(target):
            return lambda at: 0x48000001 | ((target - at) & 0x03FFFFFC)

        end = ("addi r1,r1,112", "ld r0,16(r1)", "mtlr r0", "blr")
        rows = program("mflr r0", "std r0,16(r1)", "stdu r1,-112(r1)",
                       ("bl first", call(first)), "nop", "cmpwi cr7,r3,0", "li r4,2", "li r3,5",
                       ("bne cr7,0x40", lambda at: bc(at, ADDRESS + 0x40, False, CR7_EQ)),
                       ("bl one", call(one)), "nop", *end, "nop",
                       ("bl two", call(two)), "nop", *end)
        _fn, found = ppu_branch.lift_variants(rows, ADDRESS, Measured())
        self.assertIn("{callee:20100}(5);", found[0][2])
        self.assertIn("{callee:20200}(5, 2);", found[0][2])


class BlocksTest(unittest.TestCase):
    def test_count_zero_exits_and_prediction_hints(self):
        for bo in (16, 17, 24, 25):
            self.assertEqual(ppu_branch.branch_info(0x40000008 | (bo << 21), ADDRESS),
                             ("ctr", ADDRESS + 8))
        rows = [(0x40000008 | (18 << 21), "bdz next"), (BLR, "blr"), (BLR, "blr")]
        block = ppu_branch.blocks(rows, ADDRESS, loops=True)[ADDRESS]
        self.assertEqual(block.term, ("ctr", ADDRESS + 4))
        self.assertEqual(block.succ, [ADDRESS + 8, ADDRESS + 4])

    def test_signed_shifted_count_needs_a_positive_entry_guard(self):
        node = ppu_branch.Node("OP", ">>s", ppu_branch.Node("P", 0), ppu_branch.Node("K", 4))
        self.assertEqual(ppu_branch.count_bound(node, positive=True), (node, False))
        with self.assertRaises(ppu_branch.Unknown):
            ppu_branch.count_bound(node)

    def test_has_branch(self):
        self.assertTrue(ppu_branch.has_branch(GUARD))
        self.assertTrue(ppu_branch.has_branch(EARLY))
        self.assertFalse(ppu_branch.has_branch(program("stw r4,0(r3)", "blr")))

    def test_code_that_reads_a_field_it_writes(self):
        # one path, a field read and written back: lifted for the field
        # the code names, the one form that keeps the offset in the access
        rows = program("lwz r0,8(r3)", "ori r0,r0,4", "stw r0,8(r3)", "blr")
        self.assertFalse(ppu_branch.has_branch(rows))
        fn, found = codes(rows)
        self.assertTrue(fn.one_path)
        self.assertTrue(found)
        self.assertIn("p0->f_8 = (p0->f_8 | 4);", found[0])
        self.assertTrue(all("p0->f_8 = " in c for c in found))

    def test_one_path_that_reaches_no_field(self):
        # no structure to name: the function is written all the same
        rows = program("addi r3,r4,1", "blr")
        fn, found = codes(rows)
        self.assertTrue(fn.one_path)
        self.assertTrue(found)
        self.assertTrue(any("return (p1 + 0x1);" in c for c in found))
        self.assertTrue(all("struct" not in c for c in found))

    def test_a_call_through_a_pointer_does_not_branch(self):
        self.assertIsNone(ppu_branch.branch_info(0x4E800421, ADDRESS))     # bctrl
        with self.assertRaises(ppu_branch.Unknown):
            ppu_branch.branch_info(0x4E800420, ADDRESS)                     # bctr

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

    def test_a_block_out_of_the_way_is_not_a_loop(self):
        # the taken side sits after the return and jumps back to the join
        rows = program("cmpwi cr7,r4,0",
                       ("bne cr7,0x14", lambda at: bc(at, ADDRESS + 0x14, False, CR7_EQ)),
                       "stw r4,56(r3)",
                       "stw r4,12(r3)",
                       "blr",
                       "stw r4,36(r3)",
                       ("b 0xc", lambda at: 0x48000000 | ((ADDRESS + 0xC - at) & 0x03FFFFFC)))
        blocks = ppu_branch.blocks(rows, ADDRESS)
        live = ppu_branch.reachable(blocks, ADDRESS)
        self.assertEqual(ppu_branch.postdominators(blocks, live)[ADDRESS], ADDRESS + 0xC)
        fn, found = codes(rows)
        self.assertIsNotNone(fn)
        self.assertTrue(any("if (p1 != 0) {\n        *(unsigned int *)(p0 + 0x24) = p1;\n"
                            "    } else {\n        *(unsigned int *)(p0 + 0x38) = p1;\n    }\n"
                            "    *(unsigned int *)(p0 + 0xc) = p1;\n" in c for c in found))

    def test_a_jump_to_another_function_inside_the_code(self):
        # a tail call before the end: the block after it is the other side
        rows = program("cmpwi cr7,r4,0",
                       ("beq cr7,0xc", lambda at: bc(at, ADDRESS + 0xC, True, CR7_EQ)),
                       ("b 0x20000", lambda at: 0x48000000 | ((0x20000 - at) & 0x03FFFFFC)),
                       "stw r4,44(r3)",
                       "blr")
        blocks = ppu_branch.blocks(rows, ADDRESS)
        self.assertEqual(blocks[ADDRESS + 8].term, ("tail", 0x20000))
        fn, found = codes(rows)
        self.assertTrue(any("{callee:20000}(" in c for c in found))

    def test_a_value_that_depends_on_the_path(self):
        # a variable: set before the test, set again on one side, read after
        rows = program("cmpwi cr7,r4,0",
                       "li r0,0",
                       ("blt cr7,0xc", lambda at: bc(at, ADDRESS + 0x10, True, 4 * 7)),
                       "oris r0,r4,1",
                       "stw r0,0(r3)",
                       "blr")
        fn, found = codes(rows)
        self.assertEqual(set(fn.phis), {0})
        code = found[0]
        self.assertIn("    unsigned int x0;\n    x0 = 0;\n    if (p1 >= 0) {\n"
                      "        x0 = (p1 | 0x10000);\n    }\n", code)
        self.assertIn("= x0;", code)

    def test_a_test_that_sets_the_value_returned(self):
        # a compare: 1 when greater, -1 when less, else 0; the second test
        # sets r3 first, so joined to the first one its side would return
        # two values: it stays a test of its own
        rows = program("lwz r9,8(r4)",
                       "li r3,1",
                       "lwz r0,8(r5)",
                       "cmplw cr7,r9,r0",
                       ("bgt cr7,0x20", lambda at: bc(at, ADDRESS + 0x20, True, CR7_GT)),
                       "li r3,-1",
                       ("blt cr7,0x20", lambda at: bc(at, ADDRESS + 0x20, True, 4 * 7)),
                       "li r3,0",
                       "extsw r3,r3",
                       "blr")
        fn, found = codes(rows)
        self.assertIsNotNone(fn.unjoined)
        self.assertTrue(any("return -1;" in c and "return 1;" in c and "return 0;" in c
                            for c in found))

    def test_the_tests_apart_after_the_tests_joined(self):
        # the variants with each test that sets the value returned on its
        # own come after those with the tests joined, the same code once
        rows = program("lwz r9,8(r4)",
                       "li r3,1",
                       "lwz r0,8(r5)",
                       "cmplw cr7,r9,r0",
                       ("bgt cr7,0x20", lambda at: bc(at, ADDRESS + 0x20, True, CR7_GT)),
                       "li r3,-1",
                       ("blt cr7,0x20", lambda at: bc(at, ADDRESS + 0x20, True, 4 * 7)),
                       "li r3,0",
                       "extsw r3,r3",
                       "blr")
        apart = ppu_branch.Function(rows, ADDRESS, FakeTarget()).unjoined[0]

        def fake(fn, _every=False, unnamed=False):
            if fn.items == apart:
                return [("b", "-O2", "apart"), ("c", "-O2", "same")]
            return [("a", "-O2", "same")]
        with patch.object(ppu_branch, "variants", fake):
            fn, found = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget())
        self.assertEqual(found, [("a", "-O2", "same"), ("b", "-O2", "apart")])
        self.assertNotEqual(fn.items, apart)

    def test_a_value_returned_after_a_statement_the_paths_share(self):
        # the byte, or 1 when it is not 0, returned after the store both
        # paths run: a variable takes the value before the store
        rows = program("lbz r3,0(r4)",
                       "cmpwi cr7,r3,0",
                       ("beq cr7,0x10", lambda at: bc(at, ADDRESS + 0x10, True, CR7_EQ)),
                       "li r3,1",
                       "li r5,0",
                       "extsw r3,r3",
                       "stb r5,0(r4)",
                       "blr")
        fn, found = codes(rows)
        self.assertIsNotNone(fn.joined)
        self.assertIn("        rv0 = 1;\n    } else {\n        rv0 = *(unsigned char const *)"
                      "(p1 + 0x0);\n    }\n    *(unsigned char *)(p1 + 0x0) = 0;\n"
                      "    return rv0;\n", found[0])
        # no side returns its own value read again after the store
        self.assertFalse(any("return 1;" in c for c in found))

    def test_a_compound_test_whose_sides_return_two_values(self):
        # `a > b || x < a` returns 0, its other side x - a: each side
        # gathers only the paths that go its way
        rows = program("cmpw cr7,r3,r4",
                       "li r9,0",
                       ("bgt cr7,0x18", lambda at: bc(at, ADDRESS + 0x18, True, CR7_GT)),
                       "cmpw cr6,r5,r3",
                       ("blt cr6,0x18", lambda at: bc(at, ADDRESS + 0x18, True, 4 * 6)),
                       "subf r9,r3,r5",
                       "extsw r3,r9",
                       "blr")
        fn, found = codes(rows)
        self.assertIn("    if (p0 <= p1 && p2 >= p0) {\n        return (p2 - p0);\n"
                      "    } else {\n        return 0;\n    }\n", found[0])

    def test_a_load_through_a_variable(self):
        # the paths load from addresses they disagree on, after they meet:
        # one load, through the variable; the store reads that load
        rows = program("lwz r4,16(r3)",
                       "li r11,0",
                       "lwz r0,8(r4)",
                       "cmpwi cr7,r0,761",
                       ("bne cr7,0x8", lambda at: bc(at, at + 8, False, CR7_EQ)),
                       "lwz r11,0(r4)",
                       "lwz r5,16(r11)",
                       "stw r5,176(r3)",
                       "blr")
        fn, found = codes(rows)
        self.assertEqual(set(fn.phis), {0})
        self.assertIn("    x0 = 0;\n    if (", found[0])
        self.assertIn("        x0 = v1;\n    }\n", found[0])
        self.assertIn("= *(unsigned int const *)(x0 + 0x10);", found[0])

    def test_a_value_set_before_another_if(self):
        # the paths take the value by the first `if` and meet again before
        # the second: each sets the variable where the first one parts them
        rows = program("cmpwi cr7,r4,0",
                       "li r5,1",
                       ("beq cr7,0x10", lambda at: bc(at, ADDRESS + 0x10, True, CR7_EQ)),
                       "li r5,2",
                       "cmpwi cr6,r6,0",
                       ("beq cr6,0x1c", lambda at: bc(at, ADDRESS + 0x1c, True, CR6_EQ)),
                       "stw r6,8(r3)",
                       "stw r5,4(r3)",
                       "blr")
        fn, found = codes(rows)
        self.assertEqual(set(fn.phis), {0})
        self.assertIn("    x0 = 1;\n    if (p1 != 0) {\n        x0 = 2;\n    }\n"
                      "    if (p3 != 0) {\n", found[0])
        self.assertIn("    *(unsigned int *)(p0 + 0x4) = x0;\n", found[0])

    def test_an_argument_that_depends_on_the_path(self):
        rows = program("cmpwi cr7,r4,0",
                       "mflr r0",
                       "stdu r1,-112(r1)",
                       "std r0,128(r1)",
                       "li r3,1",
                       ("beq cr7,0x8", lambda at: bc(at, at + 8, True, CR7_EQ)),
                       "li r3,2",
                       ("bl 0x20000", lambda at: 0x48000001 | ((0x20000 - at) & 0x03FFFFFC)),
                       "nop",
                       "ld r0,128(r1)",
                       "addi r1,r1,112",
                       "mtlr r0",
                       "blr")
        fn, found = codes(rows)
        self.assertEqual(set(fn.phis), {0})
        self.assertTrue(any("x0 = 1;" in c and "x0 = 2;" in c and "{callee:20000}(x0)" in c
                            for c in found))

    def test_sixteen_bytes_copied(self):
        # `lvx` and `stvx`: an address of two registers, the first r0 for none
        rows = program("cmpwi cr7,r5,0",
                       ("beqlr cr7", lambda at: bclr(True, CR7_EQ)),
                       "lvx v0,r0,r4",
                       "li r0,16",
                       "stvx v0,r3,r0",
                       "blr")
        _fn, found = codes(rows)
        self.assertIn("        *(vector unsigned int *)(p0 + 0x10) = "
                      "*(vector unsigned int const *)(p1 + 0x0);\n", found[0])


class PlansTest(unittest.TestCase):
    def test_loop_call_result_declaration_outlives_its_conditional(self):
        loop = SimpleNamespace(update={1: ppu_branch.Node("C", 0)})
        body = ["    if (p0) {", "        int r0 = next();", "    } else {",
                "        break;", "    }", "    x1 = r0;"]
        lines = ppu_branch.declare_loop_results(body[:], [loop])
        self.assertEqual(lines, ["    int r0;", "    if (p0) {", "        r0 = next();",
                                 *body[2:]])
        body = ["    int r0 = next();", "    x1 = r0;"]
        self.assertEqual(ppu_branch.declare_loop_results(body[:], [loop]), body)

    def test_high_and_low_displacements_name_one_field(self):
        base = ppu_branch.Node("G", 0x10000)
        high = ppu_branch.Node("A", base, 0x20000)
        self.assertEqual(ppu_branch.ppu_lift.field_location(high, -4), (base, 0x1fffc))
        narrowed = ppu_branch.Node("Z", high)
        self.assertEqual(ppu_branch.ppu_lift.field_location(narrowed, 12), (narrowed, 12))
        load = ppu_branch.Node("L", "unsigned int", high, -4)
        fields, _ = ppu_branch.struct_fields([("load", load)], [], [], set(), large=True)
        self.assertEqual(fields[ppu_branch.key(base)][1], {0x1fffc: "unsigned int"})

    def test_the_sides_of_the_tests(self):
        sides = ppu_branch.Sides(4)
        self.assertEqual(len(sides), 16)
        self.assertEqual([sides[i] for i in range(16)],
                         list(itertools.product((False, True), repeat=4)))

    def test_duplicate_sources_do_not_exhaust_a_large_side_space(self):
        fn = ppu_branch.Function(GUARD, ADDRESS, FakeTarget())
        tried = []
        def duplicate(_fn, plan, prepared=None):
            tried.append(plan)
            return "void {fn}(void) { }"
        with patch.object(ppu_branch, "count_ifs", return_value=70), \
                patch.object(ppu_branch, "MAX_BARREN", 5), patch.object(ppu_branch, "render", duplicate):
            found = ppu_branch.variants(fn)
        self.assertTrue(found)
        self.assertEqual(len(tried), 6)

    def test_the_plans_come_in_the_order_of_their_cost(self):
        # what sorting the whole product would give, without the product
        sizes, groups = [2, 3, 1, 2], ([("a",), ("b",)], [("c",)])
        whole = []
        for g, group in enumerate(groups):
            for a, arity in enumerate(group):
                for idx in itertools.product(*[range(n) for n in sizes]):
                    whole.append(((g, (a > 0) + sum(i > 0 for i in idx), a) + idx, arity, idx))
        whole.sort(key=lambda p: p[0])
        self.assertEqual(list(ppu_branch.ranked_plans(groups, sizes)),
                         [(arity, idx) for _rank, arity, idx in whole])

    def test_the_variants_at_o1_come_after_the_others(self):
        fn = ppu_branch.Function(GUARD, ADDRESS, FakeTarget())
        with patch.object(ppu_branch, "MAX_VARIANTS", 1000):
            every = ppu_branch.variants(fn)
        # the forms that take no place from the others come last
        last = [ppu_branch.OWN_FORMS.search(k) is not None for k, _f, _c in every]
        self.assertEqual(last, sorted(last))
        every = every[:last.index(True)]
        at_o1 = [i for i, (_k, f, _c) in enumerate(every) if f.startswith("-O1")]
        # the first plan's, at each set of flags, in its place
        self.assertEqual(every[at_o1[0]][0], every[0][0])
        later = at_o1[1]
        self.assertTrue(all(k != every[0][0] for k, _f, _c in every[later:]))
        # the other plans' after all the others
        self.assertEqual(at_o1[1:], list(range(later, len(every))))
        # a budget the other flags fill leaves no room for them
        with patch.object(ppu_branch, "MAX_VARIANTS", later):
            self.assertEqual(ppu_branch.variants(fn)[:later], every[:later])
        with patch.object(ppu_branch, "MAX_VARIANTS", later + 1):
            self.assertEqual(ppu_branch.variants(fn)[:later + 1], every[:later + 1])

    def test_a_function_no_plan_renders_gives_up(self):
        fn, _cs = codes(GUARD)
        tried = []

        def nothing(_fn, plan, prepared=None):
            tried.append(plan)
            return None
        render, ppu_branch.render = ppu_branch.render, nothing
        barren, ppu_branch.MAX_BARREN = ppu_branch.MAX_BARREN, 5
        try:
            self.assertEqual(ppu_branch.variants(fn), [])
        finally:
            ppu_branch.render, ppu_branch.MAX_BARREN = render, barren
        self.assertEqual(len(tried), 5)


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

    def test_a_variable_masked_after_the_paths_meet(self):
        # 0 or 1 where the paths meet, its low bit taken after: the
        # variable holds the value, the return masks it
        rows = program("lwz r0,48(r3)",
                       "li r3,0",
                       "cmpwi cr7,r0,0",
                       ("bne cr7,0x14", lambda at: bc(at, ADDRESS + 0x14, False, CR7_EQ)),
                       "li r3,1",
                       "clrldi r3,r3,63",
                       "blr")
        _fn, cs = codes(rows)
        self.assertTrue(any("unsigned long long rv0;" in c and "rv0 = 1;" in c
                            and "rv0 = 0;" in c and "return (rv0 & 1);" in c for c in cs))

    def test_a_variable_the_code_after_the_meeting_reads(self):
        # an index less one, or plus seven, where the paths meet; the
        # shift and the adds after read it
        rows = program("lwz r9,640(r3)",
                       "mr r11,r3",
                       "addi r3,r9,-1",
                       "cmpwi cr7,r3,0",
                       ("bge cr7,0x18", lambda at: bc(at, ADDRESS + 0x18, False, CR7_LT)),
                       "addi r3,r9,7",
                       "rlwinm r4,r3,6,0,25",
                       "addi r0,r4,128",
                       "add r3,r11,r0",
                       "clrldi r3,r3,32",
                       "blr")
        _fn, cs = codes(rows)
        meet = [c for c in cs if "rv0" in c]
        self.assertTrue(meet)
        self.assertTrue(any("rv0 = (v0 + 0x7);" in c and "rv0 = (v0 + -0x1);" in c
                            and "return (p0 + ((rv0 << 6) + 0x80));" in c for c in meet))
        # the variable is the value where the paths meet, never the whole return
        self.assertTrue(all(" + 0x7);" in c and "((rv0 << 6) + 0x80));" in c for c in meet))

    def test_the_copies_of_one_return_are_one_block(self):
        # the return the paths meet at, copied by the compiler to the end
        # of each: made one again, a variable holds 0 or 1 where they meet
        rows = program("lwz r9,0(r3)",
                       "li r3,0",
                       "lwz r0,0(r9)",
                       "cmpwi cr7,r0,1",
                       ("beq cr7,0x20", lambda at: bc(at, ADDRESS + 0x20, True, CR7_EQ)),
                       "clrldi r3,r3,63",
                       "blr",
                       "nop",
                       "li r3,1",
                       "clrldi r3,r3,63",
                       "blr")
        bl = ppu_branch.blocks(rows, ADDRESS, loops=True)
        self.assertTrue(ppu_branch.shared_tails(bl, rows, ADDRESS))
        self.assertEqual(bl[ADDRESS + 0x20].succ, [ADDRESS + 0x14])
        self.assertEqual(sum(b.term[0] == "ret" for b in bl.values()), 1)
        _fn, cs = codes(rows)
        self.assertTrue(any("return (0 & 1);" in c for c in cs))
        self.assertTrue(any("rv0 = 0;" in c and "rv0 = 1;" in c and "return (rv0 & 1);" in c
                            for c in cs))

    def test_a_value_every_path_converts_is_returned_first(self):
        # 1 or 2, sign extended before the return: the variants that
        # return it come before those of a function that returns nothing
        rows = program("cmpwi cr7,r3,0",
                       "li r3,1",
                       ("beq cr7,0x10", lambda at: bc(at, ADDRESS + 0x10, True, CR7_EQ)),
                       "li r3,2",
                       "extsw r3,r3",
                       "blr")
        _fn, found = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget())
        self.assertTrue(found[0][0].startswith("r3|"))
        # unconverted, the value may be what a call or a store left
        fn, _found = codes(CHOICE)
        self.assertFalse(all(ppu_branch.converted(e[2].get(("r", 3))) for e in fn.ends))

    def test_a_float_compare_with_its_bits_merged(self):
        def merged(bits):
            return program("fcmpu cr7,f1,f2", "cror " + bits,
                           ("beq cr7,0x10", lambda at: bc(at, ADDRESS + 0x10, True, CR7_EQ)),
                           "stfs f1,0(r3)", "blr")
        _fn, cs = codes(merged("4*cr7+eq,4*cr7+lt,4*cr7+eq"))
        self.assertIn("if (!(f0 <= f1)) {", cs[0])
        _fn, cs = codes(merged("4*cr7+eq,4*cr7+gt,4*cr7+eq"))
        self.assertIn("if (!(f0 >= f1)) {", cs[0])
        # the summary-overflow bit is not a relation of the compare
        fn, cs = codes(merged("4*cr7+eq,4*cr7+so,4*cr7+eq"))
        self.assertIsNone(fn)
        self.assertEqual(cs, [])

    def test_an_early_return_on_a_test_and_a_call(self):
        # a null test, then a call whose result is tested: the side that
        # returns has its own copy of the epilogue, so the paths that do
        # not return meet after the if, and the two tests are one boolean
        def bl(target):
            return lambda at: 0x48000001 | ((target - at) & 0x03FFFFFC)
        epilogue = ("ld r0,144(r1)", "ld r31,120(r1)", "mtlr r0", "addi r1,r1,128", "blr")
        rows = program("stdu r1,-128(r1)", ("mflr r0", lambda at: 0x7C0802A6),
                       "std r31,120(r1)", "std r0,144(r1)",
                       "lwz r11,16(r3)", "mr r31,r3", "addi r0,r11,600", "cmpwi cr7,r0,0",
                       "clrldi r3,r0,32",
                       ("beq cr7,0x54", lambda at: bc(at, ADDRESS + 0x54, True, CR7_EQ)),
                       ("bl 0x10200", bl(0x10200)), "nop",
                       "clrlwi r3,r3,24", "cmpwi cr7,r3,0",
                       ("beq cr7,0x54", lambda at: bc(at, ADDRESS + 0x54, True, CR7_EQ)),
                       "li r3,0", *epilogue,
                       "lwz r3,16(r31)", ("bl 0x10300", bl(0x10300)), "nop",
                       "li r3,1", *epilogue)
        _fn, found = codes(rows)
        both = [c for c in found
                if "    _Bool c0 = q0 != 0 && {callee:10200}(q0) != 0;\n"
                   "    if (c0) {\n        return" in c]
        self.assertTrue(both, found[:1])
        self.assertTrue(all(c.count("{callee:10300}(") == 2 for c in both), both[:1])


class StructsTest(unittest.TestCase):
    def test_the_fields_of_a_pointer(self):
        _fn, cs = codes(EITHER)
        named = [c for c in cs if "struct {fn}_s0 {" in c]
        self.assertTrue(named)
        self.assertIn("    char pad_0[0x4b0];\n    unsigned int f_4b0;\n", named[0])
        self.assertIn("p0->f_4b0 = 6;", named[0])

    def test_a_pointer_the_code_computes_names_its_fields(self):
        # q = *(p0 + 16) + 552, extended; two fields read and written through it
        rows = program("lwz r5,16(r3)", "lfs f0,84(r3)", "addi r4,r5,552",
                       "clrldi r9,r4,32", "lwz r3,128(r9)", "stfs f0,92(r9)",
                       "ori r0,r3,8", "stw r0,128(r9)", "blr")
        _fn, cs = codes(rows)
        named = [c for c in cs if "->f_80" in c]
        self.assertTrue(named)
        self.assertRegex(named[0], r"struct (\{fn\}_s\d) \*q0 = \(struct \1 \*\)\(v0 \+ 0x228\);")
        self.assertIn("q0->f_5c = p0->f_54;", named[0])
        self.assertIn("q0->f_80 = (q0->f_80 | 8);", named[0])

    def test_the_stores_of_one_path_in_other_orders(self):
        rows = program("stw r4,8(r3)", "stw r5,4(r3)", "blr")
        _fn, cs = codes(rows)
        self.assertLess(cs[0].index("f_8 = p1;"), cs[0].index("f_4 = p2;"))
        self.assertTrue(any(c.index("f_4 = p2;") < c.index("f_8 = p1;") for c in cs))

    def test_the_stores_of_a_block_of_two_paths_in_other_orders(self):
        rows = program("cmpwi cr7,r4,0",
                       ("beq cr7,0x14", lambda at: bc(at, ADDRESS + 0x14, True, CR7_EQ)),
                       "stw r5,8(r3)",
                       "stw r6,4(r3)",
                       "blr",
                       "blr")
        fn, plain = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget())
        self.assertFalse(fn.one_path)
        self.assertFalse(any("|order:" in key for key, _f, _c in plain))
        _fn, moved = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget(), orders=True)
        self.assertTrue(moved)
        for key, _flags, code in moved:
            self.assertIn("|order:", key)
            # the other order than the code's
            self.assertLess(code.index("= p3;"), code.index("= p2;"))

    def test_the_natural_order_of_many_stores(self):
        rows = program("stw r4,12(r3)", "stw r4,4(r3)", "stw r4,16(r3)", "stw r4,0(r3)",
                       "stw r4,8(r3)", "blr")
        _fn, cs = codes(rows)
        def order(c):
            return [int(x, 16) for x in re.findall(r"f_([0-9a-f]+) = p1;", c)]
        found = [order(c) for c in cs]
        self.assertEqual(found[0], [0xC, 4, 0x10, 0, 8])
        self.assertIn([0, 4, 8, 0xC, 0x10], found)
        self.assertIn([0x10, 0xC, 8, 4, 0], found)

    def test_a_store_moved_keeps_its_run_between_the_calls(self):
        store = ("store", "unsigned int", ppu_branch.Node("P", 0), 0, ppu_branch.Node("K", 1))
        other = ("store", "unsigned int", ppu_branch.Node("P", 0), 4, ppu_branch.Node("K", 2))
        load = ("load", ppu_branch.Node("L", "unsigned int", ppu_branch.Node("P", 0), 8))
        call = ("call", 0)
        events = [store, load, other, call, store]
        self.assertEqual(ppu_branch.reordered(events, [(1, 0), (0,)]),
                         [load, other, store, call, store])
        self.assertEqual(ppu_branch.reordered(events, [(0, 1), (0,)]), events)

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

    def test_checks_held_in_one_value_read_as_their_if(self):
        code = ("int sub_10000(char *p0)\n{\n"
                "    _Bool c0 = p0 == 0 || sub_20000(p0) == 0;\n"
                "    if (c0)\n"
                "        goto e0;\n"
                "    {\n"
                "        *(unsigned int *)(p0 + 0x0) = 1;\n"
                "    }\n"
                "    return 0;\n"
                "e0:\n"
                "    sub_30000(p0);\n"
                "    return 0;\n}\n")
        tree = body_text.code_tree(code, "sub_10000")
        self.assertEqual(len(tree), 1)
        self.assertEqual(tree[0][:2], ("if", "p0 == 0 || sub_20000(p0) == 0"))
        self.assertEqual([s[1] for s in tree[0][2]], ["sub_30000(p0);", "return 0;"])
        self.assertEqual([s[1] for s in tree[0][3]],
                         ["*(unsigned int *)(p0 + 0x0) = 1;", "return 0;"])
        title, _does, info = body_text.describe_branches(
            "sub_10000", {"code": code, "callees": [("sub_20000",), ("sub_30000",)]})
        self.assertEqual(info["tests"], 1)
        self.assertEqual(title, "A routine with one test: it calls `sub_20000` and `sub_30000`.")

    def test_describe_a_call_through_a_pointer(self):
        code = ("void sub_10000(char *p0)\n{\n"
                "    if (p0 != 0) {\n"
                "        char *v0 = *(char *const *)(p0 + 0x0);\n"
                "        char *v1 = *(char *const *)(v0 + 0x18);\n"
                "        ((void (*)(char *))v1)(p0);\n"
                "    }\n}\n")
        title, does, info = body_text.describe_branches("sub_10000", {"code": code,
                                                                       "callees": []})
        self.assertEqual(title, "A routine with one test: it calls a function through a "
                                "pointer.")
        self.assertIn("when it holds, it calls a function through a pointer.", does)
        self.assertEqual((info["calls"], info["pointer"]), (1, 1))

    LOOP = ("unsigned int sub_10000(char *p0)\n{\n"
            "    unsigned int x0 = 0;\n"
            "    char *x1 = *(char *const *)(p0 + 0x10);\n"
            "    while (x1 != 0) {\n"
            "        x0++;\n"
            "        x1 = *(char *const *)(x1 + 0x14);\n"
            "    }\n"
            "    do {\n"
            "        *(unsigned int *)(p0 + 0x0) = x0;\n"
            "    } while (x0 < 4);\n"
            "    return x0;\n}\n")

    def test_code_tree_of_loops(self):
        tree = body_text.code_tree(self.LOOP, "sub_10000")
        self.assertEqual([i[:3] for i in tree if i[0] == "loop"],
                         [("loop", "while", "x1 != 0"), ("loop", "do", "x0 < 4")])

    def test_a_loop_left_from_inside(self):
        code = ("void sub_10000(char *p0)\n{\n"
                "    for (;;) {\n"
                "        if (*(int *)(p0 + 0x4) == 0) {\n"
                "            break;\n"
                "        }\n"
                "        *(int *)(p0 + 0x4) = 0;\n"
                "    }\n}\n")
        tree = body_text.code_tree(code, "sub_10000")
        self.assertEqual(tree[0][:3], ("loop", "ever", ""))
        title, does, _info = body_text.describe_branches(
            "sub_10000", {"code": code, "callees": []})
        self.assertIn("a loop and one test", title)
        self.assertIn("It runs rounds until one leaves the loop: each round, it writes one field "
                      "and tests again.", does)

    SWITCH = ("int sub_10000(char *p0, int p1)\n{\n"
              "    switch (p1) {\n"
              "    case 0:\n"
              "        return 5;\n"
              "    case 1:\n"
              "    case 3: {\n"
              "        int r0 = sub_20000(p0);\n"
              "        if (r0 == 0) {\n"
              "            break;\n"
              "        }\n"
              "        return r0;\n"
              "    }\n"
              "    case 2:\n"
              "        *(unsigned int *)(p0 + 0x4) = 1;\n"
              "        break;\n"
              "    default:\n"
              "        return 0;\n"
              "    }\n"
              "    return 1;\n}\n")

    def test_code_tree_of_a_switch(self):
        tree = body_text.code_tree(self.SWITCH, "sub_10000")
        self.assertEqual([i[:2] for i in tree], [("switch", "p1"), ("stmt", "return 1;")])
        self.assertEqual([labels for labels, _body in tree[0][2]],
                         [["0"], ["1", "3"], ["2"], ["default"]])
        self.assertEqual(tree[0][2][2][1], [("stmt", "*(unsigned int *)(p0 + 0x4) = 1;")])
        self.assertEqual(tree[0][2][1][1][1], ("if", "r0 == 0", [], []))

    def test_describe_a_switch(self):
        title, does, info = body_text.describe_branches(
            "sub_10000", {"code": self.SWITCH, "callees": [("sub_20000",)]})
        self.assertEqual(title, "A routine with a switch and one test: it calls `sub_20000`.")
        self.assertIn("It switches on `p1`: four values have three cases; for the others it "
                      "returns `0`.", does)
        self.assertEqual((info["switches"], info["tests"], info["stores"]), (1, 1, 1))

    def test_the_entry_of_a_jump_table(self):
        m = {"slots": [0x10000], "globals": [], "tables": 1}
        text = body_text.toc_text(m, "lwz r11,16(r2)", body_text.Context(set(), set(), 1))
        self.assertIn("compared too: an entry that holds the address of a jump table", text)
        text = body_text.toc_text(dict(m, tables=0), "lwz r11,16(r2)",
                                  body_text.Context(set(), set(), 1))
        self.assertTrue(text.endswith("are compared too."), text[-60:])

    def test_describe_loops(self):
        title, does, info = body_text.describe_branches("sub_10000", {"code": self.LOOP,
                                                                       "callees": []})
        self.assertEqual(title, "A setter with two loops: it writes one field.")
        self.assertIn("It runs rounds while `x1 != 0` holds: each round, it moves its "
                      "variables on.", does)
        self.assertEqual(info["loops"], 2)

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

    def test_control_of_a_loop(self):
        draft = ("/*\n * Address  : 0x00010000\n */\n\nvoid f(char *p0)\n{\n"
                 "    char *x0 = p0;\n    do {\n        x0 += 4;\n"
                 "    } while (x0 < p0 + 0x40);\n}\n")
        found = lift_bodies.controls_of(draft)
        self.assertIn("    } while (x0 >= p0 + 0x40);", found["test"])

    def test_control_of_a_test(self):
        draft = ("/*\n * Address  : 0x00010000\n */\n\nvoid f(int p0, char *p1)\n{\n"
                 "    if (p1 << 2 != 0 && p0 <= 4) {\n        p1[0] = 1;\n    }\n"
                 "    if (p0 == 1) {\n        p1[1] = 1;\n    }\n}\n")
        found = lift_bodies.controls_of(draft)
        self.assertIn("    if (p1 << 2 == 0 && p0 <= 4) {", found["test"])
        self.assertIn("    if (p0 == 1) {", found["test"])


# a round that adds one to the argument until it is nine
UNTIL = program("addi r3,r3,1",
                "cmpwi cr7,r3,9",
                ("bne cr7,0x0", lambda at: bc(at, ADDRESS, False, CR7_EQ)),
                "blr")
# five words eight bytes apart, all set to the second argument
FILL = program("li r0,5",
               "mtctr r0",
               "clrldi r9,r3,32",
               "addi r3,r3,8",
               "stw r4,0(r9)",
               ("bdnz 0x8", lambda at: bdnz(at, ADDRESS + 8)),
               "blr")
# the length of a list: the count stays zero when the list is empty
LENGTH = program("lwz r9,16(r3)",
                 "li r3,0",
                 "cmpwi cr7,r9,0",
                 ("beq cr7,0x24", lambda at: bc(at, ADDRESS + 0x24, True, CR7_EQ)),
                 "clrldi r9,r9,32",
                 "addi r3,r3,1",
                 "lwz r9,20(r9)",
                 "cmpwi cr7,r9,0",
                 ("bne cr7,0x10", lambda at: bc(at, ADDRESS + 0x10, False, CR7_EQ)),
                 "blr")
# whether one of four words is not zero: a return out of the loop
ANY = program("addi r3,r3,40",
              "li r0,4",
              "clrldi r3,r3,32",
              "mtctr r0",
              "lwz r0,0(r3)",
              "addi r9,r3,4",
              "cmpwi cr7,r0,0",
              "clrldi r3,r9,32",
              ("bne cr7,0x30", lambda at: bc(at, ADDRESS + 0x30, False, CR7_EQ)),
              ("bdnz 0x10", lambda at: bdnz(at, ADDRESS + 0x10)),
              "li r3,0",
              "blr",
              "li r3,1",
              "blr")

# the last of a list, found with the test at the top of the loop: the code
# jumps to the test, which goes back to the round
LAST = program("clrldi r9,r3,32",
               ("b 0xc", lambda at: branch(at, ADDRESS + 0xC)),
               "mr r9,r0",
               "lwz r0,12(r9)",
               "cmpwi cr7,r0,0",
               ("bne cr7,0x8", lambda at: bc(at, ADDRESS + 8, False, CR7_EQ)),
               "stw r4,12(r9)",
               "blr")
# a loop whose test is a call: the loop runs while g(p0) is not 0, each
# round a call to f(p0); the code jumps to the test first
CALLED = program("stdu r1,-128(r1)",
                 "mflr r0",
                 "std r31,120(r1)",
                 "std r0,144(r1)",
                 "mr r31,r3",
                 ("b 0x24", lambda at: branch(at, ADDRESS + 0x24)),
                 "mr r3,r31",
                 ("bl 0x30000", lambda at: 0x48000001 | ((0x30000 - at) & 0x03FFFFFC)),
                 "nop",
                 "mr r3,r31",
                 ("bl 0x20000", lambda at: 0x48000001 | ((0x20000 - at) & 0x03FFFFFC)),
                 "nop",
                 "cmpwi cr7,r3,0",
                 ("bne cr7,0x18", lambda at: bc(at, ADDRESS + 0x18, False, CR7_EQ)),
                 "ld r0,144(r1)",
                 "ld r31,120(r1)",
                 "mtlr r0",
                 "addi r1,r1,128",
                 "blr")
# one store or another in each round, the test of the loop copied at the
# end of each: the header sits between the two copies
BOTH = program(("b 0x14", lambda at: branch(at, ADDRESS + 0x14)),
               "stw r4,0(r3)",
               "addi r3,r3,4",
               "cmplw cr6,r3,r5",
               ("bge cr6,0x30", lambda at: bc(at, ADDRESS + 0x30, False, CR6_LT)),
               "lwz r0,0(r3)",
               "cmpwi cr7,r0,0",
               ("beq cr7,0x4", lambda at: bc(at, ADDRESS + 4, True, CR7_EQ)),
               "stw r6,0(r3)",
               "addi r3,r3,4",
               "cmplw cr6,r3,r5",
               ("blt cr6,0x14", lambda at: bc(at, ADDRESS + 0x14, True, CR6_LT)),
               "blr")
# the word equal to the argument among eight: the return out of the loop
# shares its block with the return after it
FIND = program("li r0,8",
               "mtctr r0",
               "lwz r0,0(r3)",
               "cmpw cr7,r0,r4",
               ("beq cr7,0x20", lambda at: bc(at, ADDRESS + 0x20, True, CR7_EQ)),
               "addi r3,r3,4",
               ("bdnz 0x8", lambda at: bdnz(at, ADDRESS + 8)),
               "li r3,0",
               "blr")


class LoopsTest(unittest.TestCase):
    def test_a_loop_with_its_test_at_the_end(self):
        fn, found = codes(UNTIL)
        self.assertEqual(len(fn.loops), 1)
        self.assertEqual(fn.loops[0].kind, "cond")
        self.assertTrue(any("do {\n        x0++;\n    } while (x0 != 9);\n" in c
                            and "return x0;" in c for c in found), found[:1])

    def test_a_counted_loop(self):
        fn, found = codes(FILL)
        self.assertEqual(fn.loops[0].kind, "ctr")
        self.assertTrue(any("    for (i0 = 0; i0 < 5; i0++) {\n"
                            "        *(unsigned int *)(x1 + 0x0) = p1;\n"
                            "        x1 += 8;\n    }\n" in c for c in found), found[:1])

    def test_the_test_before_a_loop_is_the_loop_s_own(self):
        fn, found = codes(LENGTH)
        self.assertEqual(len(fn.skips), 1)
        self.assertTrue(any("    while (x1 != 0) {\n" in c and "return x0;" in c
                            and "if (" not in c for c in found), found[:1])

    def test_a_return_out_of_a_loop(self):
        fn, found = codes(ANY)
        self.assertTrue(any("    for (i0 = 0; i0 < 4; i0++) {\n"
                            "        if (*(unsigned int const *)(x2 + 0x0) != 0) {\n"
                            "            return 1;\n        }\n        x2 += 4;\n    }\n"
                            "    return 0;\n" in c for c in found), found[:1])

    def test_the_test_at_the_top(self):
        fn, found = codes(LAST)
        self.assertEqual(fn.loops[0].kind, "top")
        self.assertTrue(any("    char *x1 = p0;\n"
                            "    while (*(char *const *)(x1 + 0xc) != 0) {\n"
                            "        x1 = *(char *const *)(x1 + 0xc);\n    }\n"
                            "    *(unsigned int *)(x1 + 0xc) = p1;\n" in c for c in found), found[:1])

    def test_a_test_at_the_top_that_is_a_call(self):
        fn, found = codes(CALLED)
        self.assertEqual(fn.loops[0].kind, "top")
        self.assertEqual(fn.loops[0].test_calls, [0])
        self.assertTrue(any("    while ({callee:20000}(p0) != 0) {\n"
                            "        {callee:30000}(p0);\n    }\n" in c for c in found),
                        found[:1])

    def test_the_test_copied_at_the_end_of_each_branch(self):
        fn, found = codes(BOTH)
        self.assertEqual(sorted(fn.loops[0].latches.values()), [0, 1])
        self.assertTrue(any("    do {\n        if (" in c and "        x1 += 4;\n"
                            "    } while (x1 < p2);\n" in c for c in found), found[:1])

    def test_a_return_the_loop_shares(self):
        fn, found = codes(FIND)
        self.assertTrue(any("            return x2;\n        }\n        x2 += 4;\n    }\n"
                            "    return 0;\n" in c for c in found), found[:1])

    def test_a_variable_set_after_a_loop(self):
        # one path runs the loop and sets 3 before it, the other sets 7:
        # the path from the loop sets the variable after it
        rows = program("cmpwi cr7,r4,0",
                       "li r5,7",
                       ("beq cr7,0x20", lambda at: bc(at, ADDRESS + 0x20, True, CR7_EQ)),
                       "li r0,5",
                       "li r5,3",
                       "mtctr r0",
                       "stw r4,0(r3)",
                       ("bdnz 0x18", lambda at: bdnz(at, ADDRESS + 0x18)),
                       "stw r5,4(r3)",
                       "blr")
        fn, found = codes(rows)
        # numbered after the loop's own variable, the count
        self.assertEqual(set(fn.phis), {1})
        self.assertIn("    x1 = 7;\n    if (p1 != 0) {\n", found[0])
        self.assertIn("        }\n        x1 = 3;\n    }\n"
                      "    *(unsigned int *)(p0 + 0x4) = x1;\n", found[0])

    def test_a_loop_that_starts_from_a_value_of_the_path(self):
        # the pointer the loop walks starts four bytes on when p1 is not 0:
        # the paths set the loop's own variable before it
        rows = program("cmpwi cr7,r4,0",
                       "mr r9,r3",
                       ("beq cr7,0x10", lambda at: bc(at, ADDRESS + 0x10, True, CR7_EQ)),
                       "addi r9,r3,4",
                       "li r0,5",
                       "mtctr r0",
                       "stw r5,0(r9)",
                       "addi r9,r9,8",
                       ("bdnz 0x18", lambda at: bdnz(at, ADDRESS + 0x18)),
                       "blr")
        fn, found = codes(rows)
        self.assertEqual(fn.loops[0].carried, {("r", 9): 1})
        self.assertEqual(set(fn.phis), {1})
        self.assertIn("    char *x1;\n    x1 = p0;\n    if (p1 != 0) {\n"
                      "        x1 = (p0 + 0x4);\n    }\n", found[0])
        self.assertIn("        *(unsigned int *)(x1 + 0x0) = p2;\n        x1 += 8;\n", found[0])

    def test_a_read_before_a_store_is_not_read_again(self):
        # each round reads the next of a list, then clears the field it read
        rows = program("clrldi r9,r3,32",
                       "lwz r3,8(r9)",
                       "stw r4,8(r9)",
                       "cmpwi cr7,r3,0",
                       ("bne cr7,0x0", lambda at: bc(at, ADDRESS, False, CR7_EQ)),
                       "blr")
        _fn, found = codes(rows)
        self.assertTrue(found)
        for c in found:
            self.assertNotRegex(c, r"x\d+ = \*\(")
        self.assertTrue(any("        char *v0 = *(char *const *)(x0 + 0x8);\n"
                            "        *(unsigned int *)(x0 + 0x8) = p1;\n"
                            "        x0 = v0;\n" in c for c in found), found[:1])

    def test_a_hint_is_refused(self):
        # `or 31,31,31` in a counted loop: a delay the processor is told of
        rows = program("li r0,20",
                       "mtctr r0",
                       "mr r31,r31",
                       ("bdnz 0x8", lambda at: bdnz(at, ADDRESS + 8)),
                       "blr")
        self.assertEqual(codes(rows), (None, []))

    def test_a_local_nothing_reads_is_left_out(self):
        lines = ["    char *x1 = p0;",
                 "    do {",
                 "        if (*(const unsigned int *)x1 <= p1) {",
                 "            return x1;",
                 "        } else {",
                 "            char *v0 = *(char *const *)(x1 + 0x8);",
                 "        }",
                 "        int x2 = p0;",
                 "        x2 = *(char *const *)(x1 + 0x4);",
                 "        x1 = *(char *const *)(x1 + 0x8);",
                 "    } while (x1 != 0);",
                 "    unsigned int v1 = sub_10(4);",
                 "    return 0;"]
        self.assertEqual(ppu_branch.prune(lines),
                         ["    char *x1 = p0;",
                          "    do {",
                          "        if (*(const unsigned int *)x1 <= p1) {",
                          "            return x1;",
                          "        }",
                          "        x1 = *(char *const *)(x1 + 0x8);",
                          "    } while (x1 != 0);",
                          "    unsigned int v1 = sub_10(4);",
                          "    return 0;"])

    def test_a_variable_no_round_reads_first_has_no_start(self):
        # the round loads the next count before it clears the field, and
        # the test reads that count: the register it sits in starts with
        # the argument, which no round reads
        rows = program("li r9,0",
                       "lwz r3,0(r4)",
                       "stw r9,4(r4)",
                       "addi r9,r9,1",
                       "cmplw cr7,r3,r9",
                       ("bgt cr7,0x4", lambda at: bc(at, ADDRESS + 4, True, CR7_GT)),
                       "blr")
        fn, found = codes(rows)
        self.assertEqual(fn.loops[0].kind, "cond")
        voids = [c for c in found if c.startswith("void")]
        self.assertTrue(voids)
        for c in voids:
            self.assertNotRegex(c, r"x\d+ = p0;")
        self.assertTrue(any(re.search(r"\n    unsigned int x\d+;\n", c) for c in voids),
                        voids[:1])

    def test_the_head_of_a_loop_aligns_the_section(self):
        rows = program("li r0,5",
                       "mtctr r0",
                       "addi r3,r3,1",
                       ("bdnz 0x8", lambda at: bdnz(at, ADDRESS + 8)),
                       "blr")
        self.assertEqual(ppu_branch.section_padding(rows, ADDRESS, "-O2 -falign-functions=4"), 4)
        self.assertEqual(ppu_branch.section_padding(rows, ADDRESS, "-O1"), 0)
        even = program("li r0,5", "mtctr r0", "addi r3,r3,1", "addi r4,r4,1",
                       ("bdnz 0x8", lambda at: bdnz(at, ADDRESS + 8)), "blr")
        self.assertEqual(ppu_branch.section_padding(even, ADDRESS, "-O2"), 0)

    def test_a_loop_in_a_loop(self):
        rows = program("li r0,0",
                       "addi r0,r0,1",
                       "cmpwi cr7,r0,3",
                       ("bne cr7,0x4", lambda at: bc(at, ADDRESS + 4, False, CR7_EQ)),
                       "addi r3,r3,1",
                       "cmpwi cr6,r3,7",
                       ("bne cr6,0x0", lambda at: bc(at, ADDRESS, False, CR6_EQ)),
                       "blr")
        self.assertIn("    do {\n        int x2 = 0;\n        do {\n            x2++;\n"
                      "        } while (x2 != 3);\n        x1++;\n    } while (x1 != 7);\n"
                      "    return x1;\n", codes(rows)[1][0])

    def test_a_loop_entered_in_the_middle_is_refused(self):
        rows = program("cmpwi cr7,r4,0",
                       ("beq cr7,0xc", lambda at: bc(at, ADDRESS + 0xC, True, CR7_EQ)),
                       "addi r3,r3,2",
                       "addi r3,r3,1",
                       "cmpwi cr6,r3,9",
                       ("bne cr6,0x8", lambda at: bc(at, ADDRESS + 8, False, CR6_EQ)),
                       "blr")
        self.assertEqual(codes(rows), (None, []))


# an argument changed on one path, read where the paths meet
MEET = program("cmplwi cr7,r4,9999",
               ("ble cr7,0xc", lambda at: bc(at, ADDRESS + 0xC, False, CR7_GT)),
               "subfic r4,r4,100",
               "rlwinm r0,r4,2,0,29",
               "stw r0,0(r3)",
               "blr")
# a word both paths read just before they meet
AGAIN = program("lwz r9,8(r3)",
                "lwz r0,4(r3)",
                "cmplw cr7,r9,r0",
                ("bgt cr7,0x20", lambda at: bc(at, ADDRESS + 0x20, True, CR7_GT)),
                "clrldi r11,r9,32",
                "stw r4,0(r11)",
                "blr",
                "nop",
                "li r0,0",
                "stw r0,0(r3)",
                "lwz r9,8(r3)",
                ("b 0x10", lambda at: branch(at, ADDRESS + 0x10)))


class Meeting(unittest.TestCase):
    """Registers the paths reach a place with different values in."""

    def variants(self, rows, pattern):
        found = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget())[1]
        return [code for k, _f, code in found if re.search(pattern, k)]

    def test_a_variable_for_the_register(self):
        self.assertIn("    unsigned int x0;\n    x0 = p1;\n    if (p1 > 0x270f) {\n"
                      "        x0 = (0x64 - p1);\n    }\n"
                      "    *(unsigned int *)(p0 + 0x0) = (x0 << 2);\n",
                      self.variants(MEET, "meeting")[0])

    def test_the_argument_itself(self):
        self.assertIn("    if (p1 > 0x270f) {\n        p1 = (0x64 - p1);\n    }\n"
                      "    *(unsigned int *)(p0 + 0x0) = (p1 << 2);\n",
                      self.variants(MEET, "own.*meeting")[0])

    def test_a_word_read_again(self):
        self.assertIn("        *(unsigned int *)(p0 + 0x0) = 0;\n    }\n"
                      "    char *v0 = *(char *const *)(p0 + 0x8);\n"
                      "    *(unsigned int *)(v0 + 0x0) = p1;\n",
                      self.variants(AGAIN, "meeting")[0])

    def test_nothing_to_join(self):
        with self.assertRaises(ppu_lift.Unknown):
            ppu_branch.Function(GUARD, ADDRESS, FakeTarget(), joining=True)


class MeetingForms(unittest.TestCase):
    """What is written otherwise of the variables of places paths meet."""

    def written(self, *body, args="char *p0, int p1"):
        return "int {fn}(%s)\n{\n%s}\n" % (args, "".join("    %s\n" % x for x in body))

    def test_a_value_set_again(self):
        code = self.written("int x0;", "x0 = p1;", "if (p0 != 0) {", "    x0 = p1;",
                            "    if (p1 == 0) {", "        x0 = 4;", "    }", "} else {",
                            "    x0 = 5;", "}", "x0 = p1;", "return x0;")
        self.assertEqual(ppu_branch.set_once(code), code.replace("{\n        x0 = p1;\n", "{\n", 1))

    def test_a_value_a_round_changes_is_set_again(self):
        code = self.written("int x0;", "x0 = p1;", "for (;;) {", "    x0 = p1;", "    x0++;", "}")
        self.assertEqual(ppu_branch.set_once(code), code)

    def test_an_argument_read_after_the_change_keeps_its_variable(self):
        code = self.written("int x0;", "x0 = p1;", "if (p1 > 9) {", "    x0 = 9;", "}",
                            "return x0 + p1;")
        self.assertIsNone(ppu_branch.own_argument(code))
        self.assertEqual(ppu_branch.own_argument(code.replace("x0 + p1", "x0")),
                         self.written("if (p1 > 9) {", "    p1 = 9;", "}", "return p1;"))

    def test_an_argument_of_another_type(self):
        code = self.written("unsigned int x0;", "x0 = p1;", "if (p1 > 9) {", "    x0 = 9;", "}",
                            "return x0;")
        self.assertIn("(char *p0, unsigned int p1)", ppu_branch.own_argument(code))
        self.assertIsNone(ppu_branch.own_argument(code.replace("unsigned int x0", "char *x0")))

    def test_an_argument_a_loop_reads(self):
        code = self.written("int x0;", "x0 = p1;", "do {", "    {callee:20000}(p1);",
                            "    x0--;", "} while (x0 != 0);", "return 0;")
        self.assertIsNone(ppu_branch.own_argument(code))

    def test_a_subtraction(self):
        code = self.written("return ((p1 + 4) + -0x2710);")
        self.assertEqual(ppu_branch.subtracted(code), self.written("return ((p1 + 4) - 0x2710);"))
        self.assertIsNone(ppu_branch.subtracted(self.written("return (p1 + 4);")))

    def test_a_sum_read_twice(self):
        code = self.written("int v1 = *(int const *)p0;", "if ((p1 + v1) > 3) {",
                            "    {callee:20000}((p1 + v1));", "}", "return 0;")
        self.assertEqual(ppu_branch.summed(code), self.written(
            "int v1 = *(int const *)p0;", "int s0 = p1 + v1;", "if (s0 > 3) {",
            "    {callee:20000}(s0);", "}", "return 0;"))
        # one of its terms changes, or it is not in reach of every use
        self.assertIsNone(ppu_branch.summed(code.replace("return 0;", "p1 = 0;")))
        self.assertIsNone(ppu_branch.summed(self.written(
            "if (p1 != 0) {", "    {callee:20000}((p1 + 4));", "}", "return (p1 + 4);")))

    def test_blocks_that_name_their_locals_otherwise(self):
        code = self.written("if (p1 != 0) {", "    {callee:20000}(p0);",
                            "    int v0 = *(int const *)p0;", "    {callee:30000}(v0);", "} else {",
                            "    int v1 = *(int const *)p0;", "    {callee:30000}(v1);", "}",
                            "return 0;")
        self.assertIsNone(ppu_branch.hoisted(code))
        self.assertEqual(ppu_branch.hoisted(code, True), self.written(
            "if (p1 != 0) {", "    {callee:20000}(p0);", "}", "int v0 = *(int const *)p0;",
            "{callee:30000}(v0);", "return 0;"))
        # a local of before, not of the block
        self.assertFalse(ppu_branch.same_but_names(["f(v0);"], ["f(v1);"]))

    def test_a_local_only_the_second_test_reads(self):
        code = self.written("if (p0 != 0) {", "    char *v0 = *(char *const *)p0;",
                            "    int r1 = {callee:20000}(v0);", "    if (r1 == 0) {",
                            "        {callee:30000}(1);", "    }", "} else {",
                            "    {callee:30000}(1);", "}", "return 0;")
        self.assertIsNone(ppu_branch.asserted(code))
        self.assertIn("    if (p0 == 0 || {callee:20000}((*(char *const *)p0)) == 0) {\n",
                      ppu_branch.asserted(code, True))


class Hoisted(unittest.TestCase):
    """The statements both sides of an `if` end with, written once."""

    CODE = "\n".join([
        "int {fn}(int p0)",
        "{",
        "    int r0 = {callee:100}(p0);",
        "    if (r0 == 0) {",
        "        {callee:200}(p0);",
        "        {callee:300}(p0, r0);",
        "    } else {",
        "        if (p0 != 0) {",
        "            {callee:400}(p0);",
        "        }",
        "        {callee:300}(p0, r0);",
        "    }",
        "    return 1;",
        "}"])

    def test_the_shared_tail_follows_the_if(self):
        lines = ppu_branch.hoisted(self.CODE).split("\n")
        self.assertEqual(lines[3:12], [
            "    if (r0 == 0) {",
            "        {callee:200}(p0);",
            "    } else {",
            "        if (p0 != 0) {",
            "            {callee:400}(p0);",
            "        }",
            "    }",
            "    {callee:300}(p0, r0);",
            "    return 1;"])

    def test_an_empty_side_drops_the_else(self):
        code = self.CODE.replace("        if (p0 != 0) {\n            {callee:400}(p0);\n"
                                 "        }\n", "")
        self.assertIn("        {callee:200}(p0);\n    }\n    {callee:300}(p0, r0);",
                      ppu_branch.hoisted(code))

    def test_nothing_to_hoist(self):
        self.assertIsNone(ppu_branch.hoisted(self.CODE.replace("(p0, r0);\n    } else",
                                                               "(r0);\n    } else")))
        # the first side would be left empty: the other order writes it
        code = self.CODE.replace("        {callee:200}(p0);\n", "", 1)
        self.assertIsNone(ppu_branch.hoisted(code))


class Sequential(unittest.TestCase):
    """Two tests of one parameter against two constants, one after the
    other."""

    CODE = "\n".join([
        "void {fn}(int p0, int p1)",
        "{",
        "    if (p0 != 1) {",
        "        if (p0 == 0 && p1 == 0xffff) {",
        "            {callee:300}(p1);",
        "        }",
        "    } else {",
        "        if (p1 == 0xffff) {",
        "            {callee:100}(p1);",
        "            {callee:200}(p1);",
        "        }",
        "    }",
        "}"])

    def test_the_side_of_the_first_constant_comes_first(self):
        self.assertEqual(ppu_branch.sequential(self.CODE).split("\n")[2:10], [
            "    if (p0 == 1 && p1 == 0xffff) {",
            "        {callee:100}(p1);",
            "        {callee:200}(p1);",
            "    }",
            "    if (p0 == 0 && p1 == 0xffff) {",
            "        {callee:300}(p1);",
            "    }",
            "}"])

    def test_a_side_of_several_statements_keeps_its_own_test(self):
        code = self.CODE.replace("        if (p1 == 0xffff) {\n            {callee:100}(p1);\n"
                                 "            {callee:200}(p1);\n        }\n",
                                 "        {callee:100}(p1);\n        {callee:200}(p1);\n")
        self.assertIn("    if (p0 == 1) {\n        {callee:100}(p1);\n        {callee:200}(p1);\n"
                      "    }\n    if (p0 == 0 && p1 == 0xffff) {", ppu_branch.sequential(code))

    def test_no_second_test_of_the_parameter(self):
        self.assertIsNone(ppu_branch.sequential(self.CODE.replace("p0 == 0 &&", "p1 == 2 &&")))
        self.assertIsNone(ppu_branch.sequential(self.CODE.replace("p0 == 0 &&", "p0 == 1 &&")))
        # the first side changes the parameter the second one tests
        self.assertIsNone(ppu_branch.sequential(self.CODE.replace("{callee:200}(p1);",
                                                                  "p0 = {callee:200}(p1);")))


class Failed(unittest.TestCase):
    """A chain of tests that fail into one block, as one value that jumps
    to the block at the end of the function."""

    CODE = "\n".join([
        "int {fn}(int p0)",
        "{",
        "    char l0[16];",
        "    int r0 = {callee:100}(p0, 1, l0);",
        "    if (r0 == 0) {",
        "        {callee:900}(p0, l0);",
        "        return 0;",
        "    } else {",
        "        int r2 = {callee:200}(p0, 2, l0);",
        "        if (r2 != 0) {",
        "            char *r3 = {callee:300}(p0, 1, 0);",
        "            if (r3 != 0) {",
        "                {callee:400}(*(unsigned int const *)(r3 + 0x0));",
        "                return 1;",
        "            } else {",
        "                {callee:900}(p0, 0);",
        "                return 0;",
        "            }",
        "        } else {",
        "            {callee:900}(p0, l0);",
        "            return 0;",
        "        }",
        "    }",
        "}"])

    def test_the_failure_comes_once_at_the_end(self):
        self.assertEqual(ppu_branch.failed(self.CODE).split("\n")[2:], [
            "    char l0[16];",
            "    _Bool c0 = {callee:100}(p0, 1, l0) == 0 || {callee:200}(p0, 2, l0) == 0;",
            "    if (c0)",
            "        goto e0;",
            "    {",
            "        char *r3 = {callee:300}(p0, 1, 0);",
            "        if (r3 != 0) {",
            "            {callee:400}(*(unsigned int const *)(r3 + 0x0));",
            "            return 1;",
            "        } else {",
            "            {callee:900}(p0, 0);",
            "            return 0;",
            "        }",
            "    }",
            "e0:",
            "    {callee:900}(p0, l0);",
            "    return 0;",
            "}"])

    def test_either_side_may_fail(self):
        # the first test written the other way round gives the same chain
        code = self.CODE.replace(
            "    if (r0 == 0) {\n        {callee:900}(p0, l0);\n        return 0;\n"
            "    } else {\n", "    if (r0 != 0) {\n").replace(
            "        }\n    }\n}", "        }\n    } else {\n        {callee:900}(p0, l0);\n"
            "        return 0;\n    }\n}")
        self.assertNotEqual(code, self.CODE)
        self.assertEqual(ppu_branch.failed(code), ppu_branch.failed(self.CODE))

    def test_a_void_function_returns_before_the_failure(self):
        code = self.CODE.replace("int {fn}", "void {fn}").replace("return 1;", "").replace(
            "return 0;", "")
        code = "\n".join(line for line in code.split("\n") if line.strip())
        lines = ppu_branch.failed(code).split("\n")
        self.assertEqual(lines[lines.index("e0:") - 2:], [
            "    }", "    return;", "e0:", "    {callee:900}(p0, l0);", "}"])

    def test_a_block_that_declares_a_variable_is_in_braces(self):
        # C has no declaration right after a label
        code = self.CODE.replace("{callee:900}(p0, l0);\n        return 0;",
                                 "int r9 = {callee:900}(p0);\n        return r9;").replace(
            "{callee:900}(p0, l0);\n            return 0;",
            "int r9 = {callee:900}(p0);\n            return r9;")
        lines = ppu_branch.failed(code).split("\n")
        self.assertEqual(lines[lines.index("e0:"):], [
            "e0:", "    {", "        int r9 = {callee:900}(p0);", "        return r9;", "    }", "}"])

    def test_no_chain(self):
        # the failing blocks differ
        self.assertIsNone(ppu_branch.failed(self.CODE.replace(
            "            {callee:900}(p0, l0);", "            {callee:800}(p0, l0);")))
        # one test only
        self.assertIsNone(ppu_branch.failed("\n".join([
            "int {fn}(int p0)",
            "{",
            "    int r0 = {callee:100}(p0);",
            "    if (r0 == 0) {",
            "        {callee:900}(p0);",
            "        return 0;",
            "    } else {",
            "        {callee:400}(p0);",
            "        return 1;",
            "    }",
            "}"])))
        # a result the code uses again cannot be tested in the value
        self.assertIsNone(ppu_branch.failed(self.CODE.replace("(p0, 1, 0)", "(r2, 1, 0)")))


class Termed(unittest.TestCase):
    """The tests an `if` joins with `&&` or `||`, held first in a
    `_Bool`."""

    CODE = "\n".join([
        "int {fn}(char *p0)",
        "{",
        "    int r0 = {callee:100}(p0);",
        "    if (*(unsigned char const *)(p0 + 0x10) != 0 && r0 != 7) {",
        "        return {callee:200}(p0);",
        "    } else {",
        "        if (f(p0, (1 && 2))) {",
        "            return 1;",
        "        }",
        "        return 0;",
        "    }",
        "}"])

    def test_each_joined_condition_is_a_value(self):
        lines = ppu_branch.termed(self.CODE).split("\n")
        self.assertEqual(lines[3:5], [
            "    _Bool t0 = *(unsigned char const *)(p0 + 0x10) != 0 && r0 != 7;",
            "    if (t0) {"])
        # a `&&` inside parentheses joins nothing at the `if`
        self.assertIn("        if (f(p0, (1 && 2))) {", lines)

    def test_no_joined_condition(self):
        self.assertIsNone(ppu_branch.termed(self.CODE.replace(" && r0 != 7", "")))


class Worded(unittest.TestCase):
    """A word the code loads and hands on whole, as a structure of one
    word passed by value."""

    CODE = "\n".join([
        "extern char *{callee:200}(int);",
        "extern void {callee:300}(unsigned int, unsigned int);",
        "",
        "void {fn}(int p0)",
        "{",
        "    char *r0 = {callee:200}(p0);",
        "    unsigned int v0 = *(unsigned int const *)(r0 + 0x4);",
        "    char *r1 = {callee:200}(p0);",
        "    {callee:300}(v0, *(unsigned int const *)(r1 + 0x0));",
        "}",
        ""])

    def test_the_copied_word_is_a_structure(self):
        code = ppu_branch.worded(self.CODE, {(0x300, 0)})
        self.assertEqual(code.split("\n")[:5], [
            "struct {fn}_word {", "    unsigned int w;", "};", "", "extern char *{callee:200}(int);"])
        self.assertIn("extern void {callee:300}(struct {fn}_word, unsigned int);", code)
        self.assertIn("    struct {fn}_word v0 = *(struct {fn}_word const *)(r0 + 0x4);", code)
        self.assertIn("    {callee:300}(v0, *(unsigned int const *)(r1 + 0x0));", code)

    def test_a_load_in_the_call(self):
        code = ppu_branch.worded(self.CODE, {(0x300, 1)})
        self.assertIn("extern void {callee:300}(unsigned int, struct {fn}_word);", code)
        self.assertIn("    {callee:300}(v0, *(struct {fn}_word const *)(r1 + 0x0));", code)

    def test_nothing_to_pass_whole(self):
        # a variable the code reads elsewhere too
        self.assertIsNone(ppu_branch.worded(self.CODE.replace(
            "    char *r1 = {callee:200}(p0);", "    char *r1 = {callee:200}(v0);"), {(0x300, 0)}))
        # a value that is not a load
        self.assertIsNone(ppu_branch.worded(self.CODE.replace("(v0, *(", "(p0, *("),
                                            {(0x300, 0)}))
        # no copy, or one to a call through a pointer
        self.assertIsNone(ppu_branch.worded(self.CODE, set()))
        self.assertIsNone(ppu_branch.worded(self.CODE, {(None, 0)}))


class Paired(unittest.TestCase):
    """Two words that lie next to each other, handed on in one register,
    as a structure of the two passed by value."""

    CODE = "\n".join([
        "extern char *{callee:200}(int, int);",
        "extern void {callee:300}(int, unsigned int);",
        "",
        "void {fn}(int p0)",
        "{",
        "    char *r0 = {callee:200}(p0, 1);",
        "    unsigned int v0 = *(unsigned int const *)(r0 + 0x0);",
        "    unsigned int v1 = *(unsigned int const *)(r0 + 0x4);",
        "    char *r1 = {callee:200}(p0, 2);",
        "    {callee:300}((v1 | ((unsigned long long)v0 << 32)), 7);",
        "}",
        ""])
    # the same, with the two words on the stack too
    KEPT = "\n".join([
        "struct {fn}_u0 {",
        "    unsigned int f_0;",
        "    unsigned int f_4;",
        "};",
        "",
        "extern char *{callee:200}(int, int);",
        "extern void {callee:300}(int, unsigned int);",
        "",
        "void {fn}(int p0)",
        "{",
        "    struct {fn}_u0 u0;",
        "    char *r0 = {callee:200}(p0, 1);",
        "    unsigned int v0 = *(unsigned int const *)(r0 + 0x0);",
        "    unsigned int v1 = *(unsigned int const *)(r0 + 0x4);",
        "    char *r1 = {callee:200}(p0, 2);",
        "    u0.f_4 = v1;",
        "    u0.f_0 = v0;",
        "    {callee:300}((v1 | ((unsigned long long)v0 << 32)), *(unsigned int const *)(r1 + 0x0));",
        "}",
        ""])

    def test_the_two_words_are_a_structure(self):
        self.assertEqual(ppu_branch.paired(self.CODE).split("\n"), [
            "struct {fn}_pair {",
            "    unsigned int f_0;",
            "    unsigned int f_4;",
            "};",
            "",
            "extern char *{callee:200}(int, int);",
            "extern void {callee:300}(struct {fn}_pair, unsigned int);",
            "",
            "void {fn}(int p0)",
            "{",
            "    char *r0 = {callee:200}(p0, 1);",
            "    char *r1 = {callee:200}(p0, 2);",
            "    {callee:300}(*(struct {fn}_pair const *)(r0 + 0x0), 7);",
            "}",
            ""])

    def test_the_words_on_the_stack_are_a_copy(self):
        self.assertEqual(ppu_branch.paired(self.KEPT).split("\n"), [
            "struct {fn}_pair {",
            "    unsigned int f_0;",
            "    unsigned int f_4;",
            "};",
            "",
            "struct {fn}_word {",
            "    unsigned int w;",
            "};",
            "",
            "extern char *{callee:200}(int, int);",
            "extern void {callee:300}(struct {fn}_pair, struct {fn}_word);",
            "",
            "void {fn}(int p0)",
            "{",
            "    char *r0 = {callee:200}(p0, 1);",
            "    struct {fn}_pair w0 = *(struct {fn}_pair const *)(r0 + 0x0);",
            "    char *r1 = {callee:200}(p0, 2);",
            "    struct {fn}_word t0 = *(struct {fn}_word const *)(r1 + 0x0);",
            "    struct {fn}_pair w1 = w0;",
            "    {callee:300}(w1, t0);",
            "}",
            ""])

    def test_no_structure(self):
        # the words do not lie next to each other
        self.assertIsNone(ppu_branch.paired(self.CODE.replace("(r0 + 0x4)", "(r0 + 0x8)")))
        # they are read from two objects
        self.assertIsNone(ppu_branch.paired(self.CODE.replace("(r0 + 0x4)", "(p0 + 0x4)")))
        # the code reads one of them alone too
        self.assertIsNone(ppu_branch.paired(self.CODE.replace(", 7);", ", v0);")))
        # nothing is handed on in one register
        self.assertIsNone(ppu_branch.paired(self.CODE.replace(
            "(v1 | ((unsigned long long)v0 << 32))", "v1")))


class Returned(unittest.TestCase):
    """A local one callee fills through its first argument, as the
    structure that callee returns."""

    CODE = "\n".join([
        "extern void {callee:200}(unsigned int *, char *);",
        "extern void {callee:300}(unsigned int);",
        "",
        "void {fn}(char *p0)",
        "{",
        "    unsigned int l0;",
        "    {callee:200}(&l0, p0);",
        "    {callee:300}(l0);",
        "}",
        ""])

    def test_a_word_the_callee_fills(self):
        self.assertEqual(ppu_branch.returned(self.CODE).split("\n"), [
            "struct {fn}_l0 {",
            "    unsigned int f_0;",
            "};",
            "",
            "extern struct {fn}_l0 {callee:200}(char *);",
            "extern void {callee:300}(unsigned int);",
            "",
            "void {fn}(char *p0)",
            "{",
            "    struct {fn}_l0 l0;",
            "    l0 = {callee:200}(p0);",
            "    {callee:300}(l0.f_0);",
            "}",
            ""])

    def test_a_structure_without_the_room_after_it(self):
        code = "struct {fn}_l0 {\n    unsigned int f_0;\n    char pad_4[12];\n};\n\n" + \
            self.CODE.replace("unsigned int *", "struct {fn}_l0 *").replace(
                "    unsigned int l0;", "    struct {fn}_l0 l0;").replace("(l0)", "(l0.f_0)")
        self.assertEqual(ppu_branch.returned(code), ppu_branch.returned(self.CODE))

    def test_no_returned_structure(self):
        # the code writes the local itself
        self.assertIsNone(ppu_branch.returned(self.CODE.replace(
            "    {callee:200}(&", "    l0 = 0;\n    {callee:200}(&")))
        # another callee takes its address
        self.assertIsNone(ppu_branch.returned(self.CODE.replace("300}(l0)", "300}(&l0)")))
        # nothing reads it
        self.assertIsNone(ppu_branch.returned(self.CODE.replace("300}(l0)", "300}(0)")))
        # the callee's result is read: it returns something else
        self.assertIsNone(ppu_branch.returned(self.CODE.replace(
            "    {callee:200}(&", "    int r0 = {callee:200}(&")))


class SharedFields(unittest.TestCase):
    """Fields the code reaches as more than one type."""

    def test_the_type_the_uses_agree_on(self):
        shared, zero = ppu_branch.shared_field, ppu_branch.ZERO
        # a store of 0 fits any word
        self.assertEqual(shared(8, [(8, "float"), (8, zero)]), ("float", {}))
        self.assertEqual(shared(8, [(8, zero)]), ("unsigned int", {}))
        self.assertEqual(shared(8, [(8, "ptr"), (8, "unsigned int")]), ("ptr", {}))
        # but no halfword
        self.assertIsNone(shared(8, [(8, "unsigned short"), (8, zero)]))

    def test_a_record_and_its_floats_are_one_field(self):
        record = ppu_lift.RECORD
        kind, said = ppu_branch.shared_field(16, [(16, record), (20, "float"), (28, ppu_branch.ZERO)])
        self.assertEqual(kind, ppu_lift.VEC4)
        self.assertEqual(said, {(20, "float"): "f_10.y", (28, ppu_branch.ZERO): "f_10.w"})

    def test_a_union_when_they_do_not(self):
        kind, said = ppu_branch.shared_field(8, [(8, "unsigned int"), (8, "float")])
        self.assertEqual(kind[0], "union")
        self.assertEqual(sorted(t for _m, t, _n in kind[1]), ["float", "unsigned int"])
        self.assertEqual(len(set(said.values())), 2)
        # the second byte of a word: the second element of the bytes
        kind, said = ppu_branch.shared_field(8, [(8, "unsigned int"), (9, "unsigned char")])
        letter = next(m for m, t, n in kind[1] if t == "unsigned char" and n == 2)
        self.assertEqual(said[(9, "unsigned char")], "f_8.%s[1]" % letter)

    def test_the_groups_that_share_bytes(self):
        self.assertEqual(ppu_branch.clusters({0: {"unsigned int"}, 2: {"unsigned short"},
                                              4: {"float"}}),
                         [(0, [(0, "unsigned int"), (2, "unsigned short")]), (4, [(4, "float")])])
        self.assertIsNone(ppu_branch.clusters({2: {"unsigned int"}}))   # off its alignment

    def test_the_variants_of_a_function_that_shares_bytes(self):
        rows = program("lfs f0,8(r3)", "lfs f13,4(r3)", "fcmpu cr7,f0,f13",
                       ("beq cr7,0x18", lambda at: bc(at, ADDRESS + 0x18, True, CR7_EQ)),
                       "li r0,0", "stw r0,8(r3)", "blr")
        _fn, cs = codes(rows)
        self.assertIn("    float f_4;\n    float f_8;\n", cs[0])
        self.assertIn("p0->f_8 = 0;", cs[0])
        rows = program("lwz r0,8(r3)", "cmpwi cr7,r0,0",
                       ("beq cr7,0x14", lambda at: bc(at, ADDRESS + 0x14, True, CR7_EQ)),
                       "lfs f0,8(r3)", "stfs f0,4(r3)", "blr")
        _fn, cs = codes(rows)
        self.assertIn("    union {\n", cs[0])
        self.assertRegex(cs[0], r"p0->f_4 = p0->f_8\.\w;")


class ByteSums(unittest.TestCase):
    CODE = ("struct {fn}_s0 {\n    unsigned int f_0;\n    struct {fn}_s0 *f_4;\n};\n\n"
            "char *{fn}(struct {fn}_s0 *p0, char *p1, int p2)\n{\n    return %s;\n}\n")

    def sums(self, text):
        out = ppu_branch.byte_sums(self.CODE % text)
        return re.search(r"return (.*);", out).group(1)

    def test_bytes_added_to_a_structure(self):
        self.assertEqual(self.sums("(p0 + 0x10)"), "((char *)p0 + 0x10)")
        self.assertEqual(self.sums("(p0->f_4 + 0x8)"), "((char *)p0->f_4 + 0x8)")
        self.assertEqual(self.sums("((p2 << 2) + p0)"), "((p2 << 2) + (char *)p0)")

    def test_what_counts_in_bytes_already(self):
        for text in ("(p1 + 0x10)", "((char *)p0 + 0x10)", "(p0->f_0 + p2)",
                     "((unsigned int)p0 + 1)"):
            self.assertEqual(self.sums(text), text)


class Pointed(unittest.TestCase):
    CODE = ("extern void {callee:200}(%s);\n\nvoid {fn}(unsigned int p0)\n{\n"
            "    if (p0 != 0) {\n        {callee:200}(p0);\n    }\n}\n")

    def test_the_type_of_the_callee(self):
        text = ppu_branch.pointed(self.CODE % "char *")
        self.assertIn("void {fn}(char *p0)", text)
        self.assertIsNone(ppu_branch.pointed(self.CODE % "unsigned int"))

    def test_a_word_tested_and_passed(self):
        text = ppu_branch.pointed(self.CODE % "unsigned int", "passed")
        self.assertIn("extern void {callee:200}(char *);", text)
        self.assertIn("void {fn}(char *p0)", text)
        # tested, whatever it is passed to
        text = ppu_branch.pointed(self.CODE % "unsigned int", "every")
        self.assertIn("void {fn}(char *p0)", text)

    def test_no_pointer_in_an_integer_operation(self):
        code = (self.CODE % "char *").replace("        {callee", "        p0 = p0 & 3;\n        {callee")
        self.assertIsNone(ppu_branch.pointed(code))


class DeclaredResults(unittest.TestCase):
    def test_a_result_read_after_its_block(self):
        lines = ["    if (p0 != 0) {", "        unsigned int r0 = {callee:200}(p0);",
                 "    } else {", "        unsigned int r0 = {callee:300}(p0);", "    }",
                 "    return r0;"]
        self.assertEqual(ppu_branch.declare_results(list(lines)),
                         ["    unsigned int r0;", "    if (p0 != 0) {",
                          "        r0 = {callee:200}(p0);", "    } else {",
                          "        r0 = {callee:300}(p0);", "    }", "    return r0;"])
        # read in its own block, it stays there
        self.assertEqual(ppu_branch.declare_results(lines[:2] + ["        return r0;", "    }"]),
                         lines[:2] + ["        return r0;", "    }"])
        lines[3] = "        float r0 = {callee:300}(p0);"
        self.assertRaises(ppu_branch.Unknown, ppu_branch.declare_results, lines)


class Lookup(unittest.TestCase):
    """The entry a handle names, an inline routine of the game read back
    as one call (ppu_inline.py)."""
    TABLE = 0x300000

    class Target(FakeTarget):
        bases = {ADDRESS: 0x200000}
        elf = SimpleNamespace(segment_for=lambda a: SimpleNamespace(vaddr=0x300000, filesz=0),
                              read_vaddr=lambda a, n: bytes(n))

        def entry(self, slot, size=4):
            return Lookup.TABLE

        def file_toc(self, value):
            return None

    def rows(self, *end, shift="7", mask="24", either="or r7,r7,r12"):
        return program(
            "lwz r9,16(r2)", "clrlwi r8,r3,16", "lwz r7,16(r9)", "cmplw cr7,r7,r8",
            "rlwinm r10,r8,9,0,22", "rlwinm r11,r8,%s,0,%s" % (shift, mask), "subf r10,r11,r10",
            "li r6,0", ("blt cr7,0x48", lambda at: bc(at, ADDRESS + 0x48, True, CR7_LT)),
            "lwz r5,0(r9)", "add r4,r10,r5", "clrldi r12,r4,32", "lwz r0,100(r12)",
            "subf r12,r0,r3", "subf r7,r3,r0", either, "srawi r7,r7,31",
            "andc r6,r4,r7", *(end or ("clrldi r3,r6,32", "blr")))

    def found(self, rows):
        return [t for _w, t in ppu_inline.lookups(rows) if t.startswith(ppu_inline.FIND)]

    def test_the_rows_become_one(self):
        rows = self.rows()
        out = ppu_inline.lookups(rows)
        self.assertEqual(len(out), len(rows))
        self.assertEqual(self.found(rows), ["?find r100,r3,r200,16,0,100,384,0"])
        # the test of the index is the routine's own
        self.assertFalse([t for _w, t in out if t.startswith(("cmplw", "blt", "andc"))])

    def test_the_order_of_the_differences(self):
        """`subf x,a,b` is b - a: the handle less the entry's comes first."""
        self.assertEqual(self.found(self.rows(either="or r7,r12,r7")),
                         ["?find r100,r3,r200,16,0,100,384,1"])

    def test_the_size_of_an_entry(self):
        self.assertEqual(self.found(self.rows(shift="6", mask="25")),
                         ["?find r100,r3,r200,16,0,100,448,0"])

    def test_a_value_read_elsewhere_too_is_not_the_routines(self):
        rows = self.rows("add r3,r6,r7", "clrldi r3,r3,32", "blr")
        self.assertEqual(ppu_inline.lookups(rows), rows)

    def test_the_text(self):
        _fn, variants = ppu_branch.lift_variants(self.rows("lwz r3,64(r6)", "blr"), ADDRESS,
                                                 self.Target())
        found = [c for _k, _f, c in variants if "{fn}_find(" in c]
        self.assertTrue(found)
        for c in found:
            self.assertIn("static inline char *{fn}_find(unsigned int h)\n", c)
            self.assertIn("extern struct {fn}_table g_00300000[];", c)
            self.assertIn("    char pad_0[0x64];\n    unsigned int f_64;\n    char pad_68[0x118];", c)
            self.assertIn("& ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31)", c)
            self.assertEqual(c.count("{fn}_find("), 2)



if __name__ == "__main__":
    unittest.main()
