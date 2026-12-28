"""Tests for tools/ppu_records.py, the record copied in two halves.  Every
line is written for the test: no byte of the game."""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_records  # noqa: E402

CODE = """struct {fn}_s0;
struct {fn}_s0 {
    char pad_0[0x20];
    unsigned long long f_20;
    unsigned long long f_28;
    unsigned int f_30;
    char pad_34[0xc];
    unsigned long long f_40;
    unsigned long long f_48;
};

void {fn}(struct {fn}_s0 *p0, struct {fn}_s0 *p1)
{
    p0->f_20 = p1->f_40;
    p0->f_28 = p1->f_48;
}
"""


class RecordsTest(unittest.TestCase):
    def test_the_two_halves_are_one_copy(self):
        (key, _f, code), old = ppu_records.with_records([("k", "-O2", CODE)])
        self.assertEqual((key, old[2]), ("k|whole", CODE))
        self.assertIn("    p0->f_20 = p1->f_40;\n}", code)
        self.assertIn("    struct {fn}_vec4 f_20;\n    unsigned int f_30;", code)
        self.assertIn("    struct {fn}_vec4 f_40;\n}", code)
        self.assertIn("} __attribute__((aligned(16)));", code)

    def test_a_statement_between_the_halves_stays(self):
        code = ppu_records.joined(CODE.replace("p1->f_40;\n", "p1->f_40;\n    p0->f_30 = 1;\n"))
        self.assertIn("    p0->f_20 = p1->f_40;\n    p0->f_30 = 1;\n}", code)

    def test_halves_held_in_variables_are_read_where_they_are_used(self):
        code = ppu_records.joined(CODE.replace(
            "    p0->f_20 = p1->f_40;\n    p0->f_28 = p1->f_48;\n",
            "    unsigned long long v0 = p1->f_40;\n    unsigned long long v1 = p1->f_48;\n"
            "    p0->f_20 = v0;\n    p0->f_28 = v1;\n"))
        self.assertIn("{\n    p0->f_20 = p1->f_40;\n}", code)

    def test_halves_that_do_not_go_together(self):
        self.assertIsNone(ppu_records.joined(CODE.replace("p0->f_28 = p1->f_48", "p0->f_28 = p1->f_40")))
        self.assertIsNone(ppu_records.joined(CODE.replace("p0->f_28 = p1->f_48", "{callee:10000}(p0)")))

    def test_a_half_read_elsewhere_keeps_its_field(self):
        code = ppu_records.joined(CODE.replace("p1->f_48;\n", "p1->f_48;\n    p0->f_30 = p1->f_48;\n"))
        self.assertIn("*(struct {fn}_vec4 *)&p1->f_40", code)
        self.assertIn("    unsigned long long f_48;", code)


if __name__ == "__main__":
    unittest.main()
