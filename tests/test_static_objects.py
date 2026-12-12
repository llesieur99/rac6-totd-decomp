"""Tests for tools/static_objects.py: the pairs found in the code, the
file and its control, and the header the gate reads."""
import os
import struct
import sys
import unittest
from types import SimpleNamespace

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))

import static_objects as so  # noqa: E402
import verify_bodies as vb  # noqa: E402

BASE = 0x10000


def segment(words: list[int], flags: int = 5) -> SimpleNamespace:
    data = b"".join(struct.pack(">I", w) for w in words)
    ph = SimpleNamespace(is_load=True, flags=flags, vaddr=BASE, filesz=len(data))
    return SimpleNamespace(program_headers=lambda: [ph],
                           read_vaddr=lambda a, n: data[a - BASE:a - BASE + n])


def caller(at: int, target: int) -> list[int]:
    run = list(struct.unpack(">3I", so.RUN))
    return run + [0x48000000 | ((target - (at + 12)) & 0x03FFFFFC)]


class Pairs(unittest.TestCase):
    def test_a_caller_whose_jump_reaches_a_lone_return(self):
        words = [so.BLR, 0x60000000] + caller(BASE + 8, BASE)
        self.assertEqual(so.pairs(segment(words)), [(BASE, BASE + 8)])

    def test_a_routine_with_code_is_not_a_pair(self):
        words = [0x38600000, so.BLR] + caller(BASE + 8, BASE)
        self.assertEqual(so.pairs(segment(words)), [])

    def test_data_is_not_searched(self):
        words = [so.BLR, 0x60000000] + caller(BASE + 8, BASE)
        self.assertEqual(so.pairs(segment(words, flags=6)), [])


class File(unittest.TestCase):
    def test_the_array_and_its_control(self):
        self.assertIn("object_4A6508 objects_4A6508[1];", so.code(0x4A6508))
        self.assertIn("object_4A6508 objects_4A6508;", so.code(0x4A6508, single=True))
        self.assertIn("object_4A6508() {}", so.code(0x4A6508))

    def test_the_gate_reads_both_claims_by_symbol(self):
        text = so.file_text(0x4A6508, 0x4A6510, "-O2 -falign-functions=4", "sub_4A6508.c")
        claims = vb.parse_claims("unit_4A6508.cpp", text)
        self.assertEqual([(c.symbol, c.disc, c.size) for c in claims], [
            (so.ROUTINE, 0x4A6508, 4), ("_GLOBAL__I_objects_4A6508", 0x4A6510, 16)])
        self.assertTrue(all(len(line) <= 79 for line in text.splitlines()))
        self.assertIn("`sub_4A6508.c`", text)


if __name__ == "__main__":
    unittest.main()
