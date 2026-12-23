import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_blocks  # noqa: E402

HEAD = ("struct {fn}_s0;\nstruct {fn}_s1;\n"
        "struct {fn}_s0 {\n    char pad_0[0x10];\n%s};\n"
        "struct {fn}_s1 {\n%s};\n\n")
WORDS = "".join("    unsigned int f_%x;\n" % k for k in range(0, 16, 4))
INTO = "".join("    unsigned int f_%x;\n" % k for k in range(16, 32, 4))


def code(*lines, into=INTO, outof=WORDS):
    return HEAD % (into, outof) + "void {fn}(struct {fn}_s0 *p0, struct {fn}_s1 *p1)\n{\n" + \
        "".join("    %s\n" % x for x in lines) + "}\n"


MOVES = ["p0->f_%x = p1->f_%x;" % (k + 16, k) for k in range(0, 16, 4)]


class BlockCopiesTest(unittest.TestCase):
    def test_words_in_order_are_one_structure(self):
        got = ppu_blocks.block_copies(code(*MOVES))
        self.assertEqual(1, len(got))
        self.assertIn("struct {fn}_w4 {\n    unsigned int w[4];\n};\n", got[0])
        self.assertIn("    struct {fn}_w4 f_10;\n};", got[0])
        self.assertIn("{\n    p0->f_10 = p1->f_0;\n}", got[0])
        self.assertNotIn("f_14", got[0])

    def test_any_order_and_values_held(self):
        got = ppu_blocks.block_copies(code(
            "unsigned int v0;", "v0 = p1->f_8;", "unsigned int v1 = p1->f_0;", MOVES[3],
            "p0->f_18 = v0;", "p0->f_10 = v1;", MOVES[1]))
        self.assertIn("{\n    p0->f_10 = p1->f_0;\n}", got[0])

    def test_two_words_are_left(self):
        self.assertEqual([], ppu_blocks.block_copies(code(*MOVES[:2])))

    def test_a_gap_is_no_structure(self):
        self.assertEqual([], ppu_blocks.block_copies(code(MOVES[0], MOVES[1], MOVES[3])))

    def test_a_call_ends_the_run(self):
        self.assertEqual([], ppu_blocks.block_copies(code(
            *MOVES[:2], "{callee:1000}();", *MOVES[2:])))

    def test_a_value_used_again_is_no_copy(self):
        self.assertEqual([], ppu_blocks.block_copies(code(
            "unsigned int v0 = p1->f_4;", MOVES[0], "p0->f_14 = v0;", MOVES[2],
            "p0->f_20 = v0;")))

    def test_a_member_used_alone_keeps_its_name(self):
        got = ppu_blocks.block_copies(code(*MOVES, "p0->f_14 = 0;"))[0]
        self.assertIn("*(struct {fn}_w4 *)&p0->f_10 = p1->f_0;", got)
        self.assertIn("    unsigned int f_14;\n", got)

    def test_addresses_without_a_structure(self):
        got = ppu_blocks.block_copies(code(*(
            "*(unsigned int *)((p2 * 0x28) + 0x%x) = *(unsigned int const *)(v0 + 0x%x);" % (k, k + 4)
            for k in range(0, 12, 4))))[0]
        self.assertIn("*(struct {fn}_w3 *)((p2 * 0x28) + 0x0) = "
                      "*(struct {fn}_w3 const *)(v0 + 0x4);", got)

    def test_doublewords(self):
        got = ppu_blocks.block_copies(code(
            *("p0->f_%x = p1->f_%x;" % (k + 16, k) for k in range(0, 24, 8)),
            into="".join("    unsigned long long f_%x;\n" % k for k in range(16, 40, 8)),
            outof="".join("    unsigned long long f_%x;\n" % k for k in range(0, 24, 8))))[0]
        self.assertIn("struct {fn}_d3 {\n    unsigned long long d[3];\n};\n", got)

    def test_what_a_call_would_copy_is_split(self):
        fields = lambda at: "".join(  # noqa: E731
            "    unsigned int f_%x;\n" % k for k in range(at, at + 128, 4))
        got = ppu_blocks.block_copies(code(
            *("p0->f_%x = p1->f_%x;" % (k + 16, k) for k in range(0, 128, 4)),
            into=fields(16), outof=fields(0)))
        self.assertEqual(3, len(got))
        self.assertIn("{\n    p0->f_10 = p1->f_0;\n    p0->f_50 = p1->f_40;\n}", got[0])

    def test_each_variant_after_its_ways(self):
        plain = code(*MOVES)
        got = ppu_blocks.with_blocks([("a", "-O2", plain), ("b", "-O2", "void {fn}(void)\n{\n}\n")])
        self.assertEqual(["a|whole", "a", "b"], [k for k, _f, _c in got])
        self.assertEqual(plain, got[1][2])


if __name__ == "__main__":
    unittest.main()
