"""Tests for tools/ppu_entries.py, a loop's tests made before it among other
code.

Every instruction here is written for the test: generic PowerPC, no byte of
the game.
"""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import ppu_branch  # noqa: E402
import ppu_entries  # noqa: E402
from test_ppu_branch import ADDRESS, CR6_EQ, CR7_EQ, FakeTarget, bc, program  # noqa: E402


def jump(to, true, bit):
    return lambda at: bc(at, ADDRESS + to, true, bit)


def counted(start="li r9,0", offset="0"):
    """`for (n = 0; p && p->key != k; p = p->next) n++;`: the start of the
    count is among the tests copied before the loop."""
    return program("cmpwi cr7,r3,0", start, ("beq cr7,0x34", jump(0x34, True, CR7_EQ)),
                   "lwz r0,%s(r3)" % offset, "cmpw cr6,r0,r4", ("beq cr6,0x34", jump(0x34, True, CR6_EQ)),
                   "lwz r3,4(r3)", "addi r9,r9,1", "cmpwi cr7,r3,0",
                   ("beq cr7,0x34", jump(0x34, True, CR7_EQ)),
                   "lwz r0,0(r3)", "cmpw cr6,r0,r4", ("bne cr6,0x18", jump(0x18, False, CR6_EQ)),
                   "extsw r3,r9", "blr")


class ValuesTest(unittest.TestCase):
    def test_a_sum_and_its_constant(self):
        a, b = ("reg", "r3"), ("reg", "r4")
        self.assertEqual(ppu_entries.plus(ppu_entries.plus(a, 4), -4), a)
        self.assertEqual(ppu_entries.total(ppu_entries.plus(a, 4), ppu_entries.plus(b, 8)),
                         ppu_entries.total(ppu_entries.plus(b, 12), a))
        self.assertEqual(ppu_entries.total(("const", 4), ("const", 8)), ("const", 12))
        self.assertEqual(ppu_entries.split(ppu_entries.plus(a, 4)), (a, 4))


class FirstRoundTest(unittest.TestCase):
    def test_an_operation_on_numbers_is_done(self):
        self.assertEqual(ppu_entries.reckon(("op", "rlwinm", "", "R", "2", "0", "29", ("const", 5))),
                         ("const", 20))
        self.assertEqual(ppu_entries.reckon(("op", "slw", "", "R", "R", ("const", 1), ("const", 0))),
                         ("const", 1))
        one = ("op", "and", "", "R", "R", ("reg", "r4"), ("const", 1))
        self.assertEqual(ppu_entries.reckon(one), ("op", "clrlwi", "", "R", "31", ("reg", "r4")))

    def test_a_register_the_first_round_starts_with(self):
        value = ("op", "mulli", "", "R", "24", ppu_entries.plus(("reg", "r9"), 1))
        self.assertEqual(ppu_entries.settle(value, {"r9": ("const", 0)}), ("const", 24))
        self.assertEqual(ppu_entries.settle(value, {}), value)

    def test_a_rotation(self):
        self.assertEqual(ppu_entries.rotated(0x80000001, 1, 0, 31), 3)
        self.assertEqual(ppu_entries.rotated(0xFF, 4, 24, 27), 0xF0)


class EnterTest(unittest.TestCase):
    LOOP = ("    char *x1 = p0;\n    int x2 = 0;\n    while (x1 != 0) {\n"
            "        if (*(unsigned int const *)(x1 + 0x0) == p1) {\n            break;\n        }\n"
            "        x1 = *(char *const *)(x1 + 0x4);\n        x2++;\n    }\n    return x2;\n")

    def folded(self, rows):
        _fn, found = ppu_branch.lift_variants(rows, ADDRESS, FakeTarget())
        return [c for k, _f, c in found if k.startswith("folded|")]

    def test_the_start_of_a_count_among_the_tests(self):
        self.assertTrue(any(self.LOOP in c for c in self.folded(counted())))

    def test_a_test_of_another_field_is_no_copy(self):
        self.assertFalse(any("while (x1 != 0)" in c for c in self.folded(counted(offset="8"))))


if __name__ == "__main__":
    unittest.main()
