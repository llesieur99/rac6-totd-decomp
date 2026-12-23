"""Tests for tools/ppu_pure.py, the routines the compiler finds pure, and for
the C the lifter writes at their calls.

Every instruction here is written for the test: generic PowerPC, no byte of
the game.
"""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_lift  # noqa: E402
import ppu_pure  # noqa: E402
from ppu_lift import Node  # noqa: E402

A, B = 0x10000, 0x10100
BLR = (0x4E800020, "blr")
NOP = (0x60000000, "nop")


def bl(at, target):
    return 0x48000001 | ((target - at) & 0x03FFFFFC), "bl 0x%x" % target


def bne(at, target):
    return 0x409E0000 | ((target - at) & 0xFFFC), "bne cr7,0x%x" % target


def found(**routines):
    return ppu_pure.found({k: rows for k, rows in routines.items()})


class FoundTest(unittest.TestCase):
    def one(self, *rows):
        return found(**{"%X" % A: list(rows)}).get(A)

    def test_a_routine_that_reads_memory_is_pure(self):
        self.assertEqual(self.one((0, "lwz r3,0(r3)"), BLR), "pure")

    def test_one_that_reads_none_is_constant(self):
        self.assertEqual(self.one((0, "add r3,r3,r4"), BLR), "const")
        # its own frame, and a constant of the TOC, are no memory
        self.assertEqual(self.one((0, "stw r3,-16(r1)"), (0, "lfs f0,8(r2)"),
                                  (0, "lwz r3,-16(r1)"), BLR), "const")
        # the address of an object is
        self.assertEqual(self.one((0, "lwz r3,8(r2)"), BLR), "pure")

    def test_what_makes_it_neither(self):
        for text in ("stw r4,0(r3)", "sync", "sc", "lwarx r3,0,r4", "bctrl", "dcbt 0,r3"):
            self.assertIsNone(self.one((0, text), BLR), text)

    def test_a_loop(self):
        self.assertIsNone(self.one((0, "lwz r3,0(r3)"), (0, "cmpwi cr7,r3,0"),
                                   bne(A + 8, A), BLR))
        # a branch backwards to a block two paths share is no loop
        rows = [(0, "cmpwi cr7,r3,0"), bne(A + 4, A + 16), (0, "li r3,0"), BLR,
                (0, "li r3,1"), (0x48000000 | (-12 & 0x03FFFFFC), "b 0x1000c")]
        self.assertFalse(ppu_pure.loops(rows))

    def test_a_routine_is_what_it_calls(self):
        caller = [bl(A, B), BLR]
        self.assertEqual(found(**{"%X" % A: caller, "%X" % B: [(0, "lwz r3,0(r3)"), BLR]}),
                         {A: "pure", B: "pure"})
        self.assertEqual(found(**{"%X" % A: caller, "%X" % B: [(0, "stw r3,0(r3)"), BLR]}), {})
        # a call the linker may change reaches a routine of another file
        self.assertEqual(found(**{"%X" % A: [bl(A, B), NOP, BLR],
                                  "%X" % B: [(0, "lwz r3,0(r3)"), BLR]}), {B: "pure"})


class ResultTest(unittest.TestCase):
    def test_the_type_of_the_result(self):
        self.assertEqual(ppu_pure.result([(0, "extsw r3,r0"), BLR]), "int")
        self.assertEqual(ppu_pure.result([(0, "lwz r3,4(r3)"), BLR]), "unsigned int")
        self.assertEqual(ppu_pure.result([(0, "clrldi r3,r9,32"), BLR]), "unsigned int")
        self.assertIsNone(ppu_pure.result([(0, "mr r3,r9"), BLR]))

    def test_every_return_says_the_same(self):
        self.assertIsNone(ppu_pure.result([(0, "extsw r3,r0"), (0, "beqlr"),
                                           (0, "lwz r3,4(r3)"), BLR]))


FIND = ('extern struct {fn}_s0 *{callee:20000}(char *) __attribute__((visibility("hidden"))) '
        "__attribute__((pure));\n")
CODE = """struct {fn}_s0 {
    unsigned int f_0;
};

""" + FIND + """extern void {callee:30000}(unsigned int);

void {fn}(unsigned int p0)
{
    struct {fn}_s0 *r0 = {callee:20000}(&p0);
    if (r0 == 0) {
        {callee:30000}(1);
    }
    struct {fn}_s0 *r2 = {callee:20000}(&p0);
    {callee:30000}(r2->f_0);
}
"""


def call(first, target=0x20000):
    return {"target": target, "fnptr": None, "snap": {0: first}}


class InlineTest(unittest.TestCase):
    """The inline functions a caller reaches a pure routine through."""
    HOME, CUT = Node("AP", 0), Node("Z", Node("AP", 0))

    def test_the_test_of_a_result(self):
        code = ppu_lift.validated(CODE)
        self.assertIn("static inline _Bool {callee:20000}_valid(char *h)\n{\n"
                      "    return {callee:20000}(h) != 0;\n}\n\nvoid {fn}(", code)
        self.assertIn("    if (!{callee:20000}_valid(&p0)) {\n", code)
        # the first result had no other use, the second is not tested
        self.assertNotIn("r0", code)
        self.assertIn("*r2 = {callee:20000}(&p0);", code)

    def test_no_test_no_function(self):
        self.assertIsNone(ppu_lift.validated(CODE.replace("r0 == 0", "p0 == 0")))
        self.assertIsNone(ppu_lift.validated(CODE.replace(" __attribute__((pure))", "")))

    def test_an_address_cut_to_32_bits_came_through_a_parameter(self):
        code = ppu_lift.accessed(CODE, [call(self.CUT), call(None, 0x30000), call(self.HOME)])
        self.assertIn("static inline struct {fn}_s0 *{callee:20000}_get(unsigned int *h)\n{\n"
                      "    return {callee:20000}(h);\n}\n", code)
        self.assertIn("*r0 = {callee:20000}_get(&p0);", code)
        self.assertIn("*r2 = {callee:20000}(&p0);", code)
        # the routine takes the address as it is: a conversion would cut it
        self.assertIn("{callee:20000}(unsigned int *) __attribute__", code)

    def test_no_address_is_cut(self):
        self.assertIsNone(ppu_lift.accessed(CODE, [call(self.HOME), call(self.HOME)]))
        self.assertIsNone(ppu_lift.accessed(CODE, [call(self.CUT)]))    # another count of calls

    def test_both(self):
        code = ppu_lift.validated(ppu_lift.accessed(CODE, [call(self.CUT), call(self.CUT)]))
        self.assertIn("if (!{callee:20000}_valid(&p0)) {", code)
        self.assertIn("*r2 = {callee:20000}_get(&p0);", code)
        self.assertEqual(code.count("static inline"), 2)

    def test_the_type_an_address_points_to(self):
        code = "void {fn}(struct {fn}_s0 *p0, unsigned long long p1)\n{\n    char *l0;\n"
        self.assertEqual(ppu_lift.pointee(code, "&p0"), "struct {fn}_s0 **")
        self.assertEqual(ppu_lift.pointee(code, "&p1"), "unsigned long long *")
        self.assertEqual(ppu_lift.pointee(code, "&l0"), "char **")
        self.assertIsNone(ppu_lift.pointee(code, "p1"))


if __name__ == "__main__":
    unittest.main()
