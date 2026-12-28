"""Tests for tools/ppu_handles.py, the small objects a routine returns in
memory.  Every line is written for the test: no byte of the game."""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_handles  # noqa: E402

MAKER = [(0, "stdu r1,-112(r1)"), (0, "mr r31,r3"), (0, "bl 0x10200"), (0, "mr r3,r31"),
         (0, "blr")]
OTHER = [(0, "stdu r1,-112(r1)"), (0, "mr r31,r3"), (0, "li r3,0"), (0, "blr")]


def bl(at, target):
    return 0x48000001 | ((target - at) & 0x03FFFFFC), "bl 0x%x" % target


def caller(at, target, slot):
    return [(0, "addi r3,r1,%d" % slot), (0, "li r4,1"), bl(at + 8, target), (0, "nop"), (0, "blr")]


CODE = """struct {fn}_s0;
struct {fn}_s0 {
    unsigned int f_0;
};

extern void {callee:10000}(int *, int);

void {fn}(struct {fn}_s0 *p0)
{
    int l0;
    {callee:10000}(&l0, 5);
    p0->f_0 = l0;
}
"""


class MakersTest(unittest.TestCase):
    def found(self, body, slots):
        listing = {"10000": body}
        for k, slot in enumerate(slots):
            at = 0x20000 + 0x100 * k
            listing["%X" % at] = caller(at, 0x10000, slot)
        return ppu_handles.makers(listing, lambda a: a)

    def test_a_routine_that_gives_its_slot_back(self):
        self.assertEqual(self.found(MAKER, [112, 116]), {0x10000})

    def test_a_routine_that_returns_something_else(self):
        self.assertEqual(self.found(OTHER, [112, 116]), set())

    def test_slots_sixteen_bytes_apart_are_not_words(self):
        self.assertEqual(self.found(MAKER, [112, 128]), set())


class CallsTest(unittest.TestCase):
    def variants(self, code=CODE, found=lambda a: a == 0x10000):
        return ppu_handles.with_handles([("k", "-O2", code)], found)

    def test_the_call_returns_the_object(self):
        out = {k: c for k, _f, c in self.variants()}
        self.assertEqual(out["k"], CODE)
        self.assertIn("struct {fn}_handle h_0 = {callee:10000}(5);\n    p0->f_0 = h_0.f_0;", out["k|handle"])
        self.assertIn("p0->f_0 = {callee:10000}(5).f_0;", out["k|handle-used"])
        for code in (out["k|handle"], out["k|handle-used"]):
            self.assertIn("extern struct {fn}_handle {callee:10000}(int);", code)
            self.assertNotIn("l0", code)

    def test_a_result_nothing_reads(self):
        out = self.variants(CODE.replace("    p0->f_0 = l0;\n", ""))
        self.assertIn("\n    {callee:10000}(5);\n", out[1][2])

    def test_another_routine_is_left_as_it_is(self):
        self.assertEqual(self.variants(found=lambda a: False), [("k", "-O2", CODE)])

    def test_a_slot_handed_to_another_routine_stays(self):
        code = CODE.replace("    p0->f_0 = l0;", "    {callee:10200}(&l0);")
        self.assertEqual(self.variants(code), [("k", "-O2", code)])

    def test_the_file_is_cplusplus_with_a_destructor(self):
        code = self.variants()[1][2]
        self.assertTrue(ppu_handles.is_cplusplus(code))
        text = ppu_handles.source(code)
        self.assertIn("    ~{fn}_handle() {}\n", text)
        self.assertIn('extern "C" ', text)

    def test_a_file_in_c_is_left_as_it_is(self):
        self.assertFalse(ppu_handles.is_cplusplus(CODE))
        self.assertEqual(ppu_handles.source(CODE), CODE)


if __name__ == "__main__":
    unittest.main()
