"""Tests for tools/ppu_cxx.py, the lifter's C written as C++.  Every line is
written for the test: no byte of the game."""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_cxx  # noqa: E402

HEAD = """struct {fn}_s0;
struct {fn}_s1;
struct {fn}_s0 {
    int f_0;
    _Bool f_4;
    struct {fn}_s1 *f_8;
    unsigned int f_c;
};
struct {fn}_s1 {
    int f_0;
};

extern char *{callee:10000}(char *, int);
extern void {callee:10200}(void);

"""


def body(*lines, proto="void {fn}(struct {fn}_s0 *p0, int p1)"):
    return HEAD + proto + "\n{\n" + "".join("    %s\n" % x for x in lines) + "}\n"


def lines(text):
    return [x.strip() for x in text[text.index("\n{\n") + 3:].splitlines()]


class StatementsTest(unittest.TestCase):
    def read(self, *source, **more):
        return ppu_cxx.cplusplus(body(*source, **more))

    def test_the_linkage_and_the_truth_type(self):
        text = self.read("p0->f_4 = p1 == 3;")
        self.assertIn('extern "C" {\nextern char *{callee:10000}(void *, int);\n', text)
        self.assertIn('extern "C" void {fn}(', text)
        self.assertIn("    bool f_4;", text)
        self.assertNotIn("_Bool", text)

    def test_a_pointer_of_another_type_is_converted(self):
        self.assertIn("struct {fn}_s1 *r0 = (struct {fn}_s1 *){callee:10000}(p0, p1);",
                      lines(self.read("struct {fn}_s1 *r0 = {callee:10000}(p0, p1);", "p0->f_8 = r0;")))

    def test_a_pointer_kept_in_a_word_is_converted(self):
        self.assertIn("p0->f_c = (unsigned int)p0->f_8;", lines(self.read("p0->f_c = p0->f_8;")))

    def test_the_null_pointer_is_left_as_it_is(self):
        self.assertIn("p0->f_8 = 0;", lines(self.read("p0->f_8 = 0;")))

    def test_the_address_of_a_function_is_converted(self):
        self.assertIn("p0->f_c = (unsigned int){callee:10200};",
                      lines(self.read("p0->f_c = {callee:10200};")))

    def test_a_statement_without_a_rule_gives_no_text(self):
        self.assertIsNone(self.read("p0->f_0 = ({ int a = p1; a; });"))
        self.assertIsNone(self.read("{callee:10000}(p0);"))


class VariantsTest(unittest.TestCase):
    def test_only_a_comparison_used_as_a_value_is_tried(self):
        plain = [("k", "-O2", body("p0->f_0 = p1;").replace("_Bool f_4", "int f_4"))]
        self.assertEqual(ppu_cxx.with_cplusplus(plain), plain)
        out = ppu_cxx.with_cplusplus([("k", "-O2", body("p0->f_0 = (p1 == 3);"))])
        self.assertEqual([k for k, _f, _c in out], ["k", "k|cxx"])
        self.assertTrue(out[1][2].startswith(ppu_cxx.MARK))


class Strings(unittest.TestCase):
    CODE = """extern void {callee:2511B8}(int, char *, char *, ...);
void {fn}(struct {fn}_s0 *p0)
{
    {callee:2511B8}(1, p0, "text", p0);%s
}
"""

    def test_a_parameter_that_receives_a_string_points_to_const(self):
        code = ppu_cxx.cplusplus(self.CODE % "")
        self.assertIn("extern void {callee:2511B8}(int, void *, const char *, ...);", code)
        self.assertIn('{callee:2511B8}(1, p0, "text", p0);', code)

    def test_one_that_receives_a_structure_too_has_no_type(self):
        code = ppu_cxx.cplusplus(self.CODE % "\n    {callee:2511B8}(1, p0, p0);")
        self.assertIn("(int, void *, const void *, ...);", code)


class Files(unittest.TestCase):
    """The code of a published file: aliases for names, statements folded."""

    def test_a_folded_statement_is_one_line_again(self):
        code = ("int sub_10000(int p0)\n{\n    int r0 =\n        sub_10200(p0,\n"
                "                  \"a; b\");\n    if (p0 == 1\n            && r0 == 2)\n"
                "        goto e0;\n    return r0;\ne0:\n    return 0;\n}\n")
        self.assertEqual(ppu_cxx.unfolded(code),
                         "int sub_10000(int p0)\n{\n    int r0 = sub_10200(p0, \"a; b\");\n"
                         "    if (p0 == 1 && r0 == 2)\n        goto e0;\n    return r0;\n"
                         "e0:\n    return 0;\n}\n")

    def test_the_functions_of_a_file_have_c_linkage(self):
        code = ppu_cxx.cplusplus(
            "int sub_10000(int p0);\nvoid sub_10100(void);\n\n"
            "extern void sub_10200(char *);\n\n"
            "int sub_10000(int p0)\n{\n    return p0;\n}\n\n"
            "void sub_10100(void)\n{\n    sub_10000(1);\n}\n")
        self.assertIn('extern "C" {\nint sub_10000(int p0);\nvoid sub_10100(void);\n', code)
        self.assertIn('extern "C" int sub_10000(int p0)\n{', code)
        self.assertIn('extern "C" void sub_10100(void)\n{', code)

    def test_a_wide_constant_has_its_suffix(self):
        code = ppu_cxx.cplusplus("void sub_1(char *p0)\n{\n"
                                 "    *(unsigned long long *)p0 = (-1 & 0x3FFFFFFFFFFFFFF);\n}\n")
        self.assertIn("(-1 & 0x3FFFFFFFFFFFFFFLL)", code)


class Conditions(unittest.TestCase):
    HELD = "    bool c0 = a == 0 || f(a) == 0;\n    if (c0)\n        goto e0;\n"

    def test_a_held_condition_goes_into_its_if(self):
        self.assertEqual(ppu_cxx.conditions(self.HELD),
                         "    if (a == 0 || f(a) == 0)\n        goto e0;\n")
        self.assertEqual(ppu_cxx.joined(self.HELD), "||")

    def test_one_read_again_stays(self):
        code = self.HELD + "    p->f_0 = c0;\n"
        self.assertEqual(ppu_cxx.conditions(code), code)


class Checks(unittest.TestCase):
    def test_a_report_becomes_an_assertion(self):
        code = ("    if (p == 0 || f(p, 3) == 0) {\n        unsigned int v0 = g->f_4;\n"
                "        say(v0, \"a || b\");\n    }\n")
        self.assertEqual(ppu_cxx.checks(code, "say"),
                         "    (p != 0 && f(p, 3) != 0) ? (void)0 : (void)say(g->f_4, \"a || b\");\n")

    def test_another_routine_or_an_else_stays(self):
        code = "    if (p == 0) {\n        say(p);\n    }\n"
        self.assertEqual(ppu_cxx.checks(code, "tell"), code)
        code = "    if (p == 0) {\n        say(p);\n    } else {\n        k(p);\n    }\n"
        self.assertEqual(ppu_cxx.checks(code, "say"), code)

    def test_the_test_that_holds(self):
        for failure, test in (("!valid(&p0)", "valid(&p0)"), ("t0", "!t0"), ("a > 3", "a <= 3"),
                              ("a < 0 || b != c", "a >= 0 && b == c"),
                              ("a == 0 && b == 0", "!(a == 0 && b == 0)")):
            self.assertEqual(ppu_cxx.holds(failure), test)


if __name__ == "__main__":
    unittest.main()
