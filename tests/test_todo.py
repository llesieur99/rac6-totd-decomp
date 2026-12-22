"""The work list's starts: the catalogue's, and the descriptor's others."""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))

import todo  # noqa: E402

BLR = 0x4E800020
NOP = 0x60000000
LWZ_R3_40_R3 = 0x80630028       # lwz r3, 0x28(r3)


class Segment:
    def __init__(self, vaddr, data):
        self.vaddr, self.filesz, self.data = vaddr, len(data), data


class FakeElf:
    """A text segment of words, from 0x1000."""

    def __init__(self, words):
        self.segment = Segment(0x1000, b"".join(w.to_bytes(4, "big") for w in words))

    def segment_for(self, _address):
        return self.segment

    def read_vaddr(self, address, size):
        offset = address - self.segment.vaddr
        return self.segment.data[offset:offset + size]


class ReachedTest(unittest.TestCase):
    def test_calls_and_tail_branches_at_any_depth(self):
        # 0x1000 calls 0x1008, which branches to 0x1010; 0x1018 is not reached
        elf = FakeElf([0x48000009, BLR, 0x48000008, NOP, LWZ_R3_40_R3, BLR, BLR, NOP])
        sizes = {0x1000: 8, 0x1008: 4, 0x1010: 8, 0x1018: 4}
        self.assertEqual(todo.reached(elf, sizes, [0x1000]), {0x1000, 0x1008, 0x1010})
        self.assertEqual(todo.reached(elf, sizes, [0x1018]), {0x1018})
        # an address that starts no function is left out
        self.assertEqual(todo.reached(elf, {0x1000: 8}, [0x1000]), {0x1000})


class BoundedStartsTest(unittest.TestCase):
    def test_the_descriptor_s_others_bound(self):
        self.assertEqual(todo.bounded_starts([0x1000, 0x1010], {0x1000, 0x1008, 0x1010}, 0x1000, 0x2000),
                         [0x1000, 0x1008, 0x1010])

    def test_outside_the_segment(self):
        self.assertEqual(todo.bounded_starts([0x1000], {0x0F00, 0x2000}, 0x1000, 0x2000), [0x1000])


class TriageTest(unittest.TestCase):
    def test_an_accessor_and_the_empty_function_after_it(self):
        # an accessor, the empty function the descriptor names after it, and
        # its alignment nop, then a function the catalogue has
        elf = FakeElf([LWZ_R3_40_R3, BLR, BLR, NOP, BLR])
        merged = todo.triage(elf, [0x1000, 0x1010], {}, set())
        self.assertEqual([(r["address"], r["size"], r["span"]) for r in sorted(
            merged, key=lambda r: r["address"])], [(0x1000, 12, 16), (0x1010, 4, 4)])
        starts = todo.bounded_starts([0x1000, 0x1010], {0x1000, 0x1008, 0x1010}, 0x1000, 0x1014)
        split = todo.triage(elf, starts, {}, set())
        self.assertEqual([(r["address"], r["size"], r["span"]) for r in sorted(
            split, key=lambda r: r["address"])], [(0x1000, 8, 8), (0x1008, 4, 8), (0x1010, 4, 4)])

    def test_a_stub_after_the_function(self):
        # a function, then a TOC-adjusting stub the linker put after it
        elf = FakeElf([LWZ_R3_40_R3, BLR, 0xF8410028, 0x3C420001, 0x3842FF3C, 0x4BFFFFF0])
        rows = todo.triage(elf, [0x1000], {}, set(), frozenset({0x1008}))
        self.assertEqual([(r["address"], r["size"], r["span"]) for r in rows], [(0x1000, 8, 8)])


if __name__ == "__main__":
    unittest.main()
