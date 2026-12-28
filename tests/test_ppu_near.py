import os
import re
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_near  # noqa: E402


def function(body, sig="void {fn}(struct {fn}_s0 *p0, int p1)", head=""):
    return head + sig + "\n{\n" + "".join("    %s\n" % x for x in body) + "}\n"


class MovedTest(unittest.TestCase):
    def test_two_stores(self):
        self.assertEqual([function(["p0->f_4 = 1;", "p0->f_0 = 0;"])],
                         list(dict.fromkeys(ppu_near.moved(function(["p0->f_0 = 0;", "p0->f_4 = 1;"])))))

    def test_a_value_stays_before_its_use(self):
        self.assertEqual([], ppu_near.moved(function(["int v0 = p0->f_0;", "p0->f_4 = v0;"])))

    def test_a_field_read_after_it_is_written(self):
        self.assertEqual([], ppu_near.moved(function(["p0->f_0 = 1;", "p0->f_4 = p0->f_0;"])))

    def test_a_call_is_not_passed(self):
        self.assertEqual([], ppu_near.moved(function(
            ["p0->f_0 = 0;", "{callee:1000}(p0);", "p0->f_4 = 1;"])))


class TypesTest(unittest.TestCase):
    def test_a_parameter(self):
        codes = ppu_near.flipped(function(["p0->f_0 = p1;"]))
        self.assertEqual([function(["p0->f_0 = p1;"], "void {fn}(struct {fn}_s0 *p0, unsigned int p1)")],
                         codes)

    def test_a_callee(self):
        head = "extern int {callee:1000}(int);\n\n"
        codes = ppu_near.flipped(function(["int r0 = {callee:1000}(p1);", "p0->f_0 = r0;"], head=head))
        self.assertTrue(any(c.startswith("extern int {callee:1000}(unsigned int);") for c in codes))
        self.assertTrue(any("extern unsigned int {callee:1000}(int);" in c
                            and "unsigned int r0 = " in c for c in codes))


class FormsTest(unittest.TestCase):
    def test_a_global_of_one_word(self):
        code = "struct {fn}_s0;\nstruct {fn}_s0 {\n    float f_0;\n};\n\n" \
            "extern struct {fn}_s0 g_00100000[];\n\n" + function(
                ["return g_00100000->f_0;"], "float {fn}(void)")
        self.assertEqual(["\nextern float g_00100000;\n\n" + function(
            ["return g_00100000;"], "float {fn}(void)")], ppu_near.scalars(code))

    def test_a_global_with_other_fields_stays(self):
        code = "struct {fn}_s0 {\n    float f_0;\n    float f_4;\n};\n\n" \
            "extern struct {fn}_s0 g_00100000[];\n\n" + function(
                ["return g_00100000->f_0 + g_00100000->f_4;"], "float {fn}(void)")
        self.assertEqual([], ppu_near.scalars(code))

    def test_a_step_at_a_time(self):
        self.assertEqual([function(["unsigned int t0 = p1;", "t0 |= p0->f_4;", "p0->f_4 = t0;"])],
                         ppu_near.stepwise(function(["p0->f_4 = (p1 | p0->f_4);"])))

    def test_one_bit(self):
        code = "unsigned long long {fn}(int p0)\n{\n    if (p0 != 0) {\n        {callee:1000}();\n" \
            "        return (1 & 1);\n    } else {\n        return (0 & 1);\n    }\n}\n"
        inline, kept, sides = ppu_near.one_bit(code)
        self.assertIn("static inline _Bool {fn}_is(int p0)\n", inline)
        self.assertTrue(inline.endswith("unsigned int {fn}(int p0)\n{\n    return {fn}_is(p0);\n}\n"))
        self.assertEqual("unsigned int {fn}(int p0)\n{\n    _Bool z = 0;\n    if (p0 != 0) {\n"
                         "        {callee:1000}();\n        z = 1;\n    }\n    return z;\n}\n", kept)
        self.assertIn("    } else {\n        z = 0;\n    }\n    return z;\n", sides)

    def test_another_return_is_no_bit(self):
        self.assertEqual([], ppu_near.one_bit(function(
            ["if (p1) {", "    return (1 & 1);", "}", "return p1;"], "unsigned long long {fn}(int p1)")))

    def test_a_bit_handed_over(self):
        head = "extern void {callee:1000}(int, int);\n\n"
        codes = ppu_near.bit_arguments(function(
            ["int x0;", "x0 = (0 & 1);", "if (p1 != 0) {", "    x0 = (1 & 1);", "}",
             "{callee:1000}(p1, x0);"], "void {fn}(int p1)", head))
        self.assertEqual(3, len(codes))
        self.assertIn("    _Bool x0;\n    x0 = 0;\n", codes[0])
        self.assertIn("{callee:1000}(int, _Bool);", codes[1])
        self.assertIn("{callee:1000}(int, unsigned int);", codes[2])

    def test_a_pointer_given_as_a_number(self):
        self.assertEqual(["void {fn}(int n_p0, int p1)\n{\n    struct {fn}_s0 *p0 = (struct {fn}_s0 *)n_p0;\n"
                          "    p0->f_0 = p1;\n}\n"], ppu_near.numbers(function(["p0->f_0 = p1;"])))

    def test_an_address_held(self):
        code, = ppu_near.widened(function(["{callee:1000}(p0);", "{callee:2000}(p0, 1);"],
                                          "void {fn}(char *p0)"))
        self.assertIn("    unsigned long long w_p0 = (unsigned int)p0;\n"
                      "    {callee:1000}((char *)(unsigned int)w_p0);\n", code)

    def test_an_object_looked_up(self):
        entry = "*(struct {fn}_s1 *const *)((((p0 & 0xfff) << 2) + g_00100000->f_0) + 0x0)"
        code = function(["if (p1 != 0 && (p0 & 0xfff) != 0xfff && g_00100000->f_8 > (p0 & 0xfff) && "
                         + entry.replace("struct {fn}_s1 *const *", "char *const *") + " != 0 && ("
                         + entry + ")->f_8c == p0) {", "    (" + entry + ")->f_4 = p1;", "}"],
                        "void {fn}(int p0, int p1)")
        code, = ppu_near.looked_up(code)
        self.assertIn("static inline struct {fn}_s1 *{fn}_get(int p0)\n{\n"
                      "    if ((p0 & 0xfff) != 0xfff && g_00100000->f_8 > (p0 & 0xfff)) {\n"
                      "        struct {fn}_s1 *o = " + entry + ";\n"
                      "        if (o != 0 && o->f_8c == p0) {\n            return o;\n        }\n"
                      "    }\n    return 0;\n}\n", code)
        self.assertIn("    if (p1 != 0 && (o = {fn}_get(p0)) != 0) {\n        o->f_4 = p1;\n", code)

    def test_the_sides_of_a_test(self):
        self.assertEqual([function(["if (p1 != 3) {", "    p0->f_0 = 2;", "} else {",
                                    "    p0->f_0 = 1;", "}"])],
                         ppu_near.swapped(function(["if (p1 == 3) {", "    p0->f_0 = 1;", "} else {",
                                                    "    p0->f_0 = 2;", "}"])))


class LoopTest(unittest.TestCase):
    def test_one_index(self):
        code = function(["char *x4 = p0;", "unsigned int i0;", "for (i0 = 0; i0 < p1; i0++) {",
                         "    *(unsigned int *)(x4 + 0x0) = 0;", "    x4 += 4;", "}"],
                        "void {fn}(char *p0, unsigned int p1)")
        codes = ppu_near.indexed(code)
        self.assertTrue(codes)
        self.assertFalse(any(re.search(r"\bx4\b", c) for c in codes))
        self.assertTrue(all("for (i0 = 0; i0 < p1; i0++) {" in c for c in codes))

    def test_a_pointer_the_code_uses_after_the_loop(self):
        code = function(["char *x4 = p0;", "unsigned int i0;", "for (i0 = 0; i0 < p1; i0++) {",
                         "    *(unsigned int *)(x4 + 0x0) = 0;", "    x4 += 4;", "}", "return x4;"],
                        "char *{fn}(char *p0, unsigned int p1)")
        self.assertFalse(any("return x4" not in c for c in ppu_near.indexed(code)))

    def test_a_count_from_zero(self):
        code = function(["int x3 = 0;", "if (p1 > 0) {", "    do {", "        {callee:1000}(x3);",
                         "        x3++;", "    } while (p1 > x3);", "}"], "void {fn}(int p0, int p1)")
        self.assertIn(function(["int i0;", "for (i0 = 0; i0 < p1; i0++) {", "    {callee:1000}(i0);", "}"],
                               "void {fn}(int p0, int p1)"), ppu_near.counted(code))

    def test_a_loop_that_goes_down_is_left(self):
        self.assertEqual([], ppu_near.counted(function(
            ["do {", "    p1--;", "} while (p1 != 0);"], "void {fn}(int p0, int p1)")))


class ValueTest(unittest.TestCase):
    HEAD = ("struct {fn}_s0;\nstruct {fn}_s0 {\n    unsigned int f_0;\n    unsigned int f_4;\n"
            "    float f_8;\n};\n\n")

    def test_a_field_read_twice_is_held_in_a_variable(self):
        code = function(["p0->f_4 = p0->f_0;", "p1 = (p0->f_0 == 3);"], head=self.HEAD)
        self.assertEqual([function(["unsigned int w0 = p0->f_0;", "p0->f_4 = w0;", "p1 = (w0 == 3);"],
                                   head=self.HEAD)], ppu_near.loaded(code))

    def test_a_field_written_or_a_call_between_ends_what_the_variable_holds(self):
        for between in ("p0->f_0 = 1;", "{callee:10000}();"):
            code = function(["p1 = p0->f_0;", between, "p1 = p0->f_0;"], head=self.HEAD)
            self.assertEqual([], ppu_near.loaded(code))

    def test_the_same_code_in_the_other_language(self):
        code = function(["p0->f_0 = (p1 == 3);"], head=self.HEAD)
        (other,) = ppu_near.as_cplusplus(code)
        self.assertNotEqual(other, code)
        self.assertEqual([code], ppu_near.as_cplusplus(other))

    def test_words_only_cleared_are_tried_as_floats(self):
        code = function(["p0->f_0 = 0;", "p0->f_4 = p1;"], head=self.HEAD)
        (told,) = ppu_near.float_zeros(code)
        self.assertIn("    float f_0;\n    unsigned int f_4;", told)
        self.assertIn("p0->f_0 = 0.0f;", told)


class RewritesTest(unittest.TestCase):
    def test_each_code_once(self):
        code = function(["p0->f_0 = 0;", "p0->f_4 = 1;"])
        found = ppu_near.rewrites(code)
        self.assertEqual(len(set(found)), len(found))
        self.assertNotIn(code, found)

    def test_the_shape_of_an_instruction(self):
        words = b"".join(w.to_bytes(4, "big") for w in
                         (0x48000101, 0x4BFFFF01, 0x80620010, 0x80628010, 0x80610010, 0x419E0008))
        a, b, c, d, e, f = ppu_near.shapes(words)
        self.assertEqual((a, c), (b, d))
        self.assertEqual((e, f), (0x80610010, 0x419E0000))

    def test_the_search_goes_on_while_a_step_brings_closer(self):
        first = function(["p0->f_0 = 0;", "p0->f_4 = 1;", "p0->f_8 = 2;"])
        want = function(["p0->f_8 = 2;", "p0->f_4 = 1;", "p0->f_0 = 0;"])
        asked = []

        def compare(cands):
            asked.append(len(cands))
            return {(fn, n): ppu_near.closeness(code.split("\n"), want.split("\n"))
                    for fn, n, _flags, code in cands}
        found = ppu_near.near({1: [(0.1, "-O1", "x"), (0.7, "-O2", first)], 2: [(0.2, "-O2", first)]},
                              compare)
        self.assertEqual({1: (("moved", "moved"), "-O2", want)}, found)
        self.assertEqual(len(asked), 2)

    def test_closeness(self):
        self.assertEqual(1.0, ppu_near.closeness([1, 2], [1, 2]))
        self.assertLess(ppu_near.closeness([2, 1], [1, 2]), 1)


if __name__ == "__main__":
    unittest.main()
