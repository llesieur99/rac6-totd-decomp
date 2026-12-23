import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_switch  # noqa: E402


def code(body):
    lines = [x[8:] for x in body.strip("\n").split("\n")]
    return "extern void {callee:1000}(int);\n\nvoid {fn}(int p0)\n{\n" + \
        "".join("    %s\n" % x for x in lines).rstrip(" ") + "}\n"


def body(text):
    return text[text.index("\n{\n") + 3:-2]


class SwitchesTest(unittest.TestCase):
    maxDiff = None

    def ways(self, text):
        return [body(x) for x in ppu_switch.switches(code(text))]

    def test_one_test_is_no_switch(self):
        self.assertEqual([], self.ways("""
        if (p0 == 1) {
            {callee:1000}(1);
        }"""))

    def test_tests_of_two_values(self):
        self.assertEqual([], self.ways("""
        if (p0 == 1) {
            {callee:1000}(1);
        } else {
            if (p1 == 2) {
                {callee:1000}(2);
            }
        }"""))

    def test_a_chain_and_its_default(self):
        got = self.ways("""
        if (p0 != 2) {
            if (p0 == 0) {
                {callee:1000}(1);
            } else {
                {callee:1000}(3);
            }
        } else {
            int v0 = {callee:1000}(2);
            {callee:1000}(v0);
        }""")
        self.assertEqual(
            "    switch (p0) {\n"
            "    case 0:\n"
            "        {callee:1000}(1);\n"
            "        break;\n"
            "    case 2: {\n"
            "        int v0 = {callee:1000}(2);\n"
            "        {callee:1000}(v0);\n"
            "        break;\n"
            "    }\n"
            "    default:\n"
            "        {callee:1000}(3);\n"
            "        break;\n"
            "    }", got[0])
        self.assertEqual(2, len(got))       # and with the cases the other way round
        self.assertLess(got[1].index("case 2"), got[1].index("case 0"))

    def test_a_tree_of_comparisons(self):
        got = self.ways("""
        if (p0 == 1) {
            return 10;
        }
        if (p0 > 1) {
            if (p0 <= 3) {
                return 20;
            }
            return 0;
        }
        if (p0 != 0) {
            return 0;
        }
        return 5;""")[0]
        self.assertEqual(
            "    switch (p0) {\n    case 0:\n        return 5;\n    case 1:\n        return 10;\n"
            "    case 2:\n    case 3:\n        return 20;\n    default:\n        return 0;\n    }",
            got)

    def test_tests_one_after_the_other(self):
        got = self.ways("""
        if (p0 == 0) {
            {callee:1000}(1);
        }
        if (p0 == 1) {
            {callee:1000}(2);
        }
        {callee:1000}(3);""")[0]
        self.assertTrue(got.endswith("        break;\n    }\n    {callee:1000}(3);"))
        self.assertNotIn("default", got)

    def test_a_value_changed_between_the_tests(self):
        self.assertEqual([], self.ways("""
        if (p0 == 0) {
            p0 = 1;
        }
        if (p0 == 1) {
            {callee:1000}(2);
        }"""))

    def test_a_compound_test(self):
        got = self.ways("""
        if (p0 == 4 || p0 == 6) {
            return 1;
        }
        return 0;""")[0]
        self.assertIn("    case 4:\n    case 6:\n        return 1;\n    default:\n", got)

    def test_inside_a_loop(self):
        got = self.ways("""
        for (i0 = 0; i0 < 4; i0++) {
            if (p0 == 0) {
                {callee:1000}(1);
            } else {
                if (p0 == 1) {
                    {callee:1000}(2);
                }
            }
        }""")[0]
        self.assertTrue(got.startswith("    for (i0 = 0; i0 < 4; i0++) {\n        switch (p0) {\n"
                                       "        case 0:\n            {callee:1000}(1);\n"))

    def test_a_pointer_takes_the_cast_of_the_other_tests(self):
        got = self.ways("""
        if (r0 == 0) {
            return 1;
        }
        if ((int)r0 == 1) {
            return 2;
        }
        return 3;""")[0]
        self.assertIn("switch ((int)r0) {", got)

    def test_too_many_values_for_a_case(self):
        self.assertEqual([], self.ways("""
        if (p0 == 0) {
            return 1;
        }
        if (p0 > 100) {
            return 2;
        }
        return 3;"""))


if __name__ == "__main__":
    unittest.main()
