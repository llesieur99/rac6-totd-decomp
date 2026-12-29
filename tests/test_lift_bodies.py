"""Tests for the lifting chain: tools/ppu_lift.py, ppu_disasm.py,
ppu_screen.py, body_text.py and lift_bodies.py.

Every instruction here is written for the test: generic PowerPC, no byte of
the game.  Neither the compiler nor the retail executable is needed: what
is tested is how instructions become C, how an objdump listing is read, how
an object's code is compared under the screen's rules, how a header is
written so that the gate can read its claim, and how the negative controls
are made.
"""

import os
import re
import struct
import sys
import tempfile
import unittest
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import body_text  # noqa: E402
import lift_bodies  # noqa: E402
import ppu_arity  # noqa: E402
import ppu_disasm  # noqa: E402
import ppu_branch  # noqa: E402
import ppu_lift  # noqa: E402
import ppu_screen  # noqa: E402
import verify_bodies as vb  # noqa: E402

BLR = 0x4E800020
NOP = 0x60000000
BASE = 0x20000                      # a TOC base, for the tests
FLOAT_08 = 0x3F4CCCCD               # 0.8f


class FakeTarget:
    """The TOC base of each function and the TOC's entries, in memory."""

    def __init__(self, bases, entries, file_tocs=(), arities=None, float_arities=None,
                 positions=None, structs=None):
        self.bases, self.entries, self.file_tocs = bases, entries, list(file_tocs)
        self.arities, self.float_arities, self.elf = arities or {}, float_arities or {}, None
        self.positions, self.structs = positions or {}, structs or {}
        self.pure, self.results, self.variadic = {}, {}, {}

    def entry(self, slot, size=4):
        return self.entries[slot]

    file_toc = ppu_lift.Target.file_toc
    arity = ppu_lift.Target.arity
    named = ppu_lift.Target.named
    float_arity = ppu_lift.Target.float_arity
    read_positions = ppu_lift.Target.read_positions
    struct_args = ppu_lift.Target.struct_args


def bl(at, target):
    return 0x48000001 | ((target - at) & 0x03FFFFFC)


def rows_of(*texts):
    """(word, text) pairs; the words matter only for branches and calls."""
    return [(BLR if t == "blr" else 0, t) for t in texts]


def codes(rows, address=0x10000, target=None):
    lifted, variants = ppu_lift.lift_variants(rows, address, target or FakeTarget({}, {}))
    return lifted, [code for _key, _flags, code in variants]


# ---------------------------------------------------------------- the lifter
class FloatLiteralTest(unittest.TestCase):
    def test_shortest_forms(self):
        self.assertEqual(ppu_lift.float_literal(FLOAT_08), "0.8f")
        self.assertEqual(ppu_lift.float_literal(0x41F00000), "30.0f")
        self.assertEqual(ppu_lift.float_literal(0xC2A00000), "-80.0f")
        self.assertEqual(ppu_lift.float_literal(0), "0.0f")
        self.assertEqual(ppu_lift.float_literal(0x80000000), "-0.0f")
        # outside the plain range, the exponent form
        self.assertEqual(ppu_lift.float_literal(struct.unpack(">I", struct.pack(">f", 1e-5))[0]),
                         "1e-05f")

    def test_not_finite_is_unknown(self):
        with self.assertRaises(ppu_lift.Unknown):
            ppu_lift.float_literal(0x7F800000)


class FoldTest(unittest.TestCase):
    def test_deep_casts_can_wrap_between_parentheses(self):
        term = "*(const unsigned int *)(" * 5 + "p0" + ")" * 5
        line = "    return (" + term + " & 0xff);"
        lines = body_text.folded(line)
        self.assertLessEqual(max(map(len, lines)), 79)
        self.assertEqual("".join("".join(lines).split()), "".join(line.split()))

    def test_operator_inside_a_literal_is_preserved(self):
        literal = '"the text contains = and && and ( punctuation"'
        line = "    publish(" + literal + ", value_with_a_long_name + other_value);"
        lines = body_text.folded(line)
        self.assertLessEqual(max(map(len, lines)), 79)
        self.assertIn(literal, " ".join(lines))

    def test_a_long_test_keeps_one_indent_when_the_steps_run_out(self):
        d = ["(*(float const *)(q0 + 0x%X) - *(float const *)(q1 + 0x%X))" % (k, k)
             for k in (8, 0, 4)]
        line = "    if (((%s) + (%s)) < (f0 * f0)) {" % (
            "(%s * %s)" % (d[0], d[0]),
            "(%s * %s) + (%s * %s)" % (d[1], d[1], d[2], d[2]))
        with self.assertRaises(ValueError):
            body_text.fold(line)
        out = body_text.folded(line)
        self.assertTrue(all(len(o) <= 79 for o in out))
        self.assertEqual({len(o) - len(o.lstrip()) for o in out[1:]}, {12})
        self.assertEqual(" ".join(o.strip() for o in out), line.strip())
        # a line the steps fold is folded the same as before
        short = "    x = (a + b) * " + " + ".join("v%d" % i for i in range(20)) + ";"
        self.assertEqual(body_text.folded(short), body_text.fold(short))

    def test_long_quoted_text_in_the_proof_wraps_at_its_spaces(self):
        text = 'It passes `"' + ("long words " * 12).rstrip() + '"`.'
        lines = (" * " + body_text.para(text)).splitlines()
        self.assertLessEqual(max(map(len, lines)), 79)
        self.assertEqual(" ".join(line[3:].strip() for line in lines), text)

    def test_single_long_literal_keeps_the_call_and_escaped_ending(self):
        text = ("one two three " * 9) + r"last\n"
        lines = body_text.folded('    write_value("' + text + '");')
        self.assertLessEqual(max(map(len, lines)), 79)
        self.assertTrue(lines[0].startswith('    write_value("'))
        self.assertTrue(lines[-1].endswith(r'last\n");'))
        self.assertEqual("".join(re.findall(r'"([^"]*)"', "\n".join(lines))), text)

    def test_a_long_string_goes_on_in_literals_that_follow_each_other(self):
        line = ('        sub_11280(p0, "invalid \'self\' in accessing variable '
                '\'HeroDamage_Shot2_CriticalSpot\'", 0);')
        self.assertEqual(body_text.fold(line), [
            '        sub_11280(p0,',
            '                  "invalid \'self\' in accessing variable "',
            '                  "\'HeroDamage_Shot2_CriticalSpot\'",',
            '                  0);'])
        # a comma inside a string or a call does not part the arguments
        self.assertEqual(body_text.call_args('a, "x, y", f(b, c), "q\\"r, s"'),
                         ['a', '"x, y"', 'f(b, c)', '"q\\"r, s"'])


class LiftTest(unittest.TestCase):
    def test_accessor(self):
        lifted, cs = codes(rows_of("lwz r3,8(r3)", "blr"))
        self.assertIsNotNone(lifted)
        self.assertIn("unsigned int {fn}(char *p0)\n{\n"
                      "    return *(unsigned int const *)(p0 + 0x8);\n}\n", cs)
        self.assertEqual(lifted.slots, [])

    def test_a_word_converted_to_a_truth_value(self):
        # the sign of the negated absolute value: `x != 0` without a
        # branch; returned, it is a conversion, which has no branch either
        nabs = ("srawi r0,r4,31", "xor r9,r0,r4", "subf r9,r9,r0", "rlwinm r9,r9,1,31,31")
        _, cs = codes(rows_of(*nabs, "stb r9,5(r3)", "blr"))
        self.assertIn("void {fn}(char *p0, int p1)\n{\n"
                      "    *(unsigned char *)(p0 + 0x5) = (p1 != 0);\n}\n", cs)
        _, cs = codes(rows_of(*(x.replace("r4", "r3") for x in nabs[:1] + nabs[1:2]),
                              "subf r9,r9,r0", "rlwinm r3,r9,1,31,31", "extsw r3,r3", "blr"))
        self.assertIn("int {fn}(int p0)\n{\n    return (_Bool)p0;\n}\n", cs)

    def test_a_word_converted_to_a_truth_value_as_a_doubleword(self):
        # the same sign, kept as a doubleword: a `_Bool` the code hands
        # on, or returns, zero-extended
        nabs = ("srawi r0,r3,31", "xor r9,r0,r3", "subf r9,r9,r0", "rldicl r3,r9,33,63")
        _, cs = codes(rows_of(*nabs, "blr"))
        self.assertIn("_Bool {fn}(int p0)\n{\n    return (p0 != 0);\n}\n", cs)
        a = 0x10000
        rows = [(0, "stdu r1,-112(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r0,128(r1)")] + \
            [(0, x) for x in nabs] + \
            [(bl(a + 28, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "ld r0,128(r1)"),
             (0, "addi r1,r1,112"), (0, "mtlr r0"), (BLR, "blr")]
        _, cs = codes(rows, a)
        self.assertTrue(any("extern void {callee:10200}(_Bool" in c and
                            "{callee:10200}((p0 != 0)" in c for c in cs))

    def test_setter_orders(self):
        _, cs = codes(rows_of("li r9,1", "stw r9,4(r3)", "stb r9,0(r3)", "blr"))
        # both orders of the two stores are tried
        # (Python's %#x writes 0x0 for zero, and so does the lifter)
        both = [c for c in cs if "+ 0x4)" in c and "+ 0x0)" in c]
        self.assertTrue(any(c.index("+ 0x4)") < c.index("+ 0x0)") for c in both))
        self.assertTrue(any(c.index("+ 0x0)") < c.index("+ 0x4)") for c in both))

    def test_global_from_the_toc(self):
        target = FakeTarget({0x10000: BASE}, {BASE - 0x7FF8: 0x10100000})
        lifted, cs = codes(rows_of("lwz r9,-32760(r2)", "lwz r3,0(r9)", "blr"), target=target)
        self.assertEqual(lifted.base, BASE)
        self.assertEqual(lifted.slots, [BASE - 0x7FF8])
        self.assertTrue(any(c.startswith("extern char g_10100000[];\n") for c in cs))
        self.assertTrue(any("return *(unsigned int const *)(g_10100000 + 0x0);" in c for c in cs))

    def test_float_constant_from_the_toc(self):
        target = FakeTarget({0x10000: BASE}, {BASE + 0x10: FLOAT_08})
        lifted, cs = codes(rows_of("lfs f1,16(r2)", "blr"), target=target)
        self.assertEqual(lifted.slots, [BASE + 0x10])
        self.assertIn("float {fn}(void)\n{\n    return 0.8f;\n}\n", cs)

    def test_the_file_toc(self):
        # the TOC entry is a pointer 0x8000 past the start of the file's own
        # TOC; the code reads that TOC through it
        start = 0x856CF0
        target = FakeTarget({0x10000: BASE},
                            {BASE - 0x3D28: start + 0x8000, start: FLOAT_08,
                             start + 8: 0x10100000}, [(start, start + 0x100)])
        rows = rows_of("std r30,-16(r1)", "lwz r30,-15656(r2)", "lwz r9,-32760(r30)",
                       "lfs f0,-32768(r30)", "lfs f1,0(r9)", "ld r30,-16(r1)",
                       "fadds f1,f1,f0", "blr")
        lifted, cs = codes(rows, target=target)
        self.assertEqual(lifted.slots, [BASE - 0x3D28])
        self.assertEqual(lifted.file_toc, start)
        self.assertEqual(lifted.file_slots, [(start + 8, "G"), (start, "KF")])
        self.assertTrue(any("g_10100000" in c and "0.8f" in c for c in cs))
        self.assertEqual(ppu_lift.flag_sets(False, True),
                         [f + " -mminimal-toc" for f in ppu_lift.FLAG_SETS])
        # an entry of the TOC outside the files' TOCs is a global's address
        target.file_tocs = []
        lifted, cs = codes(rows[:3] + rows[5:6] + [(BLR, "blr")], target=target)
        self.assertIsNone(lifted.file_toc)

    def test_the_room_the_minimal_toc_keeps(self):
        # -mminimal-toc counts r30 and r31 in the save area of a frame that
        # saves no lower GPR: 16 bytes no save and no local needs
        call = ["mflr r0", "std r0,144(r1)", "bl 0x10", "nop", "ld r0,144(r1)",
                "addi r1,r1,128", "mtlr r0", "blr"]
        self.assertTrue(ppu_lift.toc_room(["stdu r1,-128(r1)"] + call))
        self.assertEqual(ppu_lift.flag_sets(False, False, True),
                         [f + " -mminimal-toc" for f in ppu_lift.FLAG_SETS])
        # the frame the plain compiler makes
        self.assertFalse(ppu_lift.toc_room(["stdu r1,-112(r1)", "mflr r0", "std r0,128(r1)",
                                            "bl 0x10", "nop", "ld r0,128(r1)",
                                            "addi r1,r1,112", "mtlr r0", "blr"]))
        # r31 saved: its doubleword and the room round to the same frame
        self.assertFalse(ppu_lift.toc_room(["stdu r1,-128(r1)", "std r31,120(r1)"] + call))
        # r30 saved: the room is its own save
        self.assertFalse(ppu_lift.toc_room(["stdu r1,-144(r1)", "std r30,128(r1)",
                                            "std r31,136(r1)"] + call))
        # a local, whose area the code does not tell, and its address
        self.assertFalse(ppu_lift.toc_room(["stdu r1,-128(r1)", "stw r3,112(r1)"] + call))
        self.assertFalse(ppu_lift.toc_room(["stdu r1,-128(r1)", "addi r4,r1,112"] + call))
        # no call: no parameter area, another frame
        self.assertFalse(ppu_lift.toc_room(["stdu r1,-128(r1)", "addi r1,r1,128", "blr"]))
        self.assertEqual(ppu_lift.flag_sets(False, False), ppu_lift.FLAG_SETS)

    def test_toc_without_a_base_gives_up(self):
        lifted, cs = codes(rows_of("lwz r9,-32760(r2)", "lwz r3,0(r9)", "blr"))
        self.assertIsNone(lifted)
        self.assertEqual(cs, [])

    def test_call(self):
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (bl(a + 12, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "addi r1,r1,112"),
                (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        lifted, cs = codes(rows, a)
        self.assertEqual(len(lifted.calls), 1)
        self.assertEqual(lifted.calls[0]["target"], 0x10200)
        self.assertIn("extern void {callee:10200}(void);\n\nvoid {fn}(void)\n{\n"
                      "    {callee:10200}();\n}\n", cs)
        self.assertEqual(ppu_lift.callees(cs[0]), [0x10200])

    def test_fewer_arguments_after_the_others(self):
        # r4 is written before the call, but only as a temporary
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (0, "lwz r4,8(r3)"), (0, "stw r4,12(r3)"),
                (bl(a + 20, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "addi r1,r1,112"),
                (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        lifted, cs = codes(rows, a)
        self.assertEqual(lifted.calls[0]["fewer"], [1, 0])
        two = [i for i, c in enumerate(cs) if "(char *, unsigned int);" in c]
        one = [i for i, c in enumerate(cs) if "{callee:10200}(p0);" in c]
        self.assertTrue(two and one)
        self.assertLess(max(two), min(one))

    def test_a_register_past_a_dead_one_is_a_temporary(self):
        # after the first call, r5 to r8 hold nothing: r9 is a temporary
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (bl(a + 12, 0x10200), "bl 0x10200"), (NOP, "nop"),
                (0, "li r4,1"), (0, "li r9,2"),
                (bl(a + 28, 0x10300), "bl 0x10300"), (NOP, "nop"), (0, "addi r1,r1,112"),
                (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        lifted, cs = codes(rows, a)
        self.assertEqual(lifted.calls[1]["arity"], (2, 2))
        self.assertTrue(any("{callee:10300}(r0, 1);" in c for c in cs))

    def test_a_register_an_argument_is_extended_from_is_a_temporary(self):
        # r7 only holds the address r3 is the extension of: one argument,
        # and the five the registers written suggest are tried after it
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (0, "addi r7,r3,320"), (0, "clrldi r3,r7,32"),
                (bl(a + 20, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "addi r1,r1,112"),
                (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        lifted, cs = codes(rows, a)
        self.assertEqual(lifted.calls[0]["arity"][0], 1)
        self.assertIn(5, lifted.calls[0]["fewer"])
        self.assertIn("    {callee:10200}(q0);\n", cs[0])

    def test_the_calls_of_one_callee_agree(self):
        calls = [{"target": 1, "arity": (2, 3), "fewer": [1], "nf": 0},
                 {"target": 1, "arity": (3, 3), "fewer": [2], "nf": 0},
                 {"target": 2, "arity": (1, 1), "fewer": [0], "nf": 0},
                 {"target": None, "fnptr": "p", "arity": (0, 1), "fewer": [], "nf": 0}]
        self.assertEqual(ppu_lift.agreeing_arities(calls), [(3, 3, 1, 0), (3, 3, 1, 1)])
        self.assertEqual(ppu_lift.agreeing_arities(calls[:3], True, skip=[(3, 3, 1)]),
                         [(2, 2, 1), (2, 2, 0), (3, 3, 0)])

    def test_the_calls_of_one_callee_agree_on_their_floats(self):
        # the second call finds f1 written for the code's own use: both
        # calls pass on no float
        calls = [{"target": 1, "arity": (2, 2), "fewer": [1], "nf": 0},
                 {"target": 1, "arity": (2, 2), "fewer": [1], "nf": 1}]
        self.assertEqual(ppu_lift.agreeing_arities(calls), [(2, (2, 0))])

    def test_a_prototype_two_calls_agree_on(self):
        # one call drops the result, and hands the constant 0 for a pointer
        self.assertEqual(ppu_lift.agreeing(("int", ("char *", "int"), (False, False)),
                                           ("void", ("int", "int"), (True, False))),
                         ("int", ("char *", "int"), (False, False)))
        # the addresses of two locals of different types
        self.assertEqual(ppu_lift.agreeing(
            ("void", ("unsigned int *",), (False,)), ("void", ("char *",), (False,))),
            ("void", ("char *",), (False,)))
        self.assertIsNone(ppu_lift.agreeing(("int", ("int",), (False,)),
                                            ("char *", ("int",), (False,))))
        self.assertIsNone(ppu_lift.agreeing(("void", ("int",), (False,)),
                                            ("void", ("char *",), (False,))))
        self.assertIsNone(ppu_lift.agreeing(("void", ("int",), (False,)),
                                            ("void", ("int", "int"), (False, False))))

    def test_a_result_one_call_reads_through(self):
        # one call's result is stored as a word, the other's read through:
        # the callee returns a pointer, which the first call stores
        a = 0x10000
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r31,120(r1)"),
                (0, "std r0,144(r1)"), (0, "mr r31,r3"),
                (bl(a + 20, 0x10200), "bl 0x10200"), (NOP, "nop"),
                (0, "stw r3,0(r31)"),
                (bl(a + 32, 0x10200), "bl 0x10200"), (NOP, "nop"),
                (0, "clrldi r9,r3,32"), (0, "lwz r3,4(r9)"),
                (0, "ld r0,144(r1)"), (0, "ld r31,120(r1)"), (0, "mtlr r0"),
                (0, "addi r1,r1,128"), (BLR, "blr")]
        cs = codes(rows, a)[1]
        self.assertTrue(cs)
        self.assertIn("extern char *{callee:10200}(void);", cs[0])
        self.assertIn("char *r0 = {callee:10200}();", cs[0])

    def test_a_result_stored_then_read_through(self):
        # the word a call returns is stored, and the code reads through it
        a = 0x10000
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r31,120(r1)"),
                (0, "std r0,144(r1)"), (0, "mr r31,r3"),
                (bl(a + 20, 0x10200), "bl 0x10200"), (NOP, "nop"),
                (0, "clrldi r9,r3,32"), (0, "stw r3,0(r31)"), (0, "lwz r3,4(r9)"),
                (0, "ld r0,144(r1)"), (0, "ld r31,120(r1)"), (0, "mtlr r0"),
                (0, "addi r1,r1,128"), (BLR, "blr")]
        cs = codes(rows, a)[1]
        self.assertTrue(cs)
        self.assertFalse([c for c in cs if "extern unsigned int {callee:10200}" in c])

    def test_a_pointer_turned_into_a_float(self):
        # C converts no pointer to a float: the word it holds is an integer
        cs = codes(rows_of("lwz r9,0(r3)", "clrldi r11,r9,32", "lwz r0,4(r11)", "stw r0,8(r3)",
                           "extsw r0,r9", "std r0,-16(r1)", "lfd f0,-16(r1)", "fcfid f0,f0",
                           "frsp f0,f0", "stfs f0,12(r3)", "blr"))[1]
        self.assertTrue(cs)
        self.assertIn("(float)(int)v0;", cs[0])

    def test_a_local_callee_is_hidden(self):
        a = 0x10000
        # no nop after the call: the compiler knew the callee bound locally
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (bl(a + 12, 0x10200), "bl 0x10200"), (0, "addi r1,r1,112"),
                (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        _, cs = codes(rows, a)
        self.assertIn('extern void {callee:10200}(void) __attribute__((visibility("hidden")));',
                      cs[0])
        # a call that ends the function is a jump, to a local callee too
        _, cs = codes([(0, "addi r3,r3,8"), (0x48000200, "b 0x10204")], a)
        self.assertIn("{callee:10204}(char *) __attribute__", cs[0])
        # after a nop, the callee is an ordinary extern
        _, cs = codes(rows[:4] + [(NOP, "nop")] + rows[4:], a)
        self.assertNotIn("hidden", cs[0])

    def test_flags_order(self):
        _, variants = ppu_lift.lift_variants(rows_of("li r3,0", "blr"), 0x10000,
                                             FakeTarget({}, {}))
        self.assertEqual([f for _k, f, _c in variants[:3]], ppu_lift.FLAG_SETS)

    def test_what_the_lifter_does_not_know(self):
        for rows in (rows_of("beq 0x10", "blr"),            # a branch
                     rows_of("blr", "li r3,0", "blr"),       # an early return
                     rows_of("lwz r3,8(r4)", "nop"),         # no final return
                     rows_of("stw r5,8(r1)", "blr"),         # a local on the stack
                     rows_of("mr r3,r12", "blr")):           # a register read before it is written
            self.assertEqual(codes(rows), (None, []), rows)

    def test_seg_orders(self):
        self.assertEqual(len(ppu_lift.seg_orders(3)), 6)
        self.assertEqual(len(ppu_lift.seg_orders(5)), 8)

    def test_an_argument_compared_in_64_bits_is_a_narrow_one(self):
        """The caller extends it to the register; a word is compared in 32."""
        node = ppu_lift.Node
        p, zero = node("P", 0), node("K", 0)
        for kind, t in (("d", "unsigned char"), ("w", "int")):
            roles, _loads, _types = ppu_lift.analyse([("cond", node("cmp", kind, p, zero))], [], None)
            self.assertEqual(roles[0], t)

    def test_no_pointer_in_an_integer_operation(self):
        """A word the code both reaches memory with and masks."""
        _lifted, cs = codes(rows_of("lwz r9,0(r3)", "rlwinm r0,r3,0,0,27", "stw r0,4(r3)",
                                    "stw r9,8(r3)", "blr"))
        self.assertTrue(cs)
        for c in cs:
            self.assertIn("(unsigned int)p0 & ", c)

    def test_natural_orders(self):
        """The fields of each object upwards or downwards, the objects in
        the code's order or the other."""
        p, other = ppu_lift.Node("P", 0), ppu_lift.Node("P", 1)
        inner = ppu_lift.Node("A", p, 0x14)         # an object inside the first one

        def stores(*places):
            return [("store", "float", base, offset, None) for base, offset in places]
        run = stores((inner, 12), (inner, 0), (p, 4), (inner, 8), (p, 0x68))
        self.assertEqual(ppu_lift.natural_orders(run), [(2, 1, 3, 0, 4), (4, 0, 3, 1, 2)])
        run = stores((p, 4), (other, 8), (p, 0), (other, 0))
        self.assertEqual(ppu_lift.natural_orders(run),
                         [(2, 0, 3, 1), (3, 1, 2, 0), (0, 2, 1, 3), (1, 3, 0, 2)])
        self.assertEqual(ppu_lift.natural_orders([]), [()])

    def test_run_orders(self):
        """Every run in its natural order comes before one run in another."""
        p = ppu_lift.Node("P", 0)
        run = [("store", "int", p, offset, None) for offset in (4, 0, 8, 16, 12)]
        found = ppu_lift.run_orders([run, run[:2]], 60)
        self.assertEqual(found[0], ((0, 1, 2, 3, 4), (0, 1)))
        self.assertEqual(found[1], ((1, 0, 2, 4, 3), (1, 0)))
        self.assertEqual(found[2], ((3, 4, 2, 0, 1), (0, 1)))
        self.assertEqual(len(found), len(set(found)))
        self.assertLessEqual(len(ppu_lift.run_orders([run] * 5, 60)), 60)


# ---------------------------------------------------------------- objdump
LISTING = """
functions.bin:     file format binary


Disassembly of section .data:

0000000000000000 <.data>:
   0:	38 60 00 00 	li      r3,0
   4:	4e 80 00 20 	blr
   8:	60 00 00 00 	nop
   c:	4e 80 00 20 	blr
"""


class InstructionsTest(unittest.TestCase):
    """The value each arithmetic instruction gives, in the C of a returning
    variant."""

    def returned(self, *texts):
        _lifted, cs = codes(rows_of(*texts))
        found = [c for c in cs if "return" in c]
        self.assertTrue(found, texts)
        return found[0]

    def test_indexed_load_and_store(self):
        self.assertIn("return *(unsigned int const *)(p0 + p1);",
                      self.returned("lwzx r3,r3,r4", "blr"))
        _lifted, cs = codes(rows_of("stwx r5,r3,r4", "blr"))
        self.assertIn("    *(unsigned int *)(p0 + p1) = p2;\n", cs[0])

    def test_unary(self):
        self.assertIn("return (~p0);", self.returned("not r3,r3", "blr"))
        self.assertIn("return (-p0);", self.returned("neg r3,r3", "blr"))

    def test_immediates(self):
        self.assertIn("return (p0 + 0x10000);", self.returned("addis r3,r3,1", "blr"))
        self.assertIn("return (0xa - p0);", self.returned("subfic r3,r3,10", "blr"))

    def test_signed_division_by_a_power_of_two(self):
        self.assertIn("return (p0 / 4);", self.returned("srawi r3,r3,2", "addze r3,r3", "blr"))
        # without the shift before it, the carry is not known
        self.assertIsNone(codes(rows_of("addze r3,r3", "blr"))[0])

    def test_and_with_complement(self):
        self.assertIn("return (p0 & (~p1));", self.returned("andc r3,r3,r4", "blr"))

    def test_fused_multiply_add(self):
        self.assertIn("return ((f0 * f1) + f2);", self.returned("fmadds f1,f1,f2,f3", "blr"))
        self.assertIn("return -((f0 * f1) - f2);", self.returned("fnmsubs f1,f1,f2,f3", "blr"))

    def test_doublewords(self):
        code = self.returned("sld r3,r3,r4", "blr")
        self.assertIn("unsigned long long {fn}(unsigned long long p0, int p1)", code)
        self.assertIn("return (p0 << p1);", code)
        self.assertIn("return (unsigned int)(p0 >> 32);",
                      self.returned("rldicl r3,r3,32,32", "blr"))

    def test_a_carry_return_compares_the_entire_doubleword(self):
        nonzero = self.returned("addic r0,r3,-1", "subfe r3,r0,r3", "blr")
        self.assertIn("((unsigned long long)p0 != (unsigned long long)0)", nonzero)
        zero = self.returned("subfic r0,r3,0", "adde r3,r3,r0", "blr")
        self.assertIn("((unsigned long long)p0 == (unsigned long long)0)", zero)
        # A different input, overwritten source or other carry producer
        # does not establish the same predicate.
        for rows in [("addic r0,r3,-1", "subfe r3,r0,r4"),
                     ("subfic r3,r3,0", "adde r3,r3,r3"),
                     ("subfic r0,r3,1", "adde r3,r0,r3")]:
            with self.subTest(rows=rows):
                self.assertIsNone(codes(rows_of(*rows, "blr"))[0])

    def test_xoris_applies_the_immediate_in_the_high_half_of_the_word(self):
        self.assertIn("(p0 ^ 0x80000000)", self.returned("xoris r3,r3,32768", "blr"))
        self.assertIn("0x10007", self.returned("li r3,7", "xoris r3,r3,1", "blr"))

    def test_integer_division_preserves_the_operand_width(self):
        for insn, ctype in (("divw", "int"), ("divwu", "unsigned int"),
                            ("divd", "long long"), ("divdu", "unsigned long long")):
            with self.subTest(insn=insn):
                self.assertIn("((%s)p0 / (%s)p1)" % (ctype, ctype),
                              self.returned(insn + " r3,r3,r4", "blr"))

    def test_a_reciprocal_is_a_divisor_only_over_the_whole_input_domain(self):
        word = ppu_lift.Node("P", 0)
        def product(m):
            return ppu_lift.Node("OP", "mulhwu", word, ppu_lift.Node("K", m))

        for divisor, shift in ((144, 5), (384, 8)):
            scale = 1 << (32 + shift)
            magic = (scale + divisor - 1) // divisor
            width = (0xffffffff // divisor).bit_length()
            quotient = ppu_lift.reciprocal_quotient(product(magic), shift, width)
            self.assertEqual(quotient.args[3].args, (divisor,))
            for x in (0, 1, divisor - 1, divisor, divisor + 1, 0xfffffffe, 0xffffffff):
                self.assertEqual(x * magic >> (32 + shift), x // divisor)
            self.assertIsNone(ppu_lift.reciprocal_quotient(product(magic), shift, width - 1))
        self.assertIsNone(ppu_lift.reciprocal_quotient(product(0), 1, 32))
        self.assertIsNone(ppu_lift.reciprocal_quotient(product(0x55555556), 0, 32))

    def test_contiguous_insertions_have_a_big_endian_bit_field_form(self):
        _, generated = codes(rows_of("li r6,0", "rldimi r6,r4,41,20",
                                     "std r6,0(r3)", "blr"))
        union = next(s for s in generated if "union {" in s)
        self.assertIn("unsigned long long : 20;", union)
        self.assertIn("unsigned long long value : 3;", union)
        self.assertIn("unsigned long long : 41;", union)
        self.assertIn("bits0.word = 0;", union)
        self.assertIn("bits0.field.value = p1;", union)
        self.assertIn("= bits0.word;", union)
        self.assertTrue(any("union {" not in s for s in generated))

    def test_overlapping_stores_use_one_union_view(self):
        _, generated = codes(rows_of("li r6,0", "rldimi r6,r4,41,20",
                                     "std r6,0(r3)", "stw r5,4(r3)", "blr"))
        view = next(s for s in generated if "union packed_word {" in s)
        self.assertIn("->whole =", view)
        self.assertIn("->words[1] =", view)
        _, separate = codes(rows_of("li r6,0", "rldimi r6,r4,41,20",
                                    "std r6,0(r3)", "stw r5,8(r3)", "blr"))
        self.assertFalse(any("union packed_word {" in s for s in separate))

    def test_an_insert_preserves_the_bits_outside_its_field(self):
        _, generated = codes(rows_of("ld r5,0(r3)", "rldimi r5,r4,8,40",
                                     "std r5,0(r3)", "blr"))
        regular = next(s for s in generated if "union {" not in s)
        self.assertIn("0xffffffffff0000ffULL", regular)
        self.assertIn("0xffff00ULL", regular)
        self.assertEqual(ppu_lift.doubleword_mask(60, 3), 0xf00000000000000f)

    def test_external_indexed_read_uses_the_observed_element_stride(self):
        target = FakeTarget({0x10000: BASE}, {BASE + 4: 0x10200000})
        rows = rows_of("slwi r5,r4,2", "lwz r9,4(r2)", "extsw r5,r5", "lwzx r3,r9,r5", "blr")
        lifted, forms = codes(rows, target=target)
        addr, width, code = ppu_lift.indexed_table(lifted)
        self.assertEqual((addr, width), (0x10200000, 4))
        self.assertIn("extern const unsigned int g_10200000[];", code)
        self.assertIn("return g_10200000[p1];", code)
        self.assertIn(code, forms)
        sh = SimpleNamespace(type=1, flags=2, addr=addr, size=4)
        elf = SimpleNamespace(sections=lambda: [sh])
        m = {"key": "001|indexed-table", "code": code}
        self.assertEqual(lift_bodies.readonly_indexed_table(m, rows, 0x10000, target, elf), addr)
        for sh.flags, sh.size in ((6, 4), (3, 4), (2, 3)):
            self.assertIsNone(lift_bodies.readonly_indexed_table(m, rows, 0x10000, target, elf))
        bad, _ = codes(rows_of("slwi r5,r4,1", "lwz r9,4(r2)", "extsw r5,r5",
                               "lwzx r3,r9,r5", "blr"), target=target)
        self.assertIsNone(ppu_lift.indexed_table(bad))

    def test_indexed_return_can_load_a_table_from_the_source_object(self):
        rows = rows_of("lwz r9,12(r3)", "slwi r5,r4,2", "extsw r5,r5", "lwzx r3,r9,r5", "blr")
        lifted, _ = codes(rows)
        base, _, code = ppu_lift.indexed_table(lifted)
        self.assertIsNone(base)
        self.assertIn("const unsigned int *table;", code)
        self.assertIn("return p0->table[p1];", code)

    def test_global_address_is_widened_before_adding_only_without_a_truncation(self):
        g = ppu_lift.Node("G", 0x80010000)
        offset = ppu_lift.Node("A", g, 32)
        narrowed = ppu_lift.Node("Z", offset)
        call = {"snap": {0: offset, 1: narrowed}, "fsnap": [], "nf": 0, "since": [0, 1]}
        self.assertTrue(ppu_lift.has_global_offset([call]))
        ppu_lift.set_arity(call, 2, "pack", wide_globals=True)
        first, second = [n for n, _ in call["args"]]
        self.assertEqual(first.args, ("global-offset", g, 32))
        self.assertIs(second, narrowed)
        self.assertEqual(ppu_lift.arg_type(first, {}, set(), {}), "unsigned long long")
        self.assertEqual(ppu_lift.c_expr(first, ppu_lift.Ctx(set(), {})),
                         "((unsigned long long)(unsigned int)g_80010000 + 0x20)")
        ppu_lift.set_arity(call, 2, "pack")
        self.assertIs(call["args"][0][0], offset)

    def test_every_global_is_widened_in_its_own_mode(self):
        g = ppu_lift.Node("G", 0x80010000)
        offset = ppu_lift.Node("A", g, 8)
        calls = [{"snap": {0: g}, "fsnap": [], "nf": 0, "since": [0]},
                 {"snap": {0: offset}, "fsnap": [], "nf": 0, "since": [0]}]
        self.assertEqual(ppu_lift.offset_modes(calls, []),
                         [(False, False), (True, False), ("every", False)])
        ppu_lift.set_arity(calls[0], 1, "pack", wide_globals=True)
        self.assertIs(calls[0]["args"][0][0], g)
        ppu_lift.set_arity(calls[0], 1, "pack", wide_globals="every")
        self.assertEqual(ppu_lift.c_expr(calls[0]["args"][0][0], ppu_lift.Ctx(set(), {})),
                         "((unsigned long long)(unsigned int)g_80010000)")
        # without a sum of the global, the global is handed as it is
        self.assertEqual(ppu_lift.offset_modes(calls[:1], []), [(False, False)])

    def test_wide_offsets_preserve_register_and_pointer_widths(self):
        base = ppu_lift.Node("P", 0)
        offset = ppu_lift.Node("A", base, -16)
        converted = ppu_lift.wide_offset(offset, False, True)
        scalar = ppu_lift.Ctx(set(), {}, {0: "unsigned long long"})
        pointer = ppu_lift.Ctx(set(), {}, {0: "char *"})
        self.assertEqual(ppu_lift.c_expr(converted, scalar), "((unsigned long long)p0 - 0x10)")
        self.assertEqual(ppu_lift.c_expr(converted, pointer),
                         "((unsigned long long)(unsigned int)p0 - 0x10)")
        narrowed = ppu_lift.Node("Z", offset)
        self.assertIs(ppu_lift.wide_offset(narrowed, True, True), narrowed)

    def test_global_offset_return_has_narrow_and_wide_forms(self):
        target = FakeTarget({0x10000: 0x90000}, {0x90004: 0x10010000})
        _, variants = codes(rows_of("lwz r3,4(r2)", "addi r3,r3,16", "blr"), target=target)
        self.assertTrue(any("unsigned long long {fn}" in c and "(unsigned int)g_10010000" in c
                            for c in variants))
        self.assertTrue(any("char *{fn}" in c for c in variants))

    def test_doubleword_fields_keep_the_high_bits(self):
        self.assertIn("((unsigned long long)p0 << 58)",
                      self.returned("rldicr r3,r3,58,5", "blr"))
        self.assertIn("((unsigned long long)p0 << 32) & 0x3ffffff00000000ULL",
                      self.returned("rldic r3,r3,32,6", "blr"))
        self.assertIn("((unsigned long long)p0 >> 57) & 0x1ULL",
                      self.returned("rldicl r3,r3,7,63", "blr"))

    def test_clear_the_middle_of_a_doubleword(self):
        self.assertIn("return ((unsigned long long)p0 & 0xfc000000ffffffffULL);",
                      self.returned("rldicl r4,r3,6,26", "rotldi r3,r4,58", "blr"))

    def test_packed_doubleword_keeps_the_low_word_truncation(self):
        code = self.returned("rldicr r5,r3,0,31", "clrldi r6,r4,32", "or r3,r5,r6", "blr")
        self.assertIn("p0 & 0xffffffff00000000ULL", code)
        self.assertIn("p1 & 0xffffffffULL", code)
        narrowed = self.returned("clrldi r4,r3,32", "clrldi r4,r4,6",
                                 "rldicr r3,r4,0,47", "blr")
        self.assertIn("p0 & 0xffff0000ULL", narrowed)

    def test_doubleword_rotations_without_a_single_shift(self):
        for text in ("rotldi r3,r3,13", "rldic r3,r3,40,50", "rldicr. r3,r3,0,32"):
            with self.subTest(text=text):
                self.assertFalse(any("return " in code for code in codes(rows_of(text, "blr"))[1]))

    def test_materialized_comparison(self):
        def result(cmp, mask, shift):
            return self.returned(cmp, "mfocrf r3,%d" % mask,
                                 "rlwinm r3,r3,%d,31,31" % shift, "blr")

        self.assertIn("((int)p0 < (int)p1)", result("cmpw cr7,r3,r4", 1, 29))
        self.assertIn("((unsigned int)p0 == (unsigned int)7)", result("cmplwi r3,7", 128, 3))
        self.assertIn("((long long)p0 > (long long)p1)", result("cmpd cr2,r3,r4", 32, 10))
        self.assertIn("(f0 > f1)", result("fcmpu cr7,f1,f2", 1, 30))
        truncated = self.returned("clrldi r5,r3,32", "cmpld cr7,r5,r4", "mfocrf r3,1",
                                  "rlwinm r3,r3,29,31,31", "blr")
        self.assertIn("p0 & 0xffffffffULL", truncated)

    def test_a_copied_bit_keeps_the_original_comparison(self):
        code = self.returned("fcmpu cr7,f1,f2", "crnot 4*cr7+eq,4*cr7+lt",
                             "li r5,1", "mfocrf r3,1", "rlwinm r3,r3,31,31,31", "blr")
        # !(a < b) also holds for an unordered pair of floats.
        self.assertIn("(!(f0 < f1))", code)
        code = self.returned("cmpwi cr7,r3,7", "li r3,3", "cmpwi cr1,r4,9", "mfocrf r3,1",
                             "rlwinm r3,r3,31,31,31", "blr")
        self.assertIn("((int)p0 == (int)7)", code)

    def test_overwritten_comparison_replaces_its_negation(self):
        code = self.returned("cmpwi cr7,r3,1", "crnot 4*cr7+eq,4*cr7+lt",
                             "cmpwi cr7,r4,2", "mfocrf r3,1", "rlwinm r3,r3,31,31,31", "blr")
        self.assertIn("((int)p1 == (int)2)", code)
        self.assertNotIn("(!", code)

    def test_condition_extraction_does_not_cross_a_store(self):
        rows = rows_of("cmplw cr7,r3,r4", "stw r5,0(r6)", "mfocrf r3,1",
                       "rlwinm r3,r3,29,31,31", "blr")
        self.assertIsNone(codes(rows)[0])

    def test_condition_word_requires_the_selected_comparison_bit(self):
        for compare, mask, extract in [
                ("cmpw cr6,r3,r4", 1, "rlwinm r3,r3,29,31,31"),
                ("cmpw cr7,r3,r4", 2, "rlwinm r3,r3,29,31,31"),
                ("cmpw cr7,r3,r4", 1, "rlwinm r3,r3,0,31,31"),
                ("cmpw cr7,r3,r4", 1, "rlwinm r3,r3,29,30,31"),
                ("cmpw cr7,r3,r4", 1, "rlwinm r4,r3,29,31,31")]:
            with self.subTest(compare=compare, mask=mask, extract=extract):
                self.assertIsNone(codes(rows_of(compare, "mfocrf r3,%d" % mask, extract, "blr"))[0])

    def test_merged_bits_need_a_branch(self):
        lifted, cs = codes(rows_of("fcmpu cr7,f1,f2", "cror 4*cr7+eq,4*cr7+lt,4*cr7+eq",
                                   "mfcr r3", "blr"))
        self.assertIsNone(lifted)
        self.assertEqual(cs, [])


class FrameTest(unittest.TestCase):
    """What the code keeps in its frame: an argument whose address it
    takes, its locals, and the TOC around a call through a pointer."""

    def test_an_argument_whose_address_is_taken(self):
        a = 0x10000
        # the argument is stored in its home in the caller's parameter area
        rows = [(0, "stdu r1,-112(r1)"), (0x7C8802A6, "mflr r4"), (0, "stw r3,160(r1)"),
                (0, "addi r3,r1,160"), (0, "std r4,128(r1)"),
                (bl(a + 20, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "ld r0,128(r1)"),
                (0, "mtlr r0"), (0, "addi r1,r1,112"), (BLR, "blr")]
        lifted, cs = codes(rows, a)
        self.assertEqual(lifted.frame, 112)
        self.assertEqual(lifted.homes, {0: "unsigned int"})
        self.assertTrue(any("{callee:10200}(&p0);" in c for c in cs))
        self.assertTrue(all(" l0" not in c for c in cs))

    def test_a_local_the_callee_fills(self):
        a = 0x10000
        # the locals start 112 bytes above the stack pointer
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "addi r5,r1,112"),
                (0, "std r0,144(r1)"), (bl(a + 16, 0x10200), "bl 0x10200"),
                (0, "lwz r3,112(r1)"), (0, "ld r0,144(r1)"), (0, "addi r1,r1,128"),
                (0, "mtlr r0"), (BLR, "blr")]
        lifted, cs = codes(rows, a)
        self.assertEqual(lifted.frame, 128)
        plain = [c for c in cs if "    unsigned int l0;\n" in c and "return" in c]
        self.assertTrue(plain)
        self.assertIn("{callee:10200}(p0, p1, &l0);", plain[0])
        self.assertIn("return l0;", plain[0])
        # the local may be larger than what the code reaches
        padded = [c for c in cs if "struct {fn}_l0 {" in c and "return" in c]
        self.assertTrue(padded)
        self.assertIn("    char pad_4[12];\n", padded[0])
        self.assertIn("return l0.f_0;", padded[0])

    def test_a_local_that_fills_the_room_keeps_the_frame(self):
        a = 0x10000
        # 40 bytes from the local to the saved r31; the compiler gives the
        # locals a multiple of 16 bytes, and 48 would make the frame larger
        rows = [(0, "stdu r1,-160(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r31,152(r1)"),
                (0, "std r0,176(r1)"), (0, "mr r31,r3"), (0, "addi r4,r1,112"),
                (bl(a + 24, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "mr r3,r31"),
                (bl(a + 36, 0x10300), "bl 0x10300"), (NOP, "nop"), (0, "ld r0,176(r1)"),
                (0, "ld r31,152(r1)"), (0, "addi r1,r1,160"), (0, "mtlr r0"), (BLR, "blr")]
        lifted, cs = codes(rows, a)
        self.assertEqual(lifted.frame, 160)
        self.assertTrue(any("    char l0[32];\n" in c for c in cs))
        self.assertFalse(any("char l0[40]" in c for c in cs))

    def test_a_word_held_across_a_call_and_copied_to_an_argument(self):
        a = 0x10000
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r31,120(r1)"),
                (0, "std r0,144(r1)"), (0, "lwz r31,4(r3)"),
                (bl(a + 20, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "mr r3,r31"),
                (0, "lwz r4,0(r3)"), (bl(a + 36, 0x10300), "bl 0x10300"), (NOP, "nop"),
                (0, "ld r0,144(r1)"), (0, "ld r31,120(r1)"), (0, "addi r1,r1,128"),
                (0, "mtlr r0"), (BLR, "blr")]
        lifted, _cs = codes(rows, a)
        # the copy from the register the call preserved, not the load
        self.assertEqual(lifted.calls[1]["copied"], [0])
        self.assertEqual(lifted.calls[0]["copied"], [])

    @staticmethod
    def ten_arguments(after=()):
        a = 0x10000
        rows = [(0, "stdu r1,-144(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r0,160(r1)")] + \
            [(0, "li r%d,%d" % (3 + i, i + 1)) for i in range(8)] + \
            [(0, "li r0,9"), (0, "std r0,112(r1)"), (0, "li r11,10"), (0, "std r11,120(r1)"),
             (bl(a + 4 * 15, 0x10200), "bl 0x10200"), (NOP, "nop")] + list(after) + \
            [(0, "ld r0,160(r1)"), (0, "addi r1,r1,144"), (0, "mtlr r0"), (BLR, "blr")]
        return codes(rows, a)

    def test_the_arguments_past_the_eighth_are_on_the_stack(self):
        # the ninth and tenth are the doublewords the code stores from
        # 112 bytes above the stack pointer, before a call that sets r10
        lifted, cs = self.ten_arguments()
        self.assertEqual(lifted.calls[0]["arity"], (10, 10))
        self.assertTrue(any("{callee:10200}(1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa);" in c and " l0" not in c
                            for c in cs))

    def test_a_float_takes_the_place_of_an_argument(self):
        """A float in a register has a slot too: the one the code leaves
        out between two it stores."""
        a = 0x10000
        rows = [(0, "stdu r1,-144(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r0,160(r1)")] + \
            [(0, "li r%d,%d" % (3 + i, i + 1)) for i in range(8)] + \
            [(0, "li r0,9"), (0, "std r0,112(r1)"), (0, "li r11,10"), (0, "std r11,128(r1)"),
             (0, "lfs f1,0(r12)"), (bl(a + 4 * 16, 0x10200), "bl 0x10200"), (NOP, "nop"),
             (0, "ld r0,160(r1)"), (0, "addi r1,r1,144"), (0, "mtlr r0"), (BLR, "blr")]
        rows[2:2] = [(0, "mr r12,r3")]
        rows[-6] = (bl(a + 4 * 17, 0x10200), "bl 0x10200")
        _lifted, cs = codes(rows, a)
        self.assertTrue(any(re.search(r"\(1, 2, 3, 4, 5, 6, 7, 8, 9, [^,]+, (0xa|10)\);", c)
                            for c in cs), cs[:1])

    def test_a_slot_the_code_reads_back_is_a_local(self):
        lifted, _cs = self.ten_arguments([(0, "ld r3,112(r1)")])
        self.assertEqual(lifted.calls[0]["arity"], (8, 8))

    def test_a_local_the_code_writes(self):
        a = 0x10000
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "stw r4,112(r1)"),
                (0, "addi r5,r1,112"), (0, "li r4,8"), (0, "std r0,144(r1)"),
                (bl(a + 24, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "ld r0,144(r1)"),
                (0, "addi r1,r1,128"), (0, "mtlr r0"), (BLR, "blr")]
        _lifted, cs = codes(rows, a)
        self.assertTrue(any("    l0 = p1;\n" in c and "{callee:10200}(p0, 8, &l0);" in c
                            for c in cs))

    def test_an_address_taken_before_the_home_is_stored(self):
        a = 0x10000
        # the compiler hands &p0 over, then stores p0 in its home
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "addi r4,r1,112"),
                (0, "std r0,144(r1)"), (0, "li r5,2"), (0, "mr r0,r3"),
                (0, "addi r3,r1,176"), (0, "sth r0,112(r1)"), (0, "sth r0,176(r1)"),
                (bl(a + 36, 0x10200), "bl 0x10200"), (0, "ld r0,144(r1)"),
                (0, "lhz r3,112(r1)"), (0, "addi r1,r1,128"), (0, "mtlr r0"), (BLR, "blr")]
        lifted, cs = codes(rows, a)
        self.assertEqual(lifted.homes, {0: "unsigned short"})
        self.assertTrue(any("(unsigned short p0)" in c and "    l0 = p0;\n"
                            "    {callee:10200}(&p0, &l0, 2);\n    return l0;" in c for c in cs))

    def test_a_struct_passed_by_value(self):
        a = 0x10000
        # eight bytes in r4, stored in their home and read a word at a time
        rows = [(0, "stdu r1,-112(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r4,168(r1)"),
                (0, "std r0,128(r1)"), (0, "lwz r4,168(r1)"), (0, "lwz r5,172(r1)"),
                (bl(a + 24, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "ld r0,128(r1)"),
                (0, "addi r1,r1,112"), (0, "mtlr r0"), (BLR, "blr")]
        lifted, cs = codes(rows, a)
        self.assertEqual(lifted.homes, {1: "unsigned long long"})
        self.assertTrue(any("struct {fn}_p1 {\n    unsigned int f_0;\n    unsigned int f_4;\n};" in c
                            and "(int p0, struct {fn}_p1 p1)" in c
                            and "{callee:10200}(p0, p1.f_0, p1.f_4);" in c for c in cs), cs[:1])

    def test_two_words_stored_and_handed_on_in_one_register(self):
        # the words lie in a local whose address the code does not take,
        # and read back as one doubleword: they are the call's argument
        a = 0x10000
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "lwz r9,4(r3)"),
                (0, "std r0,144(r1)"), (0, "lwz r11,0(r3)"), (0, "stw r9,116(r1)"),
                (0, "stw r11,112(r1)"), (0, "ld r3,112(r1)"),
                (bl(a + 32, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "ld r0,144(r1)"),
                (0, "addi r1,r1,128"), (0, "mtlr r0"), (BLR, "blr")]
        target = FakeTarget({}, {}, arities={0x10200: 1})
        code = next(c for c in codes(rows, a, target)[1] if "u0" in c)
        self.assertIn("struct {fn}_u0 {\n    unsigned int f_0;\n    unsigned int f_4;\n};", code)
        self.assertIn("    struct {fn}_u0 u0;\n", code)
        self.assertIn("    u0.f_4 = *(unsigned int const *)(p0 + 0x4);\n", code)
        self.assertRegex(code, r"\{callee:10200\}\(\(.* \| .* << 32\)\)\);")
        # one word alone is a local the lifter does not know
        self.assertFalse(codes([r for r in rows if r[1] != "stw r9,116(r1)"], a, target)[1])

    def test_a_home_that_is_never_stored(self):
        rows = [(0, "stdu r1,-128(r1)"), (0, "addi r3,r1,176"), (0, "lwz r3,0(r3)"),
                (0, "addi r1,r1,128"), (BLR, "blr")]
        self.assertIsNone(codes(rows)[0])

    def test_a_local_with_no_frame(self):
        # below the stack pointer: the area a function with no frame may use
        rows = rows_of("addi r9,r1,-16", "li r0,1", "clrldi r9,r9,32", "stw r0,-16(r1)",
                       "lbz r3,0(r9)", "extsb r3,r3", "blr")
        lifted, cs = codes(rows)
        self.assertIsNone(lifted.frame)
        self.assertTrue(any("    l0 = 1;\n" in c and "&l0" in c for c in cs), cs[:1])

    def test_the_link_registers_register_reused_for_a_local(self):
        a = 0x10000
        # r0 held the return address; once the code writes it, a store of
        # it is a local's, not a save
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r0,144(r1)"),
                (0, "li r0,0"), (0, "stw r0,112(r1)"), (0, "addi r4,r1,112"),
                (bl(a + 24, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "lwz r3,112(r1)"),
                (0, "ld r0,144(r1)"), (0, "addi r1,r1,128"), (0, "mtlr r0"), (BLR, "blr")]
        _lifted, cs = codes(rows, a)
        self.assertTrue(any("    l0 = 0;\n    {callee:10200}(p0, &l0);\n    return l0;" in c
                            for c in cs))

    def test_a_float_a_call_returns(self):
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (bl(a + 12, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "frsp f1,f1"),
                (0, "addi r1,r1,112"), (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        _lifted, cs = codes(rows, a)
        # rounded to single precision: the callee returns a double
        self.assertIn("extern double {callee:10200}(void);\n\nfloat {fn}(void)\n{\n"
                      "    double r0 = {callee:10200}();\n    return (float)r0;\n}\n", cs)

    CALL = [(0x7C0802A6, "mflr r0"), (0, "stdu r1,-112(r1)"), (0, "std r0,128(r1)"),
            (bl(0x1000C, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "ld r0,128(r1)"),
            (0, "addi r1,r1,112"), (0, "mtlr r0"), (BLR, "blr")]

    def test_a_float_argument_takes_a_slot(self):
        # h(y * 2, 7): the float in f1 takes the first slot, 7 the second
        _lifted, cs = codes([(0, "fadds f1,f1,f1"), (0, "li r4,7")] + self.CALL, 0x10000 - 8)
        self.assertTrue(any("extern void {callee:10200}(float, int);" in c
                            and "{callee:10200}((f0 + f0), 7);" in c for c in cs))

    def test_a_float_argument_after_the_integers(self):
        _lifted, cs = codes([(0, "fadds f1,f2,f2"), (0, "li r4,1")] + self.CALL, 0x10000 - 8)
        self.assertTrue(any("{callee:10200}(p0, 1, (f1 + f1));" in c for c in cs))

    def test_a_float_argument_passed_on(self):
        # h(x, y, 5): the function passes on the float it received
        _lifted, cs = codes([(0, "li r5,5")] + self.CALL, 0x10000 - 4)
        self.assertTrue(any("void {fn}(int p0, float f0)\n{\n    {callee:10200}(p0, f0, 5);" in c
                            for c in cs))

    def returning(self, rows):
        """The variants that return a value, with their flags."""
        lifted = ppu_lift.lift(rows_of(*rows), 0x10000, FakeTarget({}, {}))
        return [(f, c) for _k, f, c in ppu_lift.variants(lifted) if "return" in c]

    def test_a_float_stored_as_an_integer(self):
        lifted = ppu_lift.lift(rows_of("fctiwz f1,f1", "addi r3,r3,24", "stfiwx f1,0,r3", "blr"),
                               0x10000, FakeTarget({}, {}))
        self.assertIn("void {fn}(char *p0, float f0)\n{\n    *(int *)(p0 + 0x18) = (int)f0;\n}\n",
                      [c for _k, _f, c in ppu_lift.variants(lifted)])

    def test_a_float_converted_through_a_slot(self):
        # the integer goes through a slot below the stack pointer
        found = self.returning(["addi r9,r1,-16", "fctiwz f0,f1", "stfiwx f0,0,r9",
                                "lwz r3,-16(r1)", "extsw r3,r3", "blr"])
        self.assertIn("int {fn}(float f0)\n{\n    return (int)f0;\n}\n", [c for _f, c in found])
        found = self.returning(["fctidz f0,f1", "stfd f0,-16(r1)", "ld r3,-16(r1)",
                                "clrldi r3,r3,32", "blr"])
        self.assertIn("unsigned int {fn}(float f0)\n{\n    return (unsigned int)f0;\n}\n",
                      [c for _f, c in found])

    def test_an_integer_converted_to_a_float(self):
        found = self.returning(["std r3,-16(r1)", "lfd f0,-16(r1)", "fcfid f0,f0",
                                "frsp f1,f0", "blr"])
        self.assertIn("float {fn}(unsigned int p0)\n{\n    return (float)p0;\n}\n",
                      [c for _f, c in found])

    def test_fast_math(self):
        # a `fsel` is only -ffast-math's, and so is a square root in line; the
        # difference compared with zero, as the instruction does: written
        # `f0 >= f1`, the compiler makes a minimum of it, another `fsel`
        found = self.returning(["fsubs f0,f1,f2", "fsel f1,f0,f2,f1", "blr"])
        self.assertIn(("-O2 -falign-functions=4 -ffast-math",
                       "float {fn}(float f0, float f1)\n{\n"
                       "    return (f0 - f1 >= 0.0f ? f1 : f0);\n}\n"),
                      found)
        self.assertTrue(all(ppu_lift.FAST in f for f, _c in found))
        found = self.returning(["fsqrts f1,f1", "blr"])
        self.assertIn("float {fn}(float f0)\n{\n    return __builtin_sqrtf(f0);\n}\n",
                      [c for _f, c in found])
        # a square root alone may be the plain flags': the compiler drops the
        # call of a root it knows is not negative - tried first without it
        flags = [f for f, _c in found]
        self.assertEqual(flags[0], ppu_lift.FLAGS)
        self.assertIn(ppu_lift.FLAGS + " " + ppu_lift.FAST, flags)
        self.assertEqual(ppu_lift.fast_of(["fsqrts f1,f1", "fsel f1,f0,f2,f1"]), "fsel")
        self.assertIsNone(ppu_lift.fast_of(["fadds f1,f1,f2", ""]))

    def test_a_stack_address_outside_the_frame_is_unknown(self):
        rows = [(0, "stdu r1,-112(r1)"), (0, "addi r3,r1,8"), (0, "addi r1,r1,112"),
                (BLR, "blr")]
        self.assertIsNone(codes(rows)[0])

    def test_a_call_through_a_pointer(self):
        # the pointer is the address of the function's descriptor: its code
        # address, then its TOC; the caller's TOC is saved around the call
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (0, "lwz r9,0(r3)"), (0, "lwz r10,24(r9)"), (0, "lwz r4,0(r10)"),
                (0, "std r2,40(r1)"), (0, "mtctr r4"), (0, "lwz r2,4(r10)"),
                (0x4E800421, "bctrl"), (0, "ld r2,40(r1)"), (0, "addi r1,r1,112"),
                (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        lifted, cs = codes(rows)
        self.assertEqual(len(lifted.calls), 1)
        self.assertIsNone(lifted.calls[0]["target"])
        self.assertIsNotNone(lifted.calls[0]["fnptr"])
        # the registers that lead to the function are no arguments of it
        self.assertEqual(lifted.calls[0]["arity"], (0, 1))
        one = [c for c in cs if "((void (*)(char *))v1)(p0);" in c]
        self.assertTrue(one)
        self.assertNotIn("extern", one[0])
        self.assertEqual(ppu_lift.callees(one[0]), [])

    def test_a_pointer_call_needs_its_descriptor(self):
        # the count register from elsewhere than the descriptor's first word
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (0, "std r2,40(r1)"), (0, "mtctr r3"), (0, "lwz r2,4(r4)"),
                (0x4E800421, "bctrl"), (0, "ld r2,40(r1)"), (0, "addi r1,r1,112"),
                (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        self.assertIsNone(codes(rows)[0])


class DisasmTest(unittest.TestCase):
    def test_parse_listing(self):
        out = ppu_disasm.parse_listing(LISTING, {0: 0x10000, 8: 0x20000})
        self.assertEqual(out, {0x10000: [(0x38600000, "li r3,0"), (BLR, "blr")],
                               0x20000: [(NOP, "nop"), (BLR, "blr")]})

    def test_blob(self):
        memory = {0x10000: b"\x01\x02\x03\x04", 0x20000: b"\x05\x06\x07\x08\x09\x0a\x0b\x0c"}
        elf = SimpleNamespace(read_vaddr=lambda a, n: memory[a][:n])
        blob, where = ppu_disasm.blob_of(elf, [(0x10000, 4), (0x20000, 8)])
        self.assertEqual(blob, memory[0x10000] + memory[0x20000])
        self.assertEqual(where, {0: 0x10000, 4: 0x20000})

    def test_command_decodes_zeros(self):
        command = ppu_disasm.objdump_command("w", "cell", "image")
        self.assertEqual(command[:3], ["docker", "run", "--rm"])
        self.assertIn("-z", command)
        self.assertTrue(command[-1].endswith(ppu_disasm.BLOB))


# ---------------------------------------------------------------- the screen
def words(*ws):
    return b"".join(struct.pack(">I", w) for w in ws)


def relocatable(text, functions, relocations, undefined, section=".text"):
    """A minimal big-endian relocatable ELF64: a code section (`.text`, or
    the name given), its relocations, a symbol table.  functions: (name,
    offset, size); relocations: (offset, type, symbol name); undefined:
    names of undefined symbols."""
    strtab = b"\0"
    names = {}
    for name in [f[0] for f in functions] + list(undefined):
        names[name] = len(strtab)
        strtab += name.encode() + b"\0"
    symbols = [struct.pack(">IBBHQQ", 0, 0, 0, 0, 0, 0)]
    index = {}
    for name, offset, size in functions:
        index[name] = len(symbols)
        symbols.append(struct.pack(">IBBHQQ", names[name], 0x12, 0, 1, offset, size))
    for name in undefined:
        index[name] = len(symbols)
        symbols.append(struct.pack(">IBBHQQ", names[name], 0x10, 0, 0, 0, 0))
    symtab = b"".join(symbols)
    rela = b"".join(struct.pack(">QQq", off, (index[sym] << 32) | typ, 0)
                    for off, typ, sym in relocations)
    shstr = b"\0" + section.encode() + b"\0.rela.text\0.symtab\0.strtab\0.shstrtab\0"
    offs = {n: shstr.index(b"\0" + n.encode() + b"\0") + 1 for n in
            (".rela.text", ".symtab", ".strtab", ".shstrtab")}
    offs[".text"] = 1
    body = bytearray(64)
    placed = {}
    for name, data in ((".text", text), (".rela.text", rela), (".symtab", symtab),
                       (".strtab", strtab), (".shstrtab", shstr)):
        placed[name] = (len(body), len(data))
        body += data
    shoff = len(body)
    headers = [struct.pack(">IIQQQQIIQQ", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)]
    spec = [(".text", 1, 0, 0), (".rela.text", 4, 3, 1), (".symtab", 2, 4, 0),
            (".strtab", 3, 0, 0), (".shstrtab", 3, 0, 0)]
    for name, typ, link, info in spec:
        off, size = placed[name]
        headers.append(struct.pack(">IIQQQQIIQQ", offs[name], typ, 0, 0, off, size, link, info,
                                   4, 24 if typ in (2, 4) else 0))
    body += b"".join(headers)
    struct.pack_into(">Q", body, 0x28, shoff)
    struct.pack_into(">3H", body, 0x3A, 64, len(headers), 5)
    return bytes(body)


class ScreenTest(unittest.TestCase):
    def test_elf_functions(self):
        text = words(0x38600000, BLR, 0x48000001, NOP)
        data = relocatable(text, [("f1", 0, 8), ("f2", 8, 8)], [(8, 10, "sub_10200_0")],
                           ["sub_10200_0"])
        funcs = ppu_screen.elf_functions(data)
        self.assertEqual(funcs["f1"], (words(0x38600000, BLR), []))
        self.assertEqual(funcs["f2"], (words(0x48000001, NOP), [(0, 10, "sub_10200_0")]))

    def test_elf_functions_in_sections_of_their_own(self):
        text = words(0x48000001, NOP, BLR)
        data = relocatable(text, [(".f2", 0, 12)], [(0, 10, "sub_10200_0")], ["sub_10200_0"],
                           section=".text.f2")
        self.assertEqual(ppu_screen.elf_functions(data),
                         {"f2": (text, [(0, 10, "sub_10200_0")])})
        data = relocatable(text, [(".f2", 0, 12)], [], [], section=".data")
        self.assertEqual(ppu_screen.elf_functions(data), {})

    def test_equal_words(self):
        self.assertTrue(ppu_screen.compare(0x10000, words(0x38600000, BLR), [],
                                           words(0x38600000, BLR)))
        self.assertFalse(ppu_screen.compare(0x10000, words(0x38600001, BLR), [],
                                            words(0x38600000, BLR)))
        self.assertFalse(ppu_screen.compare(0x10000, words(BLR), [], words(0x38600000, BLR)))

    def test_call_by_its_target(self):
        body = words(0x7C0802A6, 0x48000001, NOP)
        retail = words(0x7C0802A6, bl(0x10004, 0x10200), ppu_screen.TOC_RESTORE)
        rel = [(4, ppu_screen.R_PPC64_REL24, "sub_10200_7")]
        self.assertTrue(ppu_screen.compare(0x10000, body, rel, retail))
        rel = [(4, ppu_screen.R_PPC64_REL24, "sub_10300_7")]
        self.assertFalse(ppu_screen.compare(0x10000, body, rel, retail))
        # the TOC restore stands only after a call
        self.assertFalse(ppu_screen.compare(0x10000, words(NOP), [],
                                            words(ppu_screen.TOC_RESTORE)))

    def test_tail_call_by_its_target(self):
        jump = bl(0x10004, 0x10200) & ~1
        rel = [(4, ppu_screen.R_PPC64_REL24, "sub_10200_7")]
        self.assertTrue(ppu_screen.compare(0x10000, words(0x7C0802A6, 0x48000000), rel,
                                           words(0x7C0802A6, jump)))
        # a call does not stand for a jump, nor a jump for a call
        self.assertFalse(ppu_screen.compare(0x10000, words(0x7C0802A6, 0x48000001), rel,
                                            words(0x7C0802A6, jump)))
        self.assertFalse(ppu_screen.compare(0x10000, words(0x7C0802A6, 0x48000000), rel,
                                            words(0x7C0802A6, jump | 1)))

    def test_differences(self):
        body = words(0x38600000, 0x38800000, BLR)
        retail = words(0x38600000, 0x38800001, BLR, BLR)
        self.assertEqual(ppu_screen.differences(0x10000, body, [], retail), [4])
        self.assertFalse(ppu_screen.compare(0x10000, body, [], retail))

    def test_toc_relocations(self):
        # lwz r9,0(r2) against lwz r9,-0x7FF8(r2): the displacement is the link's
        rel = [(2, ppu_screen.R_PPC64_TOC16, ".TOC.")]
        self.assertTrue(ppu_screen.compare(0, words(0x81220000), rel, words(0x81228008)))
        self.assertFalse(ppu_screen.compare(0, words(0x81420000), rel, words(0x81228008)))
        # ld r9,0(r2): the low two bits are the opcode's
        rel = [(2, ppu_screen.R_PPC64_TOC16_DS, ".TOC.")]
        self.assertTrue(ppu_screen.compare(0, words(0xE9220000), rel, words(0xE9228008)))
        self.assertFalse(ppu_screen.compare(0, words(0xE9220000), rel, words(0xE9228009)))
        # a relocation the screen does not know
        self.assertFalse(ppu_screen.compare(0, words(0x81220000), [(2, 1, "x")],
                                            words(0x81220000)))

    def test_unit_text(self):
        index = {}
        parts = ppu_screen.unit_text([(0x10000, "000|k", "-O2", "void {fn}(void)\n{\n"
                                       "    {callee:10200}(g_10230000);\n}\n")], "t0_0",
                                     index)
        self.assertEqual(index, {("t0_0", "c_10000_0"): (0x10000, "000|k")})
        self.assertIn("sub_10200_10000_0(g_10230000_10000_0);", parts["c_10000_0"])

    def test_failed_variants_do_not_hide_their_siblings(self):
        # The compiler rejects one definition per invocation. Six bad
        # variants and a good one all belong to the same retail address.
        def compile_units(units, run, cell, image):
            for name, flags in units:
                prefix = os.path.join(run, name)
                with open(prefix + ".c", encoding="utf-8") as src:
                    names = re.findall(r"int (c_\w+)\(void\)", src.read())
                bad = next((fn for fn in names if not fn.endswith("_6")), None)
                if bad is None:
                    with open(prefix + ".o", "wb") as obj:
                        obj.write(" ".join(names).encode())
                else:
                    with open(prefix + ".err", "w", encoding="utf-8") as err:
                        err.write("In function '%s':\n%s: invalid candidate\n" % (bad, diagnostic))

        def functions(data, pads, toc1):
            return {name: (b"abcd", []) for name in data.decode().split()}

        elf = SimpleNamespace(read_vaddr=lambda address, size: b"abcd")
        cands = [(0x10000, str(i), "-O2", "int {fn}(void) { return 1; }") for i in range(7)]
        for diagnostic in ("error", "internal compiler error"):
            with self.subTest(diagnostic=diagnostic), tempfile.TemporaryDirectory() as tmp, \
                    patch.object(ppu_screen, "compile_units", compile_units), \
                    patch.object(ppu_screen, "elf_functions", functions):
                got = ppu_screen.screen(cands, elf, {0x10000: 4}, tmp, "", None, detail=True)
                self.assertEqual(got[(0x10000, "6")], (True, b"abcd", []))
                self.assertTrue(all(got[(0x10000, str(i))] is None for i in range(6)))

    def test_unattributed_compiler_failure_stops_the_screen(self):
        def compile_units(units, run, cell, image):
            for name, flags in units:
                with open(os.path.join(run, name + ".err"), "w", encoding="utf-8") as err:
                    err.write("compiler unavailable")

        with tempfile.TemporaryDirectory() as tmp, patch.object(ppu_screen, "compile_units", compile_units):
            with self.assertRaisesRegex(RuntimeError, "compiler unavailable"):
                ppu_screen.screen([(0, "k", "-O2", "int {fn}(void);")], None, {}, tmp, "", None)

    def test_failing_functions(self):
        err = ("t0_0.c: In function 'c_10000_0':\nt0_0.c:3: error: expected ';'\n"
               "t0_0.c: In function 'c_10000_1':\nt0_0.c:9: warning: unused\n")
        self.assertEqual(ppu_screen.failing_functions(err), {"c_10000_0"})
        self.assertEqual(ppu_screen.failing_functions(
            "In function ‘first’:\nwarning: unused\nAt top level:\nerror: bad declaration\n"
            "In function ‘second’:\nerror: bad expression\n"), {"second"})


# ---------------------------------------------------------------- the header
def toc_meta(lifted, code, name="sub_10000"):
    return dict(disc=0x10000, size=12, paired=None, pair=None, kinds=["G"], callees=[],
                globals=[0x10100000], toc=lifted.base, slots=lifted.slots,
                flags="-O2 -falign-functions=4", key="001|r3", code=code)


class BodyTextTest(unittest.TestCase):
    def setUp(self):
        target = FakeTarget({0x10000: BASE}, {BASE - 0x7FF8: 0x10100000})
        rows = rows_of("lwz r9,-32760(r2)", "lwz r3,0(r9)", "blr")
        self.lifted = ppu_lift.lift(rows, 0x10000, target)
        self.code = ("extern char g_10100000[];\n\nunsigned int sub_10000(void)\n{\n"
                     "    return *(unsigned int const *)(g_10100000 + 0x0);\n}\n")
        self.ctx = body_text.Context(set(), set(), 3)

    def test_the_gate_reads_the_claim(self):
        text, title = body_text.body_file("sub_10000", toc_meta(self.lifted, self.code),
                                          self.lifted, "lwz r9,-32760(r2)", self.ctx)
        self.assertTrue(all(len(line) <= 79 for line in text.splitlines()))
        claim = vb.parse_claim("sub_10000.c", text)
        self.assertEqual((claim.disc, claim.size), (0x10000, 12))
        self.assertEqual(claim.toc["disc"], BASE)
        self.assertEqual(claim.slot["disc"], BASE - 0x7FF8)
        self.assertEqual(claim.callees["g_10100000"][0], 0x10100000)
        self.assertEqual(title, "An accessor: it returns a value it reads or computes.")
        self.assertIn("one of the disc's three", text)
        self.assertIn("`lwz r9,-0x7FF8(r2)`", text)
        self.assertIn("return *(const unsigned int *)g_10100000;", text)

    def test_two_tests_in_one_value_are_explained(self):
        code = self.code.replace("{\n    return",
                                 "{\n    _Bool c0 = p0 != 0 && sub_20000(p0) != 0;\n    return")
        m = toc_meta(self.lifted, code)
        text, _title = body_text.body_file("sub_10000", m, self.lifted, "lwz r9,-32760(r2)",
                                           self.ctx)
        self.assertIn("The tests in one value.", text)
        text, _title = body_text.body_file("sub_10000", toc_meta(self.lifted, self.code),
                                           self.lifted, "lwz r9,-32760(r2)", self.ctx)
        self.assertNotIn("The tests in one value.", text)

    def test_checks_that_fail_into_one_block_are_explained(self):
        code = self.code.replace("{\n    return", "{\n    _Bool c0 = p0 == 0 || sub_20000(p0) == 0;"
                                 "\n    if (c0)\n        goto e0;\n    return")
        m = toc_meta(self.lifted, code)
        text, _title = body_text.body_file("sub_10000", m, self.lifted, "lwz r9,-32760(r2)",
                                           self.ctx)
        self.assertIn("The checks in one value.", text)
        self.assertNotIn("The tests in one value.", text)
        text, _title = body_text.body_file("sub_10000", toc_meta(self.lifted, self.code),
                                           self.lifted, "lwz r9,-32760(r2)", self.ctx)
        self.assertNotIn("The checks in one value.", text)

    def test_a_condition_held_first_is_explained(self):
        code = self.code.replace("{\n    return", "{\n    _Bool t0 = p0 != 0 && p0 != 4;"
                                 "\n    if (t0)\n        p0 = 0;\n    return")
        m = toc_meta(self.lifted, code)
        text, _title = body_text.body_file("sub_10000", m, self.lifted, "lwz r9,-32760(r2)",
                                           self.ctx)
        self.assertIn("The condition held first.", text)
        self.assertNotIn("The tests in one value.", text)
        text, _title = body_text.body_file("sub_10000", toc_meta(self.lifted, self.code),
                                           self.lifted, "lwz r9,-32760(r2)", self.ctx)
        self.assertNotIn("The condition held first.", text)

    def test_a_truth_value_handed_on_is_explained(self):
        code = self.code.replace("{\n    return", "{\n    sub_20000((p0 != 0));\n    return")
        code = "extern void sub_20000(_Bool);\n" + code
        m = toc_meta(self.lifted, code)
        text, _title = body_text.body_file("sub_10000", m, self.lifted, "lwz r9,-32760(r2)",
                                           self.ctx)
        self.assertIn("The truth value handed on.", text)
        m = toc_meta(self.lifted, "extern _Bool sub_20000(int);\n" + self.code)
        text, _title = body_text.body_file("sub_10000", m, self.lifted, "lwz r9,-32760(r2)",
                                           self.ctx)
        self.assertNotIn("The truth value handed on.", text)
        text, _title = body_text.body_file("sub_10000", toc_meta(self.lifted, self.code),
                                           self.lifted, "lwz r9,-32760(r2)", self.ctx)
        self.assertNotIn("The truth value handed on.", text)

    def test_a_word_handed_on_whole_is_explained(self):
        code = "struct sub_10000_word {\n    unsigned int w;\n};\n\n" + self.code
        m = toc_meta(self.lifted, code)
        text, _title = body_text.body_file("sub_10000", m, self.lifted, "lwz r9,-32760(r2)",
                                           self.ctx)
        self.assertIn("The word handed on whole.", text)
        self.assertIn("`struct sub_10000_word` stands for", text)
        self.assertNotIn("stands for what a pointer points to", text)
        text, _title = body_text.body_file("sub_10000", toc_meta(self.lifted, self.code),
                                           self.lifted, "lwz r9,-32760(r2)", self.ctx)
        self.assertNotIn("The word handed on whole.", text)

    def test_package_reasons(self):
        m = toc_meta(self.lifted, self.code)
        self.assertIn("does not place it", body_text.package_reason(m, self.ctx))
        m.update(paired=0x10008, pair="order")
        self.assertIn("TOC base and slot are not measured", body_text.package_reason(m, self.ctx))
        m.update(slots=[])
        self.assertIn("the package is not run for this source",
                      body_text.package_reason(m, self.ctx))

    def test_the_floats_the_callee_reads(self):
        # the float the first call returns is still in f1 at the second,
        # which the code hands an integer computed from it
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-128(r1)"),
                (bl(a + 12, 0x10200), "bl 0x10200"), (NOP, "nop"),
                (0, "addi r9,r1,112"), (0, "fctiwz f1,f1"), (0, "stfiwx f1,0,r9"),
                (0, "lwz r3,112(r1)"), (bl(a + 36, 0x10300), "bl 0x10300"), (NOP, "nop"),
                (0, "addi r1,r1,128"), (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        arities = {0x10200: 1, 0x10300: 1}
        _, found = codes(rows, a, FakeTarget({}, {}, arities=arities,
                                             float_arities={0x10200: 0, 0x10300: 0}))
        # the word read back is not extended: its type is unsigned
        self.assertIn("extern void {callee:10300}(unsigned int);", found[0])
        self.assertIn("{callee:10300}((int)r0);", found[0])
        # a callee that reads one float gets the float the call returned
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-128(r1)"),
                (bl(a + 12, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "li r3,2"),
                (bl(a + 24, 0x10300), "bl 0x10300"), (NOP, "nop"),
                (0, "addi r1,r1,128"), (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        _, found = codes(rows, a, FakeTarget({}, {}, arities=arities,
                                             float_arities={0x10200: 0, 0x10300: 1}))
        self.assertIn("extern void {callee:10300}(int, float);", found[0])
        self.assertIn("{callee:10300}(2, r0);", found[0])

    def test_a_float_takes_the_position_the_callee_does_not_read(self):
        # r4 only holds the address the word in r5 is loaded from
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-128(r1)"),
                (0, "lfs f1,8(r3)"), (0, "lwz r4,4(r3)"), (0, "lwz r5,0(r4)"),
                (bl(a + 24, 0x10300), "bl 0x10300"), (NOP, "nop"),
                (0, "addi r1,r1,128"), (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        _, found = codes(rows, a, FakeTarget({}, {}, arities={0x10300: 3},
                                             float_arities={0x10300: 1},
                                             positions={0x10300: {0, 2}}))
        self.assertIn("extern void {callee:10300}(char *, float, unsigned int);", found[0])

    def test_the_floats_of_a_routine_that_reads_the_last_register(self):
        # all eight may be a variadic routine's, which saves them; not seven
        target = FakeTarget({}, {}, arities={0x10300: 8}, float_arities={0x10300: 1},
                            positions={0x10300: set(range(8))})
        self.assertIsNone(target.float_arity(0x10300))
        self.assertIsNone(target.read_positions(0x10300))
        target.positions[0x10300] -= {2}
        self.assertEqual(target.float_arity(0x10300), 1)
        self.assertEqual(target.read_positions(0x10300), {0, 1, 3, 4, 5, 6, 7})

    def test_a_register_with_no_value_in_a_float_s_position(self):
        # after a call r4 holds nothing: the callee does not read it
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-128(r1)"),
                (bl(a + 12, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "li r5,7"),
                (bl(a + 24, 0x10300), "bl 0x10300"), (NOP, "nop"),
                (0, "addi r1,r1,128"), (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        _, found = codes(rows, a, FakeTarget({}, {}, arities={0x10200: 0, 0x10300: 3},
                                             float_arities={0x10200: 0, 0x10300: 1},
                                             positions={0x10300: {2}}))
        # r3 is not read either: the float takes the first position free
        self.assertFalse(found and "None" in found[0])
        _, found = codes(rows, a, FakeTarget({}, {}, arities={0x10200: 0, 0x10300: 3},
                                             float_arities={0x10200: 0, 0x10300: 1},
                                             positions={0x10300: {0, 2}}))
        self.assertIn("{callee:10300}(r0, r0, 7);", found[0])

    def test_a_word_loaded_through_its_own_register(self):
        # `lwz r4,0(r4)`, the address computed in the argument's register: a
        # structure of one word is tried too
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (0, "lwz r4,8(r3)"), (0, "lwz r4,0(r4)"), (bl(a + 20, 0x10200), "bl 0x10200"),
                (NOP, "nop"), (0, "addi r1,r1,112"), (0, "ld r0,16(r1)"), (0, "mtlr r0"),
                (BLR, "blr")]
        lifted, _found = codes(rows, a, FakeTarget({}, {}))
        self.assertEqual(lifted.calls[0]["direct"], [1])

    def test_a_result_converted_to_a_float(self):
        # the high word cleared, as the compiler converts an `unsigned int`
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-128(r1)"),
                (bl(a + 12, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "clrldi r5,r3,32"),
                (0, "std r5,112(r1)"), (0, "lfd f1,112(r1)"), (0, "fcfid f0,f1"),
                (0, "frsp f1,f0"), (bl(a + 40, 0x10300), "bl 0x10300"), (NOP, "nop"),
                (0, "addi r1,r1,128"), (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        _, found = codes(rows, a, FakeTarget({}, {}, arities={0x10200: 0, 0x10300: 0},
                                             float_arities={0x10200: 0, 0x10300: 1}))
        self.assertIn("extern unsigned int {callee:10200}(void);", found[0])
        self.assertIn("(float)r0", found[0])

    def test_a_local_ends_at_the_slot_of_a_conversion(self):
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-176(r1)"),
                (0, "std r31,168(r1)"), (0, "mr r31,r3"), (0, "addi r3,r1,112"),
                (bl(a + 24, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "addi r9,r1,128"),
                (0, "lfs f1,0(r31)"), (0, "fctiwz f1,f1"), (0, "stfiwx f1,0,r9"),
                (0, "lwz r3,128(r1)"), (bl(a + 52, 0x10300), "bl 0x10300"), (NOP, "nop"),
                (0, "ld r31,168(r1)"), (0, "addi r1,r1,176"), (0, "ld r0,16(r1)"),
                (0, "mtlr r0"), (BLR, "blr")]
        lifted, found = codes(rows, a)
        self.assertEqual(lifted.temps, {128 - 176})
        self.assertTrue(any("char l0[16];" in c for c in found))
        self.assertFalse(any("char l0[48];" in c for c in found))

    def test_a_register_nothing_reads_is_an_argument(self):
        # the caller writes r5 and reads it nowhere: the call hands it,
        # though the callee reads one argument
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (0, "li r5,7"), (bl(a + 16, 0x10200), "bl 0x10200"),
                (NOP, "nop"), (0, "addi r1,r1,112"), (0, "ld r0,16(r1)"), (0, "mtlr r0"),
                (BLR, "blr")]
        lifted, found = codes(rows, a, FakeTarget({}, {}, arities={0x10200: 1}))
        self.assertEqual(lifted.calls[0]["unread"], [2])
        self.assertIn("{callee:10200}(p0, p1, 7);", found[0])
        m = {"callees": [("sub_10200", 0x10200)],
             "code": ("extern void sub_10200(char *, int, int);\n\n"
                      "void sub_10000(char *p0)\n{\n}\n")}
        said = body_text.arity_text(m, lifted,
                                    body_text.Context(set(), set(), 3, {0x10200: 1}.get))
        self.assertEqual(len(said), 1)
        self.assertIn("hands it three, more than the one", said[0])
        self.assertIn("wrote in `r5`", said[0])

    def test_an_expression_too_large_to_write(self):
        # each sum doubles the expression the float is written with
        tail = [(0, "stfs f1,0(r3)"), (BLR, "blr")]
        self.assertTrue(codes([(0, "fadds f1,f1,f1")] * 10 + tail)[1])
        self.assertEqual(codes([(0, "fadds f1,f1,f1")] * 12 + tail), (None, []))

    def test_a_product_the_compiler_wrote_as_shifts(self):
        # 384 = 512 - 128, and 9 = 8 + 1
        rows = [(0, "rlwinm r9,r3,9,0,22"), (0, "rlwinm r0,r3,7,0,24"), (0, "subf r0,r0,r9"),
                (0, "stw r0,0(r4)"), (BLR, "blr")]
        self.assertIn("= (p0 * 0x180);", codes(rows)[1][0])
        rows = [(0, "slwi r9,r3,3"), (0, "add r0,r9,r3"), (0, "stw r0,0(r4)"), (BLR, "blr")]
        self.assertIn("= (p0 * 9);", codes(rows)[1][0])
        # two different values stay a sum
        rows = [(0, "slwi r9,r3,3"), (0, "add r0,r9,r5"), (0, "stw r0,0(r4)"), (BLR, "blr")]
        self.assertIn("<< 3", codes(rows)[1][0])

    def test_a_word_shifted_as_a_doubleword(self):
        # rotated right by 8 and masked from bit 40: the word shifted right
        # by 8, zero-extended to be converted
        rows = [(0, "rldicl r0,r3,56,40"), (0, "std r0,-16(r1)"), (0, "lfd f0,-16(r1)"),
                (0, "fcfid f0,f0"), (0, "frsp f0,f0"), (0, "stfs f0,0(r4)"), (BLR, "blr")]
        self.assertIn("= (float)(p0 >> 8);", codes(rows)[1][0])
        # a narrower mask keeps fewer bits
        rows = [(0, "rldicl r0,r3,40,59"), (0, "stw r0,0(r4)"), (BLR, "blr")]
        self.assertIn("= ((p0 >> 0x18) & 0x1f);", codes(rows)[1][0])

    ROUNDING = ["sradi r9,r3,53", "clrldi r11,r3,53", "addi r9,r9,1", "addi r11,r11,2047",
                "cmpldi cr7,r9,2", "or r11,r11,r3", "rldicr r11,r11,0,52"]
    CONVERTED = ["std r11,-16(r1)", "lfd f0,-16(r1)", "fcfid f0,f0", "frsp f0,f0",
                 "stfs f0,0(r4)"]

    def test_a_signed_integer_rounded_and_converted(self):
        # rounded to 53 bits unless it fits, the branch over a `mr` that
        # keeps the value: one conversion
        rows = rows_of(*self.ROUNDING) + [(0x409C0008, "bge cr7,0x24"), (0, "mr r11,r3")] + \
            rows_of(*self.CONVERTED, "blr")
        self.assertFalse(ppu_branch.has_branch(rows))
        found = codes(rows)[1]
        self.assertIn("void {fn}(long long p0, char *p1)", found[0])
        self.assertIn("*(float *)(p1 + 0x0) = (float)(long long)p0;", found[0])
        # an int needs no cast to a doubleword
        rows = rows_of("extsw r3,r3", *self.ROUNDING) + \
            [(0x409C0008, "bge cr7,0x28"), (0, "mr r11,r3")] + rows_of(*self.CONVERTED, "blr")
        self.assertIn("= (float)(int)p0;", codes(rows)[1][0])

    def test_an_integer_converted_with_the_keeping_out_of_line(self):
        # the branch goes to a `mr` after the end of the function, which
        # branches back
        rows = rows_of(*self.ROUNDING) + [(0x419C0020, "blt cr7,0x3c")] + \
            rows_of(*self.CONVERTED, "blr", "nop") + \
            [(0, "mr r11,r3"), (0x4BFFFFE0, "b 0x20")]
        self.assertFalse(ppu_branch.has_branch(rows))
        self.assertIn("= (float)(long long)p0;", codes(rows)[1][0])
        # a branch back elsewhere is no conversion the lifter knows
        rows[-1] = (0x4BFFFFDC, "b 0x1c")
        self.assertTrue(ppu_branch.has_branch(rows))

    def test_a_bit_cleared_by_two_rotations(self):
        # rotated right by 4, the top bit cleared, rotated back: bit 3 cleared
        rows = [(0, "lbz r0,121(r3)"), (0, "rlwinm r0,r0,28,1,31"), (0, "rotlwi r0,r0,4"),
                (0, "stb r0,121(r3)"), (BLR, "blr")]
        self.assertIn("(*(unsigned char const *)(p0 + 0x79) & 0xfffffff7);", codes(rows)[1][0])
        # a rotation not undone is no value the lifter writes
        rows = [(0, "rlwinm r0,r3,28,1,31"), (0, "stw r0,0(r4)"), (BLR, "blr")]
        with self.assertRaises(ppu_lift.Unknown):
            ppu_lift.lift(rows, 0x10000, FakeTarget({}, {}))
        rows = [(0, "rlwinm r0,r3,28,1,31"), (0, "rotlwi r0,r0,3"), (0, "stw r0,0(r4)"),
                (BLR, "blr")]
        with self.assertRaises(ppu_lift.Unknown):
            ppu_lift.lift(rows, 0x10000, FakeTarget({}, {}))

    def test_a_struct_value_built_in_two_registers(self):
        # four floats put two by two in the halves of r7 and r8, from zero,
        # and stored as two doublewords: a struct of four floats
        rows = [(0, "stfs f1,-16(r1)"), (0, "lwz r9,-16(r1)"), (0, "li r7,0"),
                (0, "li r8,0"), (0, "li r0,0"), (0, "rldimi r7,r9,32,0"),
                (0, "stfs f2,-16(r1)"), (0, "lwz r11,-16(r1)"), (0, "rldimi r7,r11,0,32"),
                (0, "rldimi r8,r0,0,32"), (0, "rldimi r8,r0,32,0"),
                (0, "std r7,32(r3)"), (0, "std r8,40(r3)"), (BLR, "blr")]
        lifted, found = codes(rows)
        self.assertEqual([e[1] for e in lifted.events], ["struct {fn}_vec4"])
        code = found[0]
        self.assertIn("} __attribute__((aligned(16)));", code)
        self.assertIn("static inline struct {fn}_vec4 {fn}_vec4(float x, float y, "
                      "float z, float w)", code)
        # at an offset from its base, the store is to a field of a struct
        self.assertIn("((struct {fn}_v0 *)p0)->f_20 = {fn}_vec4(f0, f1, 0.0f, 0.0f);", code)
        self.assertIn("    char pad_0[0x20];\n    struct {fn}_vec4 f_20;\n", code)
        # half a struct stored alone is no store the lifter knows
        with self.assertRaises(ppu_lift.Unknown):
            ppu_lift.lift(rows[:-2] + [(BLR, "blr")], 0x10000, FakeTarget({}, {}))

    def test_a_struct_copied_and_read_as_floats(self):
        # the doublewords of a struct loaded, their words moved to float
        # registers through the stack: a copy of the struct, its fields read
        rows = [(0, "ld r10,24(r3)"), (0, "ld r9,16(r3)"), (0, "rldicl r0,r10,32,32"),
                (0, "rldicl r7,r9,32,32"), (0, "stw r0,-16(r1)"), (0, "lfs f0,-16(r1)"),
                (0, "stw r10,-16(r1)"), (0, "lfs f12,-16(r1)"), (0, "stw r9,-16(r1)"),
                (0, "fmuls f0,f12,f0"), (0, "lfs f11,-16(r1)"), (0, "stw r7,-16(r1)"),
                (0, "lfs f12,-16(r1)"), (0, "fadds f13,f11,f12"), (0, "stfs f0,4(r4)"),
                (0, "stfs f13,0(r4)"), (BLR, "blr")]
        code = codes(rows)[1][0]
        self.assertIn("struct {fn}_vec4 s0 = *(struct {fn}_vec4 const *)(p0 + 0x10);", code)
        self.assertIn("*(float *)(p1 + 0x4) = (s0.w * s0.z);", code)
        self.assertIn("*(float *)(p1 + 0x0) = (s0.y + s0.x);", code)
        # a copy needs no function that makes one
        self.assertNotIn("static inline", code)

    def returned(self, *reads):
        """The variants of a function that hands a call the address of a
        local of 16 bytes (`r3`), then does `reads` and returns f1."""
        a = 0x10000
        rows = [(0, "stdu r1,-144(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r0,160(r1)"),
                (0, "addi r3,r1,112"), (bl(a + 16, 0x10200), "bl 0x10200"), (NOP, "nop")]
        rows += [t if isinstance(t, tuple) else (0, t) for t in reads]
        rows += [(0, "ld r0,160(r1)"), (0, "mtlr r0"), (0, "addi r1,r1,144"), (BLR, "blr")]
        return codes(rows, a)[1]

    def test_a_struct_a_call_returns(self):
        # the slot read back as doublewords whose words become floats: the
        # callee returns a struct of four floats, at a hidden first argument
        cs = self.returned("ld r9,112(r1)", "ld r10,120(r1)", "rldicl r0,r9,32,32",
                           "rldicl r11,r10,32,32", "stw r9,128(r1)", "lfs f0,128(r1)",
                           "stw r0,128(r1)", "lfs f12,128(r1)", "stw r11,128(r1)",
                           "lfs f13,128(r1)", "fadds f11,f12,f0", "fadds f1,f11,f13")
        code = next(c for c in cs if "float {fn}(void)" in c)
        self.assertIn("extern struct {fn}_vec4 {callee:10200}(void);", code)
        self.assertIn("    struct {fn}_vec4 r0 = {callee:10200}();\n", code)
        self.assertIn("return ((r0.x + r0.y) + r0.z);", code)
        self.assertNotIn("l0", code)
        # the second half read as a word: a struct of three floats
        cs = self.returned("ld r9,112(r1)", "lwz r10,120(r1)", "rldicl r0,r9,32,32",
                           "stw r10,128(r1)", "lfs f1,128(r1)")
        code = next(c for c in cs if "float {fn}(void)" in c)
        self.assertIn("struct {fn}_vec3 {\n    float x;\n    float y;\n    float z;\n}", code)
        self.assertIn("    struct {fn}_vec3 r0 = {callee:10200}();\n", code)
        self.assertIn("return r0.z;", code)

    def test_a_struct_a_call_returns_kept_in_a_local(self):
        # the slot copied whole to a local the code hands on, whose words
        # it reads as floats: the struct the call returns, assigned to it
        cs = self.returned("ld r9,112(r1)", "ld r10,120(r1)", "addi r3,r1,128",
                           "std r9,128(r1)", "std r10,136(r1)",
                           (bl(0x10000 + 44, 0x10300), "bl 0x10300"), "nop",
                           "lfs f0,132(r1)", "lfs f12,128(r1)", "fadds f1,f12,f0")
        code = next(c for c in cs if "float {fn}(void)" in c)
        self.assertIn("    struct {fn}_vec4 l0;\n", code)
        self.assertIn("    struct {fn}_vec4 r0 = {callee:10200}();\n    l0 = r0;\n", code)
        self.assertIn("{callee:10300}(&l0);", code)
        self.assertIn("return (l0.x + l0.y);", code)

    def test_a_struct_a_call_fills_and_the_code_reads(self):
        # the slot read as floats where they are: the callee fills a local
        cs = self.returned("lfs f1,116(r1)")
        self.assertFalse(any("_vec4 r0 = " in c for c in cs))
        self.assertTrue(any("{callee:10200}(&l0);" in c for c in cs), cs[:1])
        # its address used again: a local
        cs = self.returned("ld r9,112(r1)", "stw r9,128(r1)", "lfs f1,128(r1)",
                           "addi r3,r1,112", "bl 0x10300", "nop")
        self.assertFalse(any("_vec4 r0 = " in c for c in cs))

    def test_the_callee_s_arity(self):
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (0, "li r5,7"), (0, "stw r5,8(r3)"), (bl(a + 20, 0x10200), "bl 0x10200"),
                (NOP, "nop"), (0, "addi r1,r1,112"), (0, "ld r0,16(r1)"), (0, "mtlr r0"),
                (BLR, "blr")]
        # the caller's own registers: the value it stored is in r5
        _, found = codes(rows, a)
        self.assertIn("{callee:10200}(p0, p1, 7);", found[0])
        # the callee reads one: r5 is a temporary of the caller's
        _, found = codes(rows, a, FakeTarget({}, {}, arities={0x10200: 1}))
        self.assertIn("{callee:10200}(p0);", found[0])
        self.assertTrue(any("{callee:10200}(p0, p1, 7);" in c for c in found))
        # a variadic callee says nothing
        _, found = codes(rows, a, FakeTarget({}, {}, arities={0x10200: 8}))
        self.assertIn("{callee:10200}(p0, p1, 7);", found[0])
        # the text says which registers were the caller's own
        lifted = ppu_lift.lift(rows, a, FakeTarget({}, {}, arities={0x10200: 1}))
        m = {"callees": [("sub_10200", 0x10200)],
             "code": "extern void sub_10200(char *);\n\nvoid sub_10000(char *p0)\n{\n}\n"}
        ctx = body_text.Context(set(), set(), 3, {0x10200: 1}.get)
        said = body_text.arity_text(m, lifted, ctx)
        self.assertEqual(len(said), 1)
        self.assertIn("hands it one", said[0])
        self.assertIn("wrote in `r5` is its own", said[0])
        self.assertEqual(body_text.arity_text(m, lifted, body_text.Context(set(), set(), 3)), [])

    def test_the_calls_of_a_variadic_routine(self):
        """Each hands another number of arguments: those no code read."""
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (0, "li r3,1"), (0, "li r4,2"), (bl(a + 20, 0x10200), "bl 0x10200"), (NOP, "nop"),
                (0, "li r3,1"), (0, "li r4,3"), (0, "li r5,4"), (0, "li r6,5"),
                (bl(a + 44, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "li r3,0"),
                (0, "addi r1,r1,112"), (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        target = FakeTarget({}, {}, arities={0x10200: 8})
        target.variadic = {0x10200: 1}
        with patch.object(ppu_arity, "resolve", lambda _elf, callee: callee):
            _, found = codes(rows, a, target)
        self.assertTrue(any("(int, ...)" in c and "{callee:10200}(1, 2);" in c
                            and "{callee:10200}(1, 3, 4, 5);" in c for c in found), found[:1])
        # one that is not has one prototype
        _, found = codes(rows, a, FakeTarget({}, {}, arities={0x10200: 8}))
        self.assertFalse(any("..." in c for c in found))

    def test_a_call_through_an_import_stub(self):
        a = 0x10000
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (bl(a + 12, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "addi r1,r1,112"),
                (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        lifted = ppu_lift.lift(rows, a, FakeTarget({}, {}))
        code = "extern void sub_10200(void);\n\nvoid sub_10000(void)\n{\n    sub_10200();\n}\n"
        m = dict(disc=a, size=36, paired=None, pair=None, kinds=[], callees=[("sub_10200", 0x10200)],
                 globals=[], toc=None, slots=[], flags="-O2 -falign-functions=4", key="0", code=code)
        ctx = body_text.Context({0x10200}, {0x10200}, 3)
        text, title = body_text.body_file("sub_10000", m, lifted, None, ctx)
        self.assertEqual(title, "A wrapper: it calls `sub_10200`.")
        prose = " ".join(" ".join(line.strip().lstrip("*").split()) for line in text.splitlines())
        self.assertIn("the import stub of a system library's function", prose)
        self.assertEqual(vb.parse_claim("sub_10000.c", text).callees["sub_10200"][0], 0x10200)

    def test_a_call_through_a_pointer(self):
        rows = [(0x7C0802A6, "mflr r0"), (0, "std r0,16(r1)"), (0, "stdu r1,-112(r1)"),
                (0, "lwz r9,0(r3)"), (0, "lwz r10,24(r9)"), (0, "lwz r4,0(r10)"),
                (0, "std r2,40(r1)"), (0, "mtctr r4"), (0, "lwz r2,4(r10)"),
                (0x4E800421, "bctrl"), (0, "ld r2,40(r1)"), (0, "addi r1,r1,112"),
                (0, "ld r0,16(r1)"), (0, "mtlr r0"), (BLR, "blr")]
        lifted = ppu_lift.lift(rows, 0x10000, FakeTarget({}, {}))
        code = ("void sub_10000(char *p0)\n{\n    char *v0 = *(char *const *)p0;\n"
                "    char *v1 = *(char *const *)(v0 + 0x18);\n"
                "    ((void (*)(char *))v1)(p0);\n}\n")
        m = dict(disc=0x10000, size=60, paired=None, pair=None, kinds=[], callees=[],
                 globals=[], toc=None, slots=[], flags="-O2 -falign-functions=4", key="0",
                 code=code)
        text, title = body_text.body_file("sub_10000", m, lifted, None, self.ctx)
        self.assertEqual(title, "A wrapper: it calls a function through a pointer.")
        prose = " ".join(" ".join(line.strip().lstrip("*").split()) for line in text.splitlines())
        self.assertIn("It calls the function whose pointer is the 32-bit field at 0x18", prose)
        self.assertIn("and passes it its first argument.", prose)
        self.assertIn("owes nothing to the link step", prose)
        self.assertNotIn("The callees' prototypes", prose)
        self.assertNotIn(" * Callee", text)

    def test_the_frame(self):
        self.assertEqual(body_text.frame_text("    g(p0);\n", None), "")
        text = body_text.frame_text("    g(&p0);\n", SimpleNamespace(frame=112))
        self.assertIn("the address of its first argument", text)
        code = "    struct sub_10000_l0 l0;\n    unsigned int l1;\n    char l2[8];\n"
        self.assertEqual(body_text.LOCAL.findall(code), ["l0", "l1", "l2"])
        text = body_text.frame_text(code, SimpleNamespace(frame=144))
        self.assertIn("The locals `l0`, `l1` and `l2` are in the frame of 144 bytes", text)

    def test_style(self):
        self.assertEqual(body_text.style("    x = *(unsigned int const *)(p0 + 0x0) + -0x10;"),
                         "    x = *(const unsigned int *)p0 - 0x10;\n")
        self.assertEqual(body_text.style("    *(float *)(p0 + 0x24) = 8e-01f;"),
                         "    *(float *)(p0 + 0x24) = 0.8f;\n")
        long_call = "    sub_10200(%s);" % ", ".join("*(char *const *)(p0 + 0x%X)" % (8 * i)
                                                     for i in range(4))
        self.assertTrue(all(len(line) <= 79 for line in body_text.style(long_call).splitlines()))

    def test_the_slots_of_entries_apart_on_lines(self):
        slots = [0x88B2D8 + 0x10 * k for k in range(9)]
        self.assertTrue(body_text.apart({"slots": slots}))
        self.assertFalse(body_text.apart({"slots": [0x88B2D8, 0x88B2DC]}))
        # entries that follow each other, which the code reads in another order
        self.assertTrue(body_text.apart({"slots": [0x88B2D8, 0x88B2DC], "reordered": True}))
        self.assertFalse(body_text.gapped({"slots": [0x88B2D8, 0x88B2DC], "reordered": True}))
        listed = body_text.slot_list(slots, len(" * Slots    : "))
        lines = [" * Slots    : " + listed[0]] + listed[1:]
        lines[-1] += " (disc),"
        self.assertGreater(len(lines), 1)
        self.assertTrue(all(len(line) <= 79 for line in lines))
        head = "/*\n" + "\n".join(lines) + "\n *            the slots\n */"
        found = lift_bodies.vb.TOC_SLOTS.search(head)
        self.assertEqual([int(x, 16) for x in re.findall(r"0x([0-9A-F]{8})", found.group(1))],
                         slots)

    def test_kind_of(self):
        self.assertEqual(body_text.kind_of("A wrapper: it calls `x`."), "a wrapper")
        self.assertEqual(body_text.kind_of("A routine of two calls."), "a routine of two calls")


# ---------------------------------------------------------------- the chain
DRAFT_TOC = """/*
 * Address  : 0x00010000
 * Extent   : 0x00010000 .. 0x0001000C (12 bytes, 3 instructions)
 * TOC      : 0x00020000 (disc)
 * Slot     : 0x00018008 (disc)
 * Global   : `g_10100000`, at 0x10100000 (disc)
 * Flags    : -O2 -falign-functions=4
 */

extern char g_10100000[];

float sub_10000(void)
{
    *(float *)(g_10100000 + 0x4) = 0.8f;
    return 0.8f;
}
"""

DRAFT_CALL = """/*
 * Address  : 0x00010000
 * Extent   : 0x00010000 .. 0x00010024 (36 bytes, 9 instructions)
 * Callee   : `sub_10200`, at 0x00010200 (disc)
 * Flags    : -O2 -falign-functions=4
 */

extern void sub_10200(void);

void sub_10000(void)
{
    sub_10200();
}
"""


class ChainTest(unittest.TestCase):
    def test_controls_of_a_toc_reader(self):
        out = lift_bodies.controls_of(DRAFT_TOC)
        self.assertEqual(sorted(out), ["entries", "slot"])
        self.assertIn("Slot     : 0x0001800C", out["slot"])
        self.assertIn("at 0x10100004 (disc)", out["entries"])
        self.assertEqual(out["entries"].count("0.800000072f"), 2)
        for text in out.values():
            self.assertNotEqual(text, DRAFT_TOC)

    def test_controls_of_entries_apart(self):
        text = DRAFT_TOC.replace(" * Slot     : 0x00018008 (disc)",
                                 " * Slots    : 0x00018008, 0x00018010 (disc)")
        out = lift_bodies.controls_of(text)
        self.assertIn("Slots    : 0x0001800C, 0x00018014 (disc)", out["slot"])
        self.assertIn("at 0x10100004 (disc)", out["entries"])

    def test_controls_of_the_files_own_toc(self):
        text = DRAFT_TOC.replace(" * Slot     : 0x00018008 (disc)\n",
                                 " * Slot     : 0x00018008 (disc)\n * File TOC : 0x00020000 (disc)\n"
                                 " * File slots : 0x00020010, 0x00020018 (disc)\n")
        out = lift_bodies.controls_of(text)
        self.assertIn("File slots : 0x00020014, 0x0002001C (disc)", out["own"])
        self.assertIn("File TOC : 0x00020000 (disc)", out["own"])
        self.assertNotIn("own", lift_bodies.controls_of(DRAFT_TOC))

    def test_the_control_of_the_second_compiler(self):
        self.assertNotIn("compiler", lift_bodies.controls_of(DRAFT_TOC))
        lines = "\n".join(body_text.compiler_lines("4.0.2")) + "\n"
        text = DRAFT_TOC.replace(" * Flags    :", lines + " * Flags    :")
        changed = lift_bodies.controls_of(text)["compiler"]
        self.assertEqual(changed, text.replace("GCC 4.0.2", "GCC 4.1.1"))
        self.assertNotEqual(changed, text)

    CXX = ("/*\n * Symbol   : `sub_10000`\n * Address  : 0x00010000\n"
           " * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections\n */\n\n"
           "struct sub_10000_s0 {\n    bool f_0;\n};\n\n"
           'extern "C" {\nextern int sub_10200(int);\n}\n\n'
           'extern "C" void sub_10000(struct sub_10000_s0 *p0)\n{\n    p0->f_0 = (sub_10200(1) == 3);\n}\n')

    def test_the_control_of_the_language(self):
        self.assertEqual(lift_bodies.as_c(self.CXX),
                         "/*\n * Address  : 0x00010000\n * Flags    : -O2 -falign-functions=4\n */\n\n"
                         "struct sub_10000_s0 {\n    _Bool f_0;\n};\n\n"
                         "extern int sub_10200(int);\n\n"
                         "void sub_10000(struct sub_10000_s0 *p0)\n{\n"
                         "    p0->f_0 = (sub_10200(1) == 3);\n}\n")

    def test_a_class_with_a_destructor_has_no_text_in_c(self):
        self.assertIsNone(lift_bodies.as_c(self.CXX.replace("bool f_0;", "bool f_0;\n    ~sub_10000_s0() {}")))
        self.assertIsNone(lift_bodies.as_c(self.CXX.replace(
            "bool f_0;", "bool f_0;\n    sub_10000_s0(bool a_)\n        : f_0(a_) {}")))

    def test_a_file_of_two_functions_keeps_its_symbols(self):
        text = ("/*\n * Symbol   : `sub_1`\n * Symbol   : `sub_2`\n"
                " * Flags    : -O2 -fno-exceptions -ffunction-sections\n */\n\n"
                'extern "C" {\nint sub_1(void);\n}\n\nextern "C" int sub_1(void)\n{\n    return 1;\n}\n\n'
                'extern "C" int sub_2(void)\n{\n    return 2;\n}\n')
        out = lift_bodies.as_c(text)
        self.assertIn(" * Symbol   : `sub_1`\n * Symbol   : `sub_2`\n"
                      " * Flags    : -O2 -ffunction-sections\n", out)
        self.assertNotIn('extern "C"', out)

    def test_the_file_and_the_flags_of_a_body_in_cplusplus(self):
        m = {"flags": "-O2 -falign-functions=4 -frename-registers -fno-strict-aliasing"}
        self.assertEqual(body_text.file_name("sub_10000", m), "sub_10000.c")
        self.assertEqual(body_text.flag_lines(m), [" * Flags    : " + m["flags"]])
        m["cplusplus"] = True
        self.assertEqual(body_text.file_name("sub_10000", m), "sub_10000.cpp")
        lines = body_text.flag_lines(m)
        self.assertEqual(" ".join(x[13:].strip() for x in lines),
                         m["flags"] + " -fno-exceptions -ffunction-sections")
        self.assertLessEqual(max(map(len, lines)), 79)

    def test_controls_of_a_caller(self):
        out = lift_bodies.controls_of(DRAFT_CALL)
        self.assertEqual(list(out), ["other"])
        self.assertIn("at 0x00010204 (disc)", out["other"])

    def test_controls_of_a_returned_record(self):
        # a record a callee returns: the control drops its alignment
        text = DRAFT_CALL.replace(
            "extern void sub_10200(void);",
            "struct sub_10000_vec4 {\n    float x;\n    float y;\n    float z;\n    float w;\n"
            "} __attribute__((aligned(16)));\n\nextern struct sub_10000_vec4 sub_10200(void);") \
            .replace("    sub_10200();", "    struct sub_10000_vec4 r0 = sub_10200();")
        out = lift_bodies.controls_of(text)
        self.assertEqual(sorted(out), ["other", "record"])
        self.assertNotIn("aligned", out["record"])
        self.assertNotIn("record", lift_bodies.controls_of(DRAFT_CALL))

    def test_controls_of_a_leaf(self):
        leaf = DRAFT_CALL.replace(" * Callee   : `sub_10200`, at 0x00010200 (disc)\n", "") \
            .replace("    sub_10200();", "    *(int *)(p0 + 0x8) = 0;")
        out = lift_bodies.controls_of(leaf)
        self.assertIn("(p0 + 0xc)", out["other"])

    def test_second_flag_sets(self):
        plain, renamed, low = ppu_lift.FLAG_SETS
        info = {(0x100, "000|k"): (plain, "a", None), (0x100, "001|k"): (renamed, "a", None),
                (0x100, "002|k"): (low, "a", None),
                (0x200, "000|k"): (plain, "b", None), (0x200, "001|k"): (renamed, "b", None)}
        result = {(0x100, "000|k"): False, (0x100, "001|k"): False, (0x100, "002|k"): False,
                  (0x200, "000|k"): False, (0x200, "001|k"): True}
        second = lift_bodies.second_candidates(info, result)
        # only the function nothing matched, and only its -O2 variants
        self.assertEqual(sorted((a, k, f) for a, k, f, _c in second),
                         [(0x100, "a000|k", ppu_lift.SECOND_FLAG_SETS[0]),
                          (0x100, "a001|k", ppu_lift.SECOND_FLAG_SETS[1])])
        self.assertEqual(info[(0x100, "a001|k")][0], renamed + " " + ppu_lift.ALIASING)
        self.assertEqual(ppu_lift.ALL_FLAG_SETS[3:5], ppu_lift.SECOND_FLAG_SETS)
        self.assertEqual(ppu_lift.ALL_FLAG_SETS[5:7], ppu_lift.FAST_FLAG_SETS)
        # each again with -mminimal-toc, after them: the indices of the
        # others stay
        minimal = [f + " " + ppu_lift.MINIMAL_TOC for f in ppu_lift.ALL_FLAG_SETS[:7]]
        self.assertEqual(ppu_lift.ALL_FLAG_SETS[7:7 + len(minimal)], minimal)
        info = {(0x300, "000|k"): (minimal[0], "c", None), (0x300, "001|k"): (minimal[2], "c", None)}
        second = lift_bodies.second_candidates(info, {(0x300, "000|k"): False,
                                                      (0x300, "001|k"): False})
        self.assertEqual([f for _a, _k, f, _c in second], [minimal[3]])

    def test_compare_tuning_requires_an_unmatched_field_read(self):
        info = {(a, "k"): (ppu_lift.FLAGS, "code", None) for a in (1, 2, 3)}
        second = lift_bodies.second_candidates(info, {(1, "k"): True}, {1, 2})
        tuned = [(a, flags) for a, _, flags, _ in second if ppu_lift.COMPARE_TUNE in flags]
        self.assertEqual(tuned, [(2, ppu_lift.FLAGS + " " + ppu_lift.COMPARE_TUNE)])
        text = "/*\n * Flags    : %s -mminimal-toc\n */\n" % tuned[0][1]
        control = lift_bodies.controls_of(text)["tune"]
        self.assertEqual(control, text.replace(" " + ppu_lift.COMPARE_TUNE, ""))

    def test_global_offset_option_is_confined_to_unmatched_sources_with_a_sum(self):
        flags = ppu_lift.FLAGS
        info = {(a, "k"): (flags, expr, None) for a, expr in
                [(1, "g_10001000 + 0x18"), (2, "g_10001000"), (3, "g_10002000 + 4")]}
        second = lift_bodies.second_candidates(info, {(3, "k"): True})
        self.assertEqual([a for a, _, f, _ in second if ppu_lift.NO_SUM in f], [1])
        head = "/*\n * Flags    : %s %s\n */\n" % (flags, ppu_lift.NO_SUM)
        self.assertEqual(lift_bodies.controls_of(head)["nosum"], head.replace(" " + ppu_lift.NO_SUM, ""))

    def test_the_level_control(self):
        text = ("/*\n * Address  : 0x00010000\n * Flags    : -O1 -falign-functions=4\n */\n"
                "int f(void)\n{\n    return 0;\n}\n")
        self.assertIn(" * Flags    : -O2 -falign-functions=4\n",
                      lift_bodies.controls_of(text)["level"])
        self.assertNotIn("level", lift_bodies.controls_of(text.replace("-O1", "-O2")))
        # alone in a file, a function reads its file's own TOC from the first entry
        self.assertTrue(body_text.first_entries({"file_toc": 0x100,
                                                   "file_slots": [[0x108, "G"], [0x100, "KF"]]}))
        self.assertFalse(body_text.first_entries({"file_toc": 0x100,
                                                    "file_slots": [[0x104, "G"]]}))
        self.assertTrue(body_text.first_entries({"slots": []}))

    def test_a_long_path_is_cut_after_a_slash(self):
        path = "code/" + "directory/" * 8 + "file.cpp"
        pieces = body_text.literal_pieces('"%s"' % path, 60, 2)
        self.assertEqual("".join(p[1:-1] for p in pieces), path)
        self.assertTrue(all(p.endswith('/"') and len(p) <= 60 for p in pieces[:-1]))
        with self.assertRaises(ValueError):
            body_text.literal_pieces('"%s"' % ("a" * 90), 60, 2)

    def test_strings_with_others_between_them(self):
        near = {"slots": [0x100, 0x104], "literals": {"1008": "b", "1000": "seven c"}}
        self.assertFalse(body_text.strings_gapped(near))
        self.assertFalse(body_text.apart(near))
        # eight characters and a NUL take sixteen bytes
        self.assertTrue(body_text.strings_gapped(dict(near, literals={"1008": "b", "1000": "eight ch"})))
        far = dict(near, literals={"1010": "b", "1000": "seven c"})
        self.assertTrue(body_text.apart(far))
        own = dict(far, slots=[0x100], file_toc=0x200, file_slots=[[0x200, "G"], [0x204, "G"]])
        self.assertTrue(body_text.first_entries(own))
        self.assertTrue(body_text.laid(own))
        self.assertFalse(body_text.apart(own))
        self.assertFalse(body_text.laid(dict(own, literals=near["literals"])))

    def test_string_control_changes_a_plain_byte_before_an_escape(self):
        code = r'send("abc123\n");'
        self.assertEqual(lift_bodies.changed_string(code), r'send("abc122\n");')
        escaped = r'send("\x41\101\n");'
        self.assertEqual(lift_bodies.changed_string(escaped), escaped)

    def test_string_pool_neighbors_are_not_one_literal(self):
        code = ("extern char g_00001000[];\n"
                "void f(void) { take((unsigned long long)(unsigned int)g_00001000 + 32); }")
        self.assertIsNone(lift_bodies.with_literals(code, {0x1000: b"name"}))
        inside = code.replace("+ 32", "+ 2")
        self.assertIn('"name" + 2', lift_bodies.with_literals(inside, {0x1000: b"name"}))

    @staticmethod
    def image(data, flags=2):
        section = SimpleNamespace(addr=0x10000000, size=len(data), flags=flags, type=1)
        toc = SimpleNamespace(addr=0x20000, size=16, flags=3, type=1)
        words = struct.pack(">4I", 0x10000000, 0x10000000, 0x10000008, 0)
        return SimpleNamespace(
            sections=lambda: [section, toc],
            read_vaddr=lambda a, n: (words[a - 0x20000:][:n] if a < 0x10000000
                                     else data[a - 0x10000000:][:n]))

    def test_a_constant_on_four_bytes_follows_a_string(self):
        elf = self.image(b"in the way.\0\0\0\0\x13" + b"abc\0\0\0\0\x13")
        self.assertEqual(lift_bodies.literal(elf, 0x10000000), b"in the way.")
        # three characters and a word: nothing tells them from a constant
        self.assertIsNone(lift_bodies.literal(elf, 0x10000010))

    def test_the_empty_string_is_handed_on_before_another_string(self):
        elf = self.image(bytes(8) + b"a name\0\0" + bytes(16))
        handed = "extern char g_10000000[];\nvoid f(void)\n{\n    take(1, g_10000000);\n}\n"
        self.assertTrue(lift_bodies.empty_string(elf, 0x10000000, handed))
        self.assertIn('take(1, "")', lift_bodies.with_literals(handed, {0x10000000: b""}))
        read = handed.replace("g_10000000)", "*(int const *)(g_10000000 + 0x0))")
        self.assertFalse(lift_bodies.empty_string(elf, 0x10000000, read))
        # no string after it
        self.assertFalse(lift_bodies.empty_string(elf, 0x10000010,
                                                  handed.replace("10000000", "10000010")))
        self.assertEqual(lift_bodies.changed_string('take(1, "");'), 'take(1, " ");')

    def test_a_constant_several_files_name_is_an_object(self):
        elf = self.image(bytes(4) + b"\1" + bytes(27))
        held = lift_bodies.toc_words(elf, {0x20008})
        self.assertEqual((held[0x10000000], held[0x10000008]), (2, 1))
        code = "    return *(int const *)(g_%08X + 0x0);\n"
        why = lift_bodies.constant_object
        self.assertEqual(why(elf, 0x10000000, code % 0x10000000, held), "shared")
        # one file alone names it: it can be the value of a structure
        self.assertIsNone(why(elf, 0x10000008, code % 0x10000008, held))
        self.assertEqual(why(elf, 0x10000008, "    return g_10000008.a[p0].f_0;\n", held), "table")
        self.assertEqual(why(elf, 0x10000008, "    take(p0, ((p3 << 8) + g_10000008));\n", held),
                         "table")
        self.assertIsNone(why(elf, 0x10000008, "    return g_10000008.a[2];\n", held))
        # an object the program can write is a global
        self.assertIsNone(why(self.image(bytes(32), 3), 0x10000000, code % 0x10000000, held))

    def test_string_replacement_leaves_string_contents_intact(self):
        code = 'extern char g_00001000[];\nvoid f(void) { take("g_00001000", g_00001000); }'
        self.assertIn('take("g_00001000", "value")', lift_bodies.with_literals(code, {0x1000: b"value"}))

    def test_a_string_literal(self):
        data = b"Config\0\0" + b"Big Monster\0\0\0\0\0" + b"\x01\x02\0\0\0\0\0\0"
        section = SimpleNamespace(addr=0x1000, size=len(data), flags=2, type=1)
        elf = SimpleNamespace(sections=lambda: [section],
                              read_vaddr=lambda a, n: data[a - 0x1000:a - 0x1000 + n])
        self.assertEqual(lift_bodies.literal(elf, 0x1000), b"Config")
        self.assertEqual(lift_bodies.literal(elf, 0x1008), b"Big Monster")
        # off its eight bytes, not printable, or in a writable section
        self.assertIsNone(lift_bodies.literal(elf, 0x1001))
        self.assertIsNone(lift_bodies.literal(elf, 0x1018))
        section.flags = 3
        self.assertIsNone(lift_bodies.literal(elf, 0x1000))
        self.assertEqual(lift_bodies.c_string(b'a "b"\\\n'), '"a \\"b\\"\\\\\\n"')
        code = "extern char g_00001000[];\n\nchar *f(void)\n{\n    return g_00001000;\n}\n"
        self.assertEqual(lift_bodies.with_literals(code, {0x1000: b"Config"}),
                         '\nchar *f(void)\n{\n    return "Config";\n}\n')
        # a string read as a structure is not taken for one
        self.assertIsNone(lift_bodies.with_literals(
            code.replace("extern char", "extern struct s"), {0x1000: b"Config"}))

    def test_a_function_whose_address_is_taken(self):
        code = "extern char g_00859FB8[];\nvoid f(void)\n{\n    h(g_00859FB8);\n}\n"
        self.assertEqual(lift_bodies.with_functions(code, {0x859FB8: 0x25198}),
                         "extern void {callee:25198}(void);\nvoid f(void)\n{\n"
                         "    h({callee:25198});\n}\n")
        # a function the code calls keeps its prototype
        called = ("extern char g_00859FB8[];\nextern int {callee:25198}(int);\n"
                  "void f(void)\n{\n    h(g_00859FB8, {callee:25198}(1));\n}\n")
        self.assertEqual(lift_bodies.with_functions(called, {0x859FB8: 0x25198}),
                         "extern int {callee:25198}(int);\nvoid f(void)\n{\n"
                         "    h({callee:25198}, {callee:25198}(1));\n}\n")
        # an entry the code reaches into is not a function's address
        self.assertIsNone(lift_bodies.with_functions(
            code.replace("h(g_00859FB8)", "h(*(int *)(g_00859FB8 + -0x8000))"),
            {0x859FB8: 0x25198}))

    def test_writable_data(self):
        segment = lambda vaddr, memsz, flags: SimpleNamespace(  # noqa: E731
            is_load=True, vaddr=vaddr, memsz=memsz, flags=flags)
        elf = SimpleNamespace(program_headers=lambda: [
            segment(0x10000, 0x1000, 5),                # code
            segment(0x40000, 0x10000, 6),               # writable, holds the TOC
            segment(0x100000, 0x1000, 4),               # read-only data
            segment(0x200000, 0x8000, 6)],              # writable data
            sections=lambda: [])
        self.assertEqual(lift_bodies.writable_data(elf, {0x48000}), [(0x200000, 0x208000)])
        # in the TOC's segment, its data section: the compiler's, aligned on
        # more than eight bytes; not the tables of the linker or the TOC
        section = lambda addr, size, align: SimpleNamespace(  # noqa: E731
            addr=addr, size=size, flags=3, addralign=align)
        elf.sections = lambda: [section(0x40000, 0x100, 4),    # constructors
                                section(0x40100, 0x2000, 32),  # data
                                section(0x42100, 0x1000, 4),   # descriptors
                                section(0x43100, 0x8000, 8)]   # the TOC
        self.assertEqual(lift_bodies.writable_data(elf, {0x48000}),
                         [(0x40100, 0x42100), (0x200000, 0x208000)])

    def test_tables(self):
        with tempfile.TemporaryDirectory() as tmp:
            table = os.path.join(tmp, "table.tsv")
            with open(table, "w", encoding="utf-8") as handle:
                handle.write("package\tdisc\talias\trole\tevidence\n"
                             "0x00010010\t0x00010000\tsub_10010\taccepted\tbody-gate\n"
                             "0x00020000\t-\tsub_20000\tparked\t-\n")
            self.assertEqual(lift_bodies.read_table(table), {0x10000: (0x10010, "sub_10010")})
            pairs = os.path.join(tmp, "pairs.tsv")
            with open(pairs, "w", encoding="utf-8") as handle:
                handle.write("package\tdisc\tevidence\n0x00010010\t0x00010000\torder\n")
            self.assertEqual(lift_bodies.read_pairs(pairs), {0x10000: (0x10010, "order")})
            self.assertEqual(lift_bodies.read_pairs(None), {})

    def test_first_toc_text(self):
        rows = rows_of("std r2,40(r1)", "lwz r9,-32760(r2)", "blr")
        self.assertEqual(lift_bodies.first_toc_text(rows), "lwz r9,-32760(r2)")
        self.assertIsNone(lift_bodies.first_toc_text(rows_of("blr")))


class DoubleConstantTest(unittest.TestCase):
    def test_a_double_the_toc_holds(self):
        # lfd from a TOC slot: the eight bytes there are the constant
        _lifted, cs = codes(rows_of("lfd f0,8(r2)", "stfd f0,16(r3)", "blr"),
                            target=FakeTarget({0x10000: 0x8000}, {0x8008: 0x3FF8000000000000}))
        self.assertIn("    *(double *)(p0 + 0x10) = 1.5;\n", cs[0])
        self.assertEqual(ppu_lift.double_literal(0x3FB999999999999A), "0.1")


class ArrayMemberTest(unittest.TestCase):
    def test_a_store_at_an_extended_index_is_an_element(self):
        # p0 + (long)(p1 * 4): stwx with the extsw of the scaled index
        _lifted, cs = codes(rows_of("rlwinm r6,r4,2,0,29", "lis r5,2", "extsw r4,r6",
                                    "ori r0,r5,65535", "stwx r0,r3,r4", "blr"))
        self.assertIn("struct {fn}_a0 {\n    unsigned int a[1];\n};\n\n"
                      "void {fn}(char *p0, int p1)\n{\n"
                      "    ((struct {fn}_a0 *)p0)->a[p1] = 0x2ffff;\n}\n", cs)

    def test_the_offset_splits_at_sixteen(self):
        # base + (long)(p1 * 4 + 48) + 12: an array at 12, index p1 + 12
        _lifted, cs = codes(rows_of("rlwinm r5,r4,2,0,29", "addi r0,r5,48", "extsw r4,r0",
                                    "add r3,r3,r4", "stfs f1,12(r3)", "blr"))
        self.assertTrue(any("    char pad_0[0xc];\n    float a[1];\n" in c and
                            "((struct {fn}_a0 *)p0)->a[p1 + 12] = f0;" in c for c in cs), cs[:1])
        # a displacement of 20: two members, 12 and 8
        self.assertEqual(ppu_lift.index_layout(4, 4, 16, 20), (0, (12, 8), 0, 4))
        # 0xd80 beside the index: no member gives it
        self.assertIsNone(ppu_lift.index_layout(4, 4, 0, 0xd80))

    def test_a_global_holds_its_array(self):
        _lifted, cs = codes(rows_of("rlwinm r5,r3,4,0,27", "lwz r0,8(r2)", "extsw r4,r5",
                                    "add r3,r4,r0", "lwz r3,12(r3)", "blr"),
                            target=FakeTarget({0x10000: 0x8000}, {0x8008: 0x10026654}))
        self.assertTrue(any("extern struct {fn}_a1 g_10026654;" in c and
                            "g_10026654.a[p0].f_0" in c for c in cs), cs[:1])

    def test_the_control_reaches_the_element_through_a_pointer(self):
        code = ("struct {fn}_a0 {\n    float a[1];\n};\n\nvoid {fn}(char *p0, int p1, float f0)\n"
                "{\n    ((struct {fn}_a0 *)p0)->a[p1 + 12] = f0;\n    g_10026654.s.a[p1] = f0;\n}\n")
        self.assertEqual(lift_bodies.as_pointer_index(code).split("{\n")[-1],
                         "    ((float *)(char *)p0)[p1 + 12] = f0;\n"
                         "    g_10026654.s.a[p1] = f0;\n}\n")
        code = ("struct {fn}_a0 {\n    char pad_0[0xc];\n    float a[1];\n};\n"
                "struct {fn}_a1 {\n    char pad_0[0x4];\n    struct {fn}_a0 s;\n};\n\n"
                "extern struct {fn}_a1 g_10026654;\n\nvoid {fn}(char *p0, int p1, float f0)\n"
                "{\n    ((struct {fn}_a0 *)(p0 + 0x4))->a[p1 + 12] = f0;\n"
                "    g_10026654.s.a[p1] = f0;\n}\n")
        self.assertEqual(lift_bodies.as_pointer_index(code).split("{\n")[-1],
                         "    ((float *)((char *)(p0 + 0x4) + 0xc))[p1 + 12] = f0;\n"
                         "    ((float *)((char *)&g_10026654 + 0x10))[p1] = f0;\n}\n")
        self.assertIn("index", lift_bodies.controls_of("/* x */\n" + code))

    def test_an_index_only_extended_is_unsigned(self):
        # an `int` argument is extended already: the code extends an
        # unsigned one converted to `int`
        _lifted, cs = codes(rows_of("extsw r4,r4", "add r3,r3,r4", "lbz r3,8(r3)", "blr"))
        self.assertTrue(any("(char *p0, unsigned int p1)" in c and
                            "((struct {fn}_a0 *)p0)->a[(int)p1]" in c for c in cs), cs[:1])


class RecordCopyTest(unittest.TestCase):
    COPY = "*(struct {fn}_ivec4 *)(v0 + 0x30) = *(struct {fn}_ivec4 const *)(p0 + 0x60);"

    def copies(self, *texts):
        _lifted, cs = codes(rows_of(*texts))
        return [c for c in cs if self.COPY in c]

    def test_a_pair_of_registers_is_a_record(self):
        cs = self.copies("lwz r11,20(r3)", "ld r9,96(r3)", "ld r10,104(r3)",
                         "std r9,48(r11)", "std r10,56(r11)", "blr")
        self.assertTrue(cs)
        self.assertIn("} __attribute__((aligned(16)));", cs[0])

    def test_two_doublewords_apart_are_not(self):
        # any two registers, a store between the loads
        self.assertFalse(self.copies("lwz r11,20(r3)", "ld r0,96(r3)", "std r0,48(r11)",
                                     "ld r9,104(r3)", "std r9,56(r11)", "blr"))
        # off a multiple of 16
        _lifted, cs = codes(rows_of("lwz r11,20(r3)", "ld r9,104(r3)", "ld r10,112(r3)",
                                    "std r9,56(r11)", "std r10,64(r11)", "blr"))
        self.assertTrue(cs)
        self.assertFalse(any("ivec4" in c for c in cs))

    def test_a_record_filled_at_the_hidden_argument_is_returned(self):
        # clrldi r11,r3,32; ...; mr r3,r11: the address of the result
        _lifted, cs = codes(rows_of("clrldi r11,r3,32", "ld r9,48(r4)", "ld r10,56(r4)",
                                    "mr r3,r11", "std r9,0(r11)", "std r10,8(r11)", "blr"))
        self.assertIn("struct {fn}_ivec4 {fn}(char *p1)\n{\n"
                      "    return *(struct {fn}_ivec4 const *)(p1 + 0x30);\n}\n",
                      [c.split("\n\n")[-1] for c in cs])
        # the first argument used for anything else keeps its store
        code = ("char *{fn}(char *p0, char *p1)\n{\n    *(int *)(p0 + 0x10) = 0;\n"
                "    *(struct {fn}_ivec4 *)(p0 + 0x0) = *(struct {fn}_ivec4 const *)p1;\n"
                "    return p0;\n}\n")
        self.assertIsNone(ppu_lift.record_return(code))

    def test_a_structure_filled_at_the_hidden_argument_is_returned(self):
        code = ("struct {fn}_s0 {\n    unsigned int f_0;\n    float f_4;\n};\n\n"
                "char *{fn}(struct {fn}_s0 *p0, unsigned int p1)\n{\n"
                "    p0->f_0 = p1;\n    return (char *)p0;\n}\n")
        self.assertIn("struct {fn}_s0 {fn}(unsigned int p1)\n{\n    struct {fn}_s0 out;\n"
                      "    out.f_0 = p1;\n    return out;\n}\n", ppu_lift.struct_return(code))
        # the argument passed on, or another value returned: an argument
        self.assertIsNone(ppu_lift.struct_return(
            code.replace("    return", "    {callee:200}(p0);\n    return")))
        self.assertIsNone(ppu_lift.struct_return(code.replace("(char *)p0;", "0;")))

    def test_a_record_returned_on_several_paths(self):
        record = "struct {fn}_ivec4"
        code = ("char *{fn}(char *p0, char *p1)\n{\n    if (p1 != 0) {\n"
                "        *(%s *)(p0 + 0x0) = *(%s const *)(p1 + 0x10);\n        return p0;\n    }\n"
                "    *(%s *)(p0 + 0x0) = *(%s const *)(p1 + 0x20);\n    return p0;\n}\n"
                % ((record,) * 4))
        forms = dict(ppu_lift.path_returns(code))
        self.assertEqual(sorted(forms), ["each", "local"])
        self.assertIn("%s {fn}(char *p1)\n" % record, forms["each"])
        self.assertIn("        return *(%s const *)(p1 + 0x10);\n" % record, forms["each"])
        self.assertIn("    %s out;\n" % record, forms["local"])
        self.assertIn("        out = *(%s const *)(p1 + 0x10);\n        return out;\n" % record,
                      forms["local"])
        self.assertEqual(ppu_lift.path_returns(code.replace("return p0;\n}\n", "return 0;\n}\n")), [])

    def test_the_text_of_a_returned_structure(self):
        code = ("struct sub_1_s0 {\n    int f_0;\n};\n\nstruct sub_1_s0 sub_1(int p1)\n{\n"
                "    struct sub_1_s0 out;\n    out.f_0 = p1;\n    return out;\n}\n")
        self.assertEqual(body_text.returned_structure(code, "sub_1"), "sub_1_s0")
        self.assertIsNone(body_text.returned_structure(code.replace("(int p1)", "(int p0)"), "sub_1"))
        self.assertEqual(
            body_text.past_the_structure("It writes its second argument in the object its first "
                                         "argument points to. It returns its first argument."),
            "It writes its first argument in the structure it returns.")
        self.assertEqual(body_text.what("struct {fn}_vec4"), "the 16-byte field")

    def test_a_record_a_call_fills_on_the_stack_is_copied_whole(self):
        a = 0x10000
        # the callee fills a local of 16 bytes, which the code copies out
        rows = [(0, "stdu r1,-160(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r31,152(r1)"),
                (0, "std r0,176(r1)"), (0, "mr r31,r3"), (0, "addi r3,r1,112"),
                (bl(a + 24, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "ld r9,112(r1)"),
                (0, "ld r10,120(r1)"), (0, "std r9,48(r31)"), (0, "std r10,56(r31)"),
                (0, "ld r0,176(r1)"), (0, "ld r31,152(r1)"), (0, "mtlr r0"),
                (0, "addi r1,r1,160"), (BLR, "blr")]
        _lifted, cs = codes(rows, a)
        self.assertTrue(any("    struct {fn}_ivec4 l0;\n" in c and "{callee:10200}(&l0);" in c
                            and "*(struct {fn}_ivec4 *)(p0 + 0x30) = l0;" in c for c in cs),
                        cs[:1])

    def copied_struct(self, *reads):
        """The variants of a function that copies 16 bytes to a local, in
        two registers that do not follow each other, hands its address to
        a call and then does `reads`."""
        a = 0x10000
        rows = [(0, "stdu r1,-144(r1)"), (0x7C0802A6, "mflr r0"), (0, "ld r5,48(r3)"),
                (0, "ld r9,56(r3)"), (0, "std r0,160(r1)"), (0, "std r9,120(r1)"),
                (0, "addi r3,r1,112"), (0, "std r5,112(r1)"),
                (bl(a + 32, 0x10200), "bl 0x10200"), (NOP, "nop")]
        rows += [(0, t) for t in reads]
        rows += [(0, "ld r0,160(r1)"), (0, "addi r1,r1,144"), (0, "mtlr r0"), (BLR, "blr")]
        return codes(rows, a, FakeTarget({}, {}, arities={0x10200: 1}))[1]

    def test_a_struct_of_floats_copied_to_a_local(self):
        cs = self.copied_struct("lfs f0,112(r1)", "lfs f1,124(r1)", "fadds f1,f0,f1")
        code = next(c for c in cs if "float {fn}(char *p0)" in c)
        self.assertIn("    struct {fn}_vec4 l0;\n", code)
        self.assertIn("    l0 = *(struct {fn}_vec4 const *)(p0 + 0x30);\n", code)
        self.assertIn("    {callee:10200}(&l0);\n", code)
        self.assertIn("return (l0.x + l0.w);", code)
        # with no float of it read, two doublewords
        self.assertFalse(any("_vec4" in c for c in self.copied_struct("li r3,0")))

    def test_a_struct_of_floats_copied_from_a_local(self):
        # the callee fills the local; its floats are read, then it is copied
        a = 0x10000
        rows = [(0, "stdu r1,-160(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r31,152(r1)"),
                (0, "std r0,176(r1)"), (0, "mr r31,r3"), (0, "addi r3,r1,112"),
                (bl(a + 24, 0x10200), "bl 0x10200"), (NOP, "nop"), (0, "lfs f0,116(r1)"),
                (0, "ld r5,112(r1)"), (0, "ld r9,120(r1)"), (0, "stfs f0,0(r31)"),
                (0, "std r5,48(r31)"), (0, "std r9,56(r31)"),
                (0, "ld r0,176(r1)"), (0, "ld r31,152(r1)"), (0, "mtlr r0"),
                (0, "addi r1,r1,160"), (BLR, "blr")]
        _lifted, cs = codes(rows, a)
        self.assertTrue(any("    struct {fn}_vec4 l0;\n" in c and "{callee:10200}(&l0);" in c
                            and "*(float *)(p0 + 0x0) = l0.y;" in c
                            and "*(struct {fn}_vec4 *)(p0 + 0x30) = l0;" in c for c in cs),
                        cs[:1])

    def test_a_doubleword_used_again_is_not(self):
        self.assertFalse(self.copies("lwz r11,20(r3)", "ld r9,96(r3)", "ld r10,104(r3)",
                                     "std r9,48(r11)", "std r10,56(r11)", "std r9,0(r3)",
                                     "blr"))


class StructByValueTest(unittest.TestCase):
    """A structure of four floats a routine takes, or hands over, by value:
    two registers, the first at an even position."""

    def test_a_parameter_whose_floats_are_read(self):
        rows = rows_of("stdu r1,-64(r1)", "rldicl r0,r6,32,32", "rldicl r9,r5,32,32",
                       "stw r0,48(r1)", "lfs f0,48(r1)", "stw r9,48(r1)", "lfs f13,48(r1)",
                       "fadds f0,f13,f0", "stfs f0,0(r3)", "addi r1,r1,64", "blr")
        cs = codes(rows)[1]
        self.assertTrue(any("struct {fn}_vec4 p2)" in c and "p2.x + p2.z" in c for c in cs), cs[:1])
        for c in cs:
            if "{fn}_vec4 p2" in c:
                self.assertLess(c.index("struct {fn}_vec4 {"), c.index("{fn}_vec4 p2"))

    def handed(self, *reads):
        a = 0x10000
        rows = [(0, "stdu r1,-112(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r0,128(r1)")]
        rows += [(0, t) for t in reads]
        rows += [(bl(a + 4 * len(rows), 0x10200), "bl 0x10200"), (NOP, "nop"),
                 (0, "ld r0,128(r1)"), (0, "addi r1,r1,112"), (0, "mtlr r0"), (BLR, "blr")]
        target = FakeTarget({}, {}, arities={0x10200: 4}, structs={0x10200: {2}})
        with patch("ppu_arity.resolve", lambda _elf, callee: callee):
            return codes(rows, a, target)[1]

    def test_a_structure_read_from_memory_is_handed_over(self):
        cs = self.handed("ld r5,48(r3)", "ld r6,56(r3)")
        self.assertTrue(any("*(struct {fn}_vec4 const *)(p0 + 0x30))" in c for c in cs), cs[:1])
        for c in cs:
            if "_vec4 const" in c or "_vec4 f_" in c:
                self.assertIn("struct {fn}_vec4 {", c)
                self.assertLess(c.index("struct {fn}_vec4 {"), c.replace(
                    "struct {fn}_vec4 {", " " * 19).index("{fn}_vec4"))

    def test_two_doublewords_apart_are_not(self):
        cs = self.handed("ld r5,48(r3)", "ld r6,64(r3)")
        self.assertFalse(any("_vec4" in c for c in cs))

    def built(self, *zeros):
        """A structure of four zeros stored through the first argument."""
        words = zeros or ("r11",) * 4
        rows = ["li r11,0"] + ["mr %s,r11" % r for r in dict.fromkeys(words) if r != "r11"]
        rows += ["li r7,0", "li r8,0"]
        rows += ["rldimi %s,%s,%s" % (d, w, at) for w, (d, at) in
                 zip(words, (("r7", "32,0"), ("r7", "0,32"), ("r8", "32,0"), ("r8", "0,32")))]
        return codes(rows_of(*rows, "std r7,0(r3)", "std r8,8(r3)", "blr"))[1]

    def test_a_copied_zero_is_a_float(self):
        """The compiler gives integer fields the one register, and keeps a
        copy of it for a float field."""
        for c in self.built("r11", "r9", "r10", "r11"):
            self.assertIn("{fn}_vec4(0.0f, 0.0f, 0.0f, 0.0f)", c)
        for c in self.built():
            self.assertIn("{fn}_ivec4(0, 0, 0, 0)", c)

    def test_a_float_moved_twice_is_stored_twice_and_read_once(self):
        """The second store does nothing."""
        cs = codes(rows_of("stfs f1,-16(r1)", "li r7,0", "lwz r0,-16(r1)", "li r8,0",
                           "rldimi r7,r0,0,32", "stfs f1,-16(r1)", "rldimi r8,r0,0,32",
                           "rldimi r7,r0,32,0", "rldimi r8,r0,32,0", "std r7,0(r3)",
                           "std r8,8(r3)", "blr"))[1]
        self.assertTrue(cs)
        for c in cs:
            self.assertIn("{fn}_vec4(f0, f0, f0, f0)", c)
            self.assertNotIn("l0", c)

    def test_a_structure_of_floats_and_a_word_is_handed_over(self):
        cs = self.handed("li r5,0", "li r6,0", "stfs f1,96(r1)", "lwz r0,96(r1)", "lwz r7,4(r3)",
                         "rldimi r5,r0,32,0", "rldimi r5,r0,0,32", "rldimi r6,r0,32,0",
                         "rldimi r6,r7,0,32")
        self.assertTrue(any("struct {fn}_vec4_fffi {" in c
                            and re.search(r"\{callee:10200\}\(.*\{fn\}_vec4_fffi\(f0, f0, f0, ", c)
                            for c in cs), cs[:1])


class ZeroFloatsTest(unittest.TestCase):
    """The words set to 0 beside a structure whose floats are 0."""
    CODE = """struct {fn}_s0 {
    unsigned int f_0;
    unsigned int f_4;
    struct {fn}_vec4_iffi f_10;
};

void {fn}(struct {fn}_s0 *p0)
{
    p0->f_0 = 0;
    p0->f_4 = 0;
    p0->f_10 = {fn}_vec4_iffi(0, 0.0f, 0.0f, 0);
}
"""

    def test_the_words_become_floats(self):
        out = ppu_lift.zero_floats(self.CODE)
        self.assertIn("p0->f_0 = 0.0f;", out)
        self.assertIn("    float f_4;", out)
        self.assertIn("{fn}_vec4_iffi(0, 0.0f, 0.0f, 0)", out)

    def test_a_field_the_code_reads_keeps_its_type(self):
        code = self.CODE.replace("    p0->f_4 = 0;\n", "    p0->f_4 = 0;\n    take(p0->f_4);\n")
        out = ppu_lift.zero_floats(code)
        self.assertIn("p0->f_0 = 0.0f;", out)
        self.assertIn("    unsigned int f_4;", out)
        self.assertIn("p0->f_4 = 0;", out)

    def test_a_word_written_through_an_address(self):
        code = "    *(unsigned int *)(p0 + 0x4) = 0;\n    *(struct {fn}_vec4 *)p0 = {fn}_vec4(0.0f);\n"
        self.assertIn("*(float *)(p0 + 0x4) = 0.0f;", ppu_lift.zero_floats(code))

    def test_without_a_float_of_a_structure_nothing_changes(self):
        self.assertIsNone(ppu_lift.zero_floats("    *(unsigned int *)(p0 + 0x4) = 0;\n"))


class PointerCallTest(unittest.TestCase):
    """How many arguments a call through a pointer takes."""

    def arguments(self, *rows):
        rows = rows_of("stdu r1,-112(r1)", "mflr r0", "std r0,128(r1)", *rows,
                       "lwz r0,0(r11)", "std r2,40(r1)", "mtctr r0", "lwz r2,4(r11)", "bctrl",
                       "ld r2,40(r1)", "ld r0,128(r1)", "addi r1,r1,112", "mtlr r0", "blr")
        lifted = codes(rows)[0]
        c, = lifted.calls
        return c["arity"], c["fewer"]

    def test_the_registers_nothing_read_are_the_arguments(self):
        # r9 leads to the table; r8 and r10 are read before the call
        arity, others = self.arguments(
            "lwz r10,8(r3)", "lwz r8,4(r10)", "stw r8,16(r3)", "li r4,5",
            "lwz r9,0(r3)", "lwz r11,72(r9)")
        self.assertEqual(arity[0], 2)
        # the counts the registers above them give are tried after
        self.assertTrue([n for n in others if n > arity[1]], others)


class TwoHalfwordsTest(unittest.TestCase):
    """A structure of two halfwords, which GCC keeps in memory and hands
    over as a word (docs/COMPILER.md)."""

    def handed(self, *build):
        a = 0x10000
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r0,144(r1)")]
        rows += [(0, t) for t in build]
        rows += [(bl(a + 4 * len(rows), 0x10200), "bl 0x10200"), (NOP, "nop"),
                 (0, "ld r0,144(r1)"), (0, "addi r1,r1,128"), (0, "mtlr r0"), (BLR, "blr")]
        cs = codes(rows, a)[1]
        # what built the structure is no argument of the call
        self.assertFalse([c for c in cs if re.search(r"\{callee:10200\}\(.*(l0, l0|, \*\().*\);\n", c)])
        cs = [c for c in cs if "{callee:10200}(p0, l0);" in c]
        self.assertTrue(cs)
        return cs

    def test_copied_from_a_word_in_memory(self):
        """The copy the code stores and never reads is the local's."""
        cs = self.handed("lwz r5,4(r3)", "li r4,0", "clrldi r9,r5,32", "stw r5,112(r1)",
                         "rldimi r4,r9,0,32")
        for c in cs:
            self.assertIn("struct {fn}_halves {\n    unsigned short f_0;\n    unsigned short f_2;\n};", c)
            self.assertIn("__attribute__((aligned(4)))", c)
            self.assertRegex(c, r"    l0 = .*\.h;\n    .*\{callee:10200\}")

    def test_copied_from_two_halves(self):
        """Of an object the compiler knows no word's alignment of."""
        cs = self.handed("lhz r5,6(r3)", "lhz r6,4(r3)", "sth r5,114(r1)", "sth r6,112(r1)",
                         "li r4,0", "lwz r9,112(r1)", "rldimi r4,r9,0,32")
        for c in cs:
            self.assertNotIn("aligned", c)
            self.assertNotIn("unsigned short const *", c)
            self.assertRegex(c, r"    l0 = \*?[^;]*;\n    .*\{callee:10200\}")

    def test_built_from_its_halves(self):
        """The argument whose upper half the code reads is a word."""
        cs = self.handed("rlwinm r9,r4,16,16,31", "sth r4,114(r1)", "sth r9,112(r1)",
                         "li r4,0", "lwz r9,112(r1)", "rldimi r4,r9,0,32")
        for c in cs:
            self.assertIn("unsigned int p1", c)
            self.assertIn("    l0.f_2 = p1;\n", c)
            self.assertIn("    l0.f_0 = (p1 >> 0x10);\n", c)

    def test_a_parameter_of_the_type(self):
        """Stored in its home, and read there by halves."""
        cs = self.handed("stw r4,184(r1)", "lhz r5,186(r1)", "lhz r6,184(r1)", "sth r5,114(r1)",
                         "sth r6,112(r1)", "li r4,0", "lwz r9,112(r1)", "rldimi r4,r9,0,32")
        for c in cs:
            self.assertIn("struct {fn}_halves p1", c)
            self.assertIn("    l0 = p1;\n", c)

    def test_a_word_the_code_uses_too_is_a_word(self):
        a = 0x10000
        rows = [(0, "stdu r1,-128(r1)"), (0x7C0802A6, "mflr r0"), (0, "std r0,144(r1)"),
                (0, "lwz r5,4(r3)"), (0, "li r4,0"), (0, "clrldi r9,r5,32"), (0, "stw r5,112(r1)"),
                (0, "stw r5,8(r3)"), (0, "rldimi r4,r9,0,32"), (bl(a + 36, 0x10200), "bl 0x10200"),
                (NOP, "nop"), (0, "ld r0,144(r1)"), (0, "addi r1,r1,128"), (0, "mtlr r0"),
                (BLR, "blr")]
        try:
            cs = codes(rows, a)[1]
        except ppu_lift.Unknown:
            cs = []
        self.assertFalse(any("_halves" in c for c in cs))


if __name__ == "__main__":
    unittest.main()
