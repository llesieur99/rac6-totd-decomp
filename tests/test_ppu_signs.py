"""Tests for tools/ppu_signs.py, the mask made of a sign.  Every line is
written for the test: no byte of the game."""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_signs  # noqa: E402


class SignsTest(unittest.TestCase):
    def test_each_mask_is_tried_as_a_word(self):
        code = "    return (p0 - (d & ((d - (long long)(p1)) >> 63)));\n"
        out = ppu_signs.with_signs([("k", "-O2", code)])
        self.assertEqual([k for k, _f, _c in out], ["k", "k|sign"])
        self.assertEqual(out[1][2], "    return (p0 - (d & (int)((d - (long long)(p1)) >> 63)));\n")

    def test_a_mask_already_a_word_and_a_code_without_one(self):
        self.assertEqual(ppu_signs.as_words("x = (int)(d >> 63);"), "x = (int)(d >> 63);")
        self.assertEqual(ppu_signs.with_signs([("k", "-O2", "x = d >> 3;")]), [("k", "-O2", "x = d >> 3;")])


if __name__ == "__main__":
    unittest.main()
