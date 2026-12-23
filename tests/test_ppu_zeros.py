import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_zeros  # noqa: E402


def rows(*texts):
    """The listing of a function, with words that go to the next row."""
    ways = {"bl": 0x48000001, "blr": 0x4E800020}
    return [(ways.get(t.split(" ")[0], 0x60000000), t) for t in texts]


def marked(ways):
    return [[t for _w, t in way if t.startswith("stwf")] for way in ways]


class FloatZerosTest(unittest.TestCase):
    def test_one_register_is_no_float(self):
        self.assertEqual([], ppu_zeros.float_zeros(rows(
            "li r0,0", "stw r0,4(r3)", "stw r0,8(r3)", "blr")))

    def test_two_registers_at_once(self):
        ways = ppu_zeros.float_zeros(rows(
            "li r0,0", "li r9,0", "stw r0,4(r3)", "stw r9,8(r3)", "blr"))
        self.assertEqual([["stwf r0,4(r3)"], ["stwf r9,8(r3)"]], marked(ways))

    def test_the_one_next_to_a_float_first(self):
        ways = ppu_zeros.float_zeros(rows(
            "li r0,0", "li r9,0", "stw r0,4(r3)", "stw r9,0x20(r3)", "stfs f1,0x24(r3)", "blr"))
        self.assertEqual(["stwf r9,0x20(r3)"], marked(ways)[0])

    def test_a_zero_with_another_use_is_an_integer(self):
        ways = ppu_zeros.float_zeros(rows(
            "li r0,0", "li r9,0", "stw r0,4(r3)", "stb r0,1(r3)", "stw r9,8(r3)", "blr"))
        self.assertEqual([["stwf r9,8(r3)"]], marked(ways))

    def test_one_after_the_other(self):
        """A register filled again once the first is no longer read holds
        the same zero."""
        self.assertEqual([], ppu_zeros.float_zeros(rows(
            "li r0,0", "stw r0,4(r31)", "bl 0x100", "li r9,0", "stw r9,8(r31)", "blr")))

    def test_a_local_is_left(self):
        self.assertEqual([], ppu_zeros.float_zeros(rows(
            "li r0,0", "li r9,0", "stw r0,112(r1)", "stw r9,116(r1)", "blr")))

    def test_the_rows_stay(self):
        given = rows("li r0,0", "li r9,0", "stw r0,4(r3)", "stw r9,8(r3)", "blr")
        for way in ppu_zeros.float_zeros(given):
            self.assertEqual([w for w, _t in given], [w for w, _t in way])
            self.assertEqual(len(given), len(way))


if __name__ == "__main__":
    unittest.main()
