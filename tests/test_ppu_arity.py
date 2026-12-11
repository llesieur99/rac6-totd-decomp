"""Tests for tools/ppu_arity.py: a routine's arity, read from its code."""
import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))

import ppu_arity  # noqa: E402

BLR = 0x4E800020


def bl(at, target):
    return 0x48000001 | ((target - at) & 0x03FFFFFC)


def beq(at, target):
    return 0x41820000 | ((target - at) & 0xFFFC)


def rows_of(*texts):
    return [(BLR if t == "blr" else 0, t) for t in texts]


class AccessTest(unittest.TestCase):
    def test_reads_and_writes(self):
        self.assertEqual(ppu_arity.access("add r3,r4,r5"), ({4, 5}, {3}))
        self.assertEqual(ppu_arity.access("stw r5,8(r3)"), ({5, 3}, set()))
        self.assertEqual(ppu_arity.access("stwu r1,-112(r1)"), ({1}, {1}))
        self.assertEqual(ppu_arity.access("lwz r9,4(r3) # 4"), ({3}, {9}))
        self.assertEqual(ppu_arity.access("cmpwi cr7,r4,0"), ({4}, set()))
        self.assertEqual(ppu_arity.access("rlwimi r3,r4,0,0,7"), ({3, 4}, {3}))
        self.assertEqual(ppu_arity.access("lfs f1,8(r5)"), ({5}, set()))
        self.assertEqual(ppu_arity.access("crxor 4*cr1+eq,4*cr1+eq,4*cr1+eq"), (set(), set()))


class ArityTest(unittest.TestCase):
    def test_the_registers_read_before_written(self):
        listing = {"10000": rows_of("lwz r9,0(r3)", "stw r9,0(r4)", "blr")}
        self.assertEqual(ppu_arity.arities(listing), {0x10000: 2})
        # a register written before it is read is not an argument
        listing = {"10000": rows_of("li r4,0", "stw r4,0(r3)", "blr")}
        self.assertEqual(ppu_arity.arities(listing), {0x10000: 1})
        # an argument the code does not read below the highest one counts
        listing = {"10000": rows_of("stw r5,0(r3)", "blr")}
        self.assertEqual(ppu_arity.arities(listing), {0x10000: 3})

    def test_a_register_read_on_one_path(self):
        a = 0x10000
        rows = [(0, "cmpwi r3,0"), (beq(a + 4, a + 12), "beq"), (0, "li r4,1"),
                (0, "stw r4,0(r3)"), (BLR, "blr")]
        # the path that skips the `li` reads the caller's r4
        self.assertEqual(ppu_arity.arities({"10000": rows}), {a: 2})

    def test_a_register_handed_on(self):
        a, b = 0x10000, 0x10100
        listing = {"10000": [(0, "mflr r0"), (bl(a + 4, b), "bl"), (0, "nop"), (BLR, "blr")],
                   "10100": rows_of("stw r4,0(r3)", "blr")}
        self.assertEqual(ppu_arity.arities(listing), {a: 2, b: 2})
        # a register the caller writes before the call is not handed on
        listing["10000"] = [(0, "li r4,0"), (bl(a + 4, b), "bl"), (0, "nop"), (BLR, "blr")]
        self.assertEqual(ppu_arity.arities(listing)[a], 1)
        # nor one read after a call, which leaves it the callee's
        listing["10000"] = [(bl(a, b), "bl"), (0, "nop"), (0, "stw r5,0(r3)"), (BLR, "blr")]
        self.assertEqual(ppu_arity.arities(listing)[a], 2)

    def test_a_variadic_routine(self):
        rows = rows_of(*["std r%d,%d(r1)" % (r, 8 * r) for r in range(3, 11)], "blr")
        self.assertEqual(ppu_arity.arities({"10000": rows}), {0x10000: 8})

    def test_a_jump_table_is_not_measured(self):
        rows = [(0, "mtctr r3"), (0x4E800420, "bctr")]
        self.assertEqual(ppu_arity.arities({"10000": rows}), {})


class FakeElf:
    def __init__(self, memory):
        self.memory = memory

    def read_vaddr(self, address, size):
        return self.memory[address][:size]


class ResolveTest(unittest.TestCase):
    def test_through_a_stub(self):
        stub = 0x13DC0
        branch = 0x48000000 | ((0x6A11E8 - (stub + 12)) & 0x03FFFFFC)
        words = [0xF8410028, 0x3C420002, 0x3842FF24, branch]
        elf = FakeElf({stub: b"".join(w.to_bytes(4, "big") for w in words),
                       0x6A11E8: b"\x7c\x08\x02\xa6" * 4})
        self.assertEqual(ppu_arity.resolve(elf, stub), 0x6A11E8)
        self.assertEqual(ppu_arity.resolve(elf, 0x6A11E8), 0x6A11E8)


if __name__ == "__main__":
    unittest.main()
