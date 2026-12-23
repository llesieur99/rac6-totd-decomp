"""Tests for tools/ppu_signed.py, the bytes the code reads as signed ones.

Every instruction here is written for the test: generic PowerPC, no byte of
the game.
"""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_signed  # noqa: E402

A = 0x10000
BLR = (0x4E800020, "blr")


def beq(at, target):
    return 0x419E0000 | ((target - at) & 0xFFFC), "beq cr7,0x%x" % target


def texts(rows):
    return [t for _w, t in ppu_signed.signed_bytes(rows, A)]


class SignedBytesTest(unittest.TestCase):
    def test_a_byte_the_code_only_extends(self):
        self.assertEqual(texts([(0, "lbz r0,4(r3)"), (0, "extsb r3,r0"), BLR]),
                         ["lba r0,4(r3)", "mr r3,r0", "blr"])
        self.assertEqual(texts([(0, "lbzx r3,r3,r4"), (0, "extsb r3,r3"), BLR]),
                         ["lbax r3,r3,r4", "nop", "blr"])

    def test_a_byte_read_as_it_is_too(self):
        rows = [(0, "lbz r0,4(r3)"), (0, "extsb r4,r0"), (0, "stb r0,0(r5)"), BLR]
        self.assertIs(ppu_signed.signed_bytes(rows, A), rows)

    def test_a_byte_the_function_returns(self):
        rows = [(0, "lbz r3,4(r3)"), (0, "extsb r4,r3"), (0, "stw r4,0(r5)"), BLR]
        self.assertIs(ppu_signed.signed_bytes(rows, A), rows)

    def test_every_way_the_byte_takes(self):
        # one way extends it, the other stores it as it is
        rows = [(0, "lbz r0,4(r3)"), beq(A + 4, A + 16), (0, "extsb r3,r0"), BLR,
                (0, "stb r0,0(r4)"), BLR]
        self.assertIs(ppu_signed.signed_bytes(rows, A), rows)
        rows[4] = (0, "extsb r3,r0")
        self.assertEqual(texts(rows)[0], "lba r0,4(r3)")
        self.assertEqual(texts(rows)[4], "mr r3,r0")

    def test_an_extension_two_values_reach(self):
        rows = [(0, "lwz r0,0(r3)"), beq(A + 4, A + 12), (0, "lbz r0,4(r3)"),
                (0, "extsb r3,r0"), BLR]
        self.assertIs(ppu_signed.signed_bytes(rows, A), rows)

    def test_nothing_to_extend(self):
        rows = [(0, "lbz r3,4(r3)"), BLR]
        self.assertIs(ppu_signed.signed_bytes(rows, A), rows)


if __name__ == "__main__":
    unittest.main()
