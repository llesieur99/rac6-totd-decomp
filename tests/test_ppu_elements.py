import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_elements  # noqa: E402

HEAD = "extern char g_00100000[];\n\n"


def function(body, head=HEAD):
    return head + "unsigned int {fn}(int p0, char *p1)\n{\n    %s\n}\n" % body


class ElementsTest(unittest.TestCase):
    def body(self, body, way):
        code = ppu_elements.elements(function(body), way)
        return code and code[code.rindex("{\n") + 2:].strip("}\n ")

    def test_an_address(self):
        self.assertEqual("return (&((struct {fn}_a0 *)p1)[p0]);",
                         self.body("return ((p0 << 6) + p1);", "field"))

    def test_the_place_of_the_array(self):
        self.assertEqual("return (&((struct {fn}_b1 *)p1)->f_18[p0]);",
                         self.body("return (((p0 << 6) + p1) + 0x18);", "member"))

    def test_the_place_of_a_member(self):
        self.assertEqual("return (&((struct {fn}_a0 *)p1)[p0].f_18);",
                         self.body("return (((p0 << 6) + p1) + 0x18);", "field"))

    def test_a_number_of_elements(self):
        self.assertEqual("return (&((struct {fn}_a0 *)p1)[p0 + 2]);",
                         self.body("return (((p0 << 6) + p1) + 0x80);", "index"))
        # a part of an element: the bytes are added to the element's address
        self.assertEqual("return (((char *)&((struct {fn}_a0 *)p1)[p0]) + 0x18);",
                         self.body("return (((p0 << 6) + p1) + 0x18);", "index"))

    def test_a_member_read(self):
        code = ppu_elements.elements(function(
            "return *(unsigned int const *)(((p0 << 4) + p1) + 0x8);"), "member")
        self.assertIn("return ((struct {fn}_a0 *)p1)[p0].f_8;", code)
        self.assertIn("struct {fn}_a0 {\n    char pad_0[0x8];\n    unsigned int f_8;\n"
                      "    char pad_c[0x4];\n};\n", code)

    def test_an_element_that_is_a_word(self):
        self.assertEqual("return ((unsigned int *)p1)[p0];",
                         self.body("return *(unsigned int *)(((p0 << 2) + p1) + 0x0);", "member"))

    def test_the_declarations_come_first(self):
        code = ppu_elements.elements(function("return ((p0 << 6) + p1);"), "field")
        self.assertLess(code.index("struct {fn}_a0 {"), code.index("unsigned int {fn}("))
        self.assertTrue(code.startswith(HEAD))

    def test_nothing_to_write(self):
        self.assertIsNone(ppu_elements.elements(function("return p0 + 4;"), "member"))
        self.assertIsNone(ppu_elements.elements(function("return (p0 << 6);"), "member"))


class SumTest(unittest.TestCase):
    def test_the_parts(self):
        s = ppu_elements.Sum("(((p0 * 0x30) + (char *)p1) + 0x10)")
        self.assertEqual(("p1", [("p0", 0x30)], 0x10), (s.base, s.indices, s.constant))

    def test_two_pointers(self):
        with self.assertRaises(ValueError):
            ppu_elements.Sum("((p0 << 2) + (p1 + p2))")


if __name__ == "__main__":
    unittest.main()
