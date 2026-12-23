"""Tests for tools/ppu_returns.py, the routines that return a value, and for
the type the lifter gives a result the code ignores.

Every instruction here is written for the test: generic PowerPC, no byte of
the game.
"""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import body_text  # noqa: E402
import ppu_returns  # noqa: E402

A, B, C = 0x10000, 0x10100, 0x10200
BLR = (0x4E800020, "blr")
NOP = (0x60000000, "nop")


def bl(at, target):
    return 0x48000001 | ((target - at) & 0x03FFFFFC), "bl 0x%x" % target


def b(at, target):
    return 0x48000000 | ((target - at) & 0x03FFFFFC), "b 0x%x" % target


def beq(at, target):
    return 0x419E0000 | ((target - at) & 0xFFFC), "beq cr7,0x%x" % target


def measure(**routines):
    return ppu_returns.measure({k: list(rows) for k, rows in routines.items()})


def of(*rows):
    """What the routine's own code shows."""
    return measure(**{"%X" % A: rows}).get(A)


class CodeTest(unittest.TestCase):
    def test_a_last_write_nothing_reads_is_the_value(self):
        self.assertEqual(of((0, "stw r4,0(r3)"), (0, "li r3,1"), BLR), ("r3", "code"))
        self.assertEqual(of((0, "lfs f1,0(r3)"), BLR), ("f1", "code"))

    def test_a_write_the_code_reads_is_not_decided(self):
        self.assertIsNone(of((0, "lwz r3,0(r3)"), (0, "stw r3,4(r4)"), BLR))

    def test_a_write_read_on_one_path_only_is_not_decided(self):
        self.assertIsNone(of((0, "cmpwi cr7,r4,0"), (0, "li r3,1"), beq(A + 8, A + 16),
                             (0, "stw r3,0(r5)"), BLR))

    def test_a_write_a_call_may_read_is_not_decided(self):
        self.assertIsNone(of((0, "li r3,1"), b(A + 4, B)))
        self.assertIsNone(of((0, "li r3,1"), bl(A + 4, B), NOP, BLR))

    def test_a_routine_that_writes_no_result(self):
        self.assertIsNone(of((0, "stw r4,0(r3)"), BLR))

    def test_the_first_argument_kept_to_the_return(self):
        # it walks a copy, and r3 stays: as memset does
        self.assertEqual(of((0, "mr r9,r3"), (0, "stb r4,0(r9)"), BLR), ("r3", "kept"))
        self.assertEqual(of((0, "clrldi r9,r3,32"), (0, "stb r4,0(r9)"), BLR), ("r3", "kept"))
        # a copy of another register, or of a part of it, says nothing
        self.assertIsNone(of((0, "mr r9,r31"), (0, "stb r4,0(r9)"), BLR))
        self.assertIsNone(of((0, "clrldi r9,r3,56"), (0, "stb r9,0(r4)"), BLR))
        # and a call leaves its own result there
        self.assertIsNone(of((0, "mr r31,r3"), bl(A + 4, B), NOP, BLR))


class CallerTest(unittest.TestCase):
    callee = ((0, "lwz r3,0(r3)"), (0, "stw r3,4(r4)"), BLR)

    def seen(self, *rows, **more):
        return measure(**{"%X" % A: rows, "%X" % B: self.callee}, **more).get(B)

    def test_a_caller_reads_the_result(self):
        self.assertEqual(self.seen(bl(A, B), NOP, (0, "stw r3,0(r31)"), BLR), ("r3", "caller"))
        self.assertEqual(self.seen(bl(A, B), NOP, (0, "stfs f1,0(r31)"), BLR), ("f1", "caller"))

    def test_on_one_path_is_enough(self):
        self.assertEqual(self.seen(bl(A, B), NOP, beq(A + 8, A + 16), (0, "stw r3,0(r31)"), BLR),
                         ("r3", "caller"))

    def test_a_caller_that_ignores_it_shows_nothing(self):
        self.assertIsNone(self.seen(bl(A, B), NOP, (0, "li r3,0"), (0, "stw r3,0(r31)"), BLR))
        self.assertIsNone(self.seen(bl(A, B), NOP, BLR))

    def test_a_result_handed_on_to_a_routine_that_reads_it(self):
        rows = (bl(A, B), NOP, bl(A + 8, C), NOP, BLR)
        self.assertEqual(self.seen(*rows, **{"%X" % C: [(0, "stw r3,0(r4)"), BLR]}),
                         ("r3", "caller"))
        # one that takes nothing in r3 does not
        self.assertIsNone(self.seen(*rows, **{"%X" % C: [(0, "li r3,0"), BLR]}))


CODE = ("extern void {callee:10100}(char *);\n"
        "extern int {callee:10200}(void) __attribute__((visibility(\"hidden\")));\n\n"
        "void {fn}(char *p0)\n{\n    {callee:10100}(p0);\n    int r1 = {callee:10200}();\n"
        "    {callee:10100}(r1);\n}\n")


class VariantTest(unittest.TestCase):
    def test_the_type_follows_the_program(self):
        found = [("a", "-O2", CODE)]
        for known, text in ((("r3", "caller"), "extern int {callee:10100}(char *);"),
                            (("f1", "code"), "extern float {callee:10100}(char *);"),
                            (("r3", "kept"), "extern char *{callee:10100}(char *);")):
            out = ppu_returns.with_returns(found, {B: known}.get)
            self.assertEqual(out[0], found[0])                  # the old form stays, first
            self.assertEqual(len(out), 2)
            self.assertEqual(out[1][:2], ("a|returns", "-O2"))
            self.assertEqual(out[1][2], CODE.replace("extern void {callee:10100}(char *);", text))

    def test_nothing_is_added_when_nothing_is_known(self):
        found = [("a", "-O2", CODE)]
        self.assertEqual(ppu_returns.with_returns(found, {C: ("r3", "caller")}.get), found)
        self.assertEqual(ppu_returns.with_returns(found, None), found)


class TextTest(unittest.TestCase):
    def said(self, body, known):
        ctx = body_text.Context(set(), set(), 1, None, {B: known}.get)
        code = "extern int sub_10100(int);\n\nvoid sub_10000(int p0)\n{\n%s}\n" % body
        return body_text.returns_text({"callees": [("sub_10100", B)], "code": code}, ctx)

    def test_the_header_says_what_shows_it(self):
        self.assertIn("another caller reads `r3`", self.said("    sub_10100(1);\n", ("r3", "caller"))[0])
        self.assertIn("its own code writes `f1`", self.said("    sub_10100(1);\n", ("f1", "code"))[0])
        self.assertIn("its first argument", self.said("    sub_10100(1);\n", ("r3", "kept"))[0])

    def test_a_result_the_code_reads_needs_no_word(self):
        self.assertEqual(self.said("    int r0 = sub_10100(1);\n", ("r3", "caller")), [])
        self.assertEqual(self.said("    sub_10100(1);\n", None), [])


if __name__ == "__main__":
    unittest.main()
