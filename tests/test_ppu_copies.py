"""Tests for tools/ppu_copies.py, the copies of a loop's code before it.

Every instruction here is written for the test: generic PowerPC, no byte of
the game.
"""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import ppu_branch  # noqa: E402
import ppu_copies  # noqa: E402
from test_ppu_branch import ADDRESS, CR6_EQ, CR7_EQ, FakeTarget, bc, program  # noqa: E402


def jump(to, true, bit):
    return lambda at: bc(at, ADDRESS + to, true, bit)


def search(first="r3", key="r0"):
    """`while (p && p->key != k) p = p->next;`, its tests copied before the
    loop; `first` and `key`, the registers of the copy."""
    return program("cmpwi cr7,r3,0", ("beq cr7,0x2c", jump(0x2C, True, CR7_EQ)),
                   "lwz %s,0(%s)" % (key, first), "cmpw cr6,%s,r4" % key,
                   ("beq cr6,0x2c", jump(0x2C, True, CR6_EQ)),
                   "lwz r3,4(r3)", "cmpwi cr7,r3,0", ("beq cr7,0x2c", jump(0x2C, True, CR7_EQ)),
                   "lwz r0,0(r3)", "cmpw cr6,r0,r4", ("bne cr6,0x14", jump(0x14, False, CR6_EQ)),
                   "clrldi r3,r3,32", "blr")


class RowTest(unittest.TestCase):
    def test_what_an_instruction_reads_and_writes(self):
        row = ppu_copies.Row("add r3,r4,r5")
        self.assertEqual((row.reads, row.writes), (["r4", "r5"], ["r3"]))
        row = ppu_copies.Row("stwu r3,8(r4)")
        self.assertEqual((row.reads, row.writes), (["r3", "r4"], ["r4"]))
        row = ppu_copies.Row("cmpwi r3,0")
        self.assertEqual((row.reads, row.writes), (["r3"], ["cr0"]))
        self.assertEqual(ppu_copies.Row("andi. r0,r3,1").writes, ["r0", "cr0"])

    def test_the_shape_leaves_the_registers_out(self):
        self.assertEqual(ppu_copies.Row("lwz r3,4(r5)").shape, ppu_copies.Row("lwz r9,4(r3)").shape)
        self.assertNotEqual(ppu_copies.Row("lwz r3,4(r5)").shape,
                            ppu_copies.Row("lwz r3,8(r5)").shape)

    def test_an_instruction_written_with_other_registers(self):
        self.assertEqual(ppu_copies.again("cmpw cr6,r0,r4", {0: "r9"}), "cmpw cr6,r9,r4")
        self.assertEqual(ppu_copies.again("cmpw r0,r4", {1: "r9"}), "cmpw r0,r9")
        self.assertEqual(ppu_copies.again("mr r9,r3", {0: "r9"}), "nop")


class FoldTest(unittest.TestCase):
    LOOP = ("    char *x1 = p0;\n    while (x1 != 0) {\n"
            "        if (*(unsigned int const *)(x1 + 0x0) == p1) {\n            break;\n        }\n"
            "        x1 = *(char *const *)(x1 + 0x4);\n    }\n    return x1;\n")

    def folded(self, rows):
        _fn, found = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget())
        return [c for k, _f, c in found if k.startswith("folded|")]

    def test_the_tests_before_the_loop_are_the_loops(self):
        self.assertTrue(any(self.LOOP in c for c in self.folded(search())))

    def test_the_copy_uses_other_registers(self):
        self.assertTrue(any(self.LOOP in c for c in self.folded(search(key="r9"))))

    def test_code_that_does_something_else_is_no_copy(self):
        rows = search()
        rows[2] = (0, "lwz r0,8(r3)")       # another field than the loop reads
        self.assertFalse(any(self.LOOP in c for c in self.folded(rows)))

    def test_no_loop(self):
        rows = program("lwz r3,4(r3)", "blr")
        bl = ppu_branch.blocks(rows, ADDRESS, loops=True)
        self.assertFalse(ppu_copies.fold(bl, rows, ADDRESS, ADDRESS, ppu_branch.Block))


if __name__ == "__main__":
    unittest.main()
