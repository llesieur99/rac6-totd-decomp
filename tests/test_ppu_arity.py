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

    def test_the_named_arguments_of_a_variadic_routine(self):
        # a frame of 128 bytes, r5 to r10 saved past it: two are named
        rows = rows_of("stdu r1,-128(r1)", "mflr r0",
                       *["std r%d,%d(r1)" % (r, 128 + 48 + 8 * (r - 3)) for r in range(5, 11)],
                       "blr")
        self.assertEqual(ppu_arity.named(rows), 2)
        # a routine that saves none is not variadic
        self.assertEqual(ppu_arity.named(rows_of("std r31,120(r1)", "blr")), 8)
        # its caller hands on the arguments it names, and no more
        a, b = 0x10000, 0x10100
        listing = {"10000": [(0, "mflr r0"), (bl(a + 4, b), "bl"), (0, "nop"), (BLR, "blr")],
                   "10100": rows}
        self.assertEqual(ppu_arity.arities(listing), {a: 2, b: 8})

    def test_the_floating_point_arguments(self):
        a, b = 0x10000, 0x10100
        listing = {"10000": [(0, "lfs f1,0(r3)"), (bl(a + 4, b), "bl"), (0, "nop"), (BLR, "blr")],
                   "10100": rows_of("fadds f1,f1,f2", "stfs f1,0(r3)", "blr")}
        # f2 is handed on, f1 written before the call
        self.assertEqual(ppu_arity.float_arities(listing), {a: 2, b: 2})
        self.assertEqual(ppu_arity.arities(listing), {a: 1, b: 1})
        self.assertEqual(ppu_arity.float_access("fcmpu cr7,f1,f2"), ({1, 2}, set()))
        self.assertEqual(ppu_arity.float_access("fmadds f0,f1,f2,f3"), ({1, 2, 3}, {0}))
        self.assertEqual(ppu_arity.float_access("bl 0xf1"), (set(), set()))

    def test_a_switch(self):
        # the table after the `bctr`: the offset of each case from its start
        a = 0x10000
        rows = [(0, "li r9,0"), (0, "mtctr r9"), (0x4E800420, "bctr"), (8, ".long 0x8"), (16, ".long 0x10"),
                (0, "stw r4,0(r3)"), (BLR, "blr"), (0, "stw r5,0(r3)"), (BLR, "blr")]
        self.assertEqual(ppu_arity.jump_table(rows, 2), [5, 7])
        self.assertEqual(ppu_arity.arities({"10000": rows}), {a: 3})
        self.assertEqual(ppu_arity.measure({"10000": rows})[1], {a: {0, 1, 2}})

    def test_the_positions_the_code_reads(self):
        a, b = 0x10000, 0x10100
        listing = {"10000": [(0, "stw r3,0(r1)"), (bl(a + 4, b), "bl"), (0, "nop"), (BLR, "blr")],
                   "10100": rows_of("stw r5,0(r3)", "blr")}
        self.assertEqual(ppu_arity.measure(listing)[1], {a: {0, 2}, b: {0, 2}})

    def test_a_jump_table_is_not_measured(self):
        rows = [(0, "mtctr r3"), (0x4E800420, "bctr")]
        self.assertEqual(ppu_arity.arities({"10000": rows}), {})


class StructWordsTest(unittest.TestCase):
    """The structures of four floats a routine takes by value."""

    def words(self, *texts):
        return ppu_arity.struct_words([(0, t) for t in texts])

    def test_two_floats_of_one_structure(self):
        self.assertEqual(self.words(
            "stdu r1,-176(r1)", "rldicl r3,r6,32,32", "rldicl r5,r5,32,32",
            "stw r3,128(r1)", "lfs f2,128(r1)", "stw r5,128(r1)", "lfs f1,128(r1)"), {2})

    def test_an_odd_register_is_the_second_half(self):
        self.assertEqual(self.words("stdu r1,-176(r1)", "mr r9,r6", "stw r9,128(r1)",
                                    "lfs f1,128(r1)"), {2})

    def test_a_word_read_after_a_call_is_not(self):
        self.assertEqual(self.words("stdu r1,-176(r1)", "bl 0x10200", "stw r5,128(r1)",
                                    "lfs f1,128(r1)"), set())

    def test_a_register_set_again_is_not(self):
        self.assertEqual(self.words("stdu r1,-176(r1)", "lwz r5,0(r3)", "stw r5,128(r1)",
                                    "lfs f1,128(r1)"), set())

    def test_the_caller_s_frame_is_not(self):
        self.assertEqual(self.words("stdu r1,-176(r1)", "stw r5,240(r1)", "lfs f1,240(r1)"),
                         set())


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
