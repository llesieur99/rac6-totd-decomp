"""The forms of the second compiler (tools/ppu_second.py)."""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))

import ppu_second as second  # noqa: E402


def rows(*texts):
    return [(0, t) for t in texts]


CALL = '''extern int {callee:799470}(int, int) __attribute__((visibility("hidden")));

int {fn}(int p0, int p1)
{
    int r0 = {callee:799470}(p1, p0);
    return r0;
}
'''
SIZE = '''extern char g_10037B40[];
extern void {callee:62BB58}(int, char *, int);

void {fn}(int p0, int p1)
{
    {callee:62BB58}(((p1 * 0x28) & 0xfffffff8), g_10037B40, 0x44);
}
'''
ELEMENT = '''extern char g_1088BDD0[];
extern void {callee:83964C}(char *, int);

void {fn}(int p0)
{
    {callee:83964C}((((p0 << 5) + g_1088BDD0) + 8), 0);
}
'''
LOOP = '''extern char g_1088BD40[];
extern char g_1088BD58[];

void {fn}(void)
{
    char *x1 = g_1088BD40;
    do {
        *(unsigned int *)(x1 + 0x0) = -1;
        x1 += 4;
    } while (x1 != g_1088BD58);
}
'''
GLOBAL = '''struct {fn}_s0;
struct {fn}_s0 {
    char pad_0[0xb4];
    unsigned int f_b4;
};

extern struct {fn}_s0 g_10735600[];

int {fn}(unsigned int p0)
{
    g_10735600->f_b4 = p0;
    return 1;
}
'''


class Forms(unittest.TestCase):
    def test_a_result_is_unsigned(self):
        out = second.unsigned_results(CALL)
        self.assertIn("extern unsigned int {callee:799470}(int, int) __attribute__", out)
        self.assertIn("    int r0 = {callee:799470}(p1, p0);", out)
        self.assertIsNone(second.unsigned_results(SIZE))

    def test_a_result_through_a_pointer_is_unsigned(self):
        code = "int {fn}(char *p0)\n{\n    int r0 = ((int(*)(int))p0)(1);\n    return r0;\n}\n"
        self.assertIn("((unsigned int(*)(int))p0)(1)", second.unsigned_results(code))

    def test_a_computed_argument_is_unsigned(self):
        out = second.unsigned_arguments(SIZE)
        self.assertIn("extern void {callee:62BB58}(unsigned int, char *, int);", out)

    def test_an_argument_handed_on_keeps_its_type(self):
        self.assertIsNone(second.unsigned_arguments(CALL))

    def test_an_element_is_named_before_its_field(self):
        out = second.named_addresses(ELEMENT)
        self.assertIn("    char *b0 = ((p0 << 5) + g_1088BDD0);\n"
                      "    {callee:83964C}((b0 + 8), 0);\n", out)
        self.assertIsNone(second.named_addresses(SIZE))

    def test_one_name_for_one_address(self):
        code = ELEMENT.replace("8), 0);", "8), (((p0 << 5) + g_1088BDD0) + 0x10));")
        out = second.named_addresses(code)
        self.assertEqual(out.count("char *b"), 1)
        self.assertIn("((b0 + 8), (b0 + 0x10));", out)

    def test_a_loop_stops_at_its_own_table(self):
        out = second.table_ends(LOOP)
        self.assertIn("while (x1 != g_1088BD40 + 0x18);", out)
        self.assertNotIn("g_1088BD58", out)

    def test_a_loop_keeps_an_end_before_its_start(self):
        self.assertIsNone(second.table_ends(LOOP.replace("x1 != g_1088BD58", "x1 != g_1088BD00")))

    def test_an_end_the_function_reads_too_stays_declared(self):
        code = LOOP.replace("    char *x1", "    *(int *)g_1088BD58 = 0;\n    char *x1")
        self.assertIn("extern char g_1088BD58[];", second.table_ends(code))

    def test_a_structure_is_volatile(self):
        out = second.volatile_globals(GLOBAL)
        self.assertIn("extern volatile struct {fn}_s0 g_10735600[];", out)
        self.assertIsNone(second.volatile_globals(CALL))


class Signs(unittest.TestCase):
    def test_the_sign_of_a_result(self):
        self.assertEqual(second.signs(rows("bl 0x10", "nop", "ld r0,144(r1)", "extsw r3,r3")),
                         ["results"])
        self.assertEqual(second.signs(rows("bl 0x10", "li r3,0", "extsw r3,r3")), [])

    def test_a_result_kept_in_another_register(self):
        self.assertIn("results", second.signs(rows("bl 0x10", "mr r29,r3", "extsw r4,r29")))

    def test_a_value_passed_without_its_sign(self):
        self.assertIn("arguments", second.signs(rows("rlwinm r3,r4,3,0,28", "bl 0x10")))
        self.assertNotIn("arguments", second.signs(
            rows("rlwinm r3,r4,3,0,28", "extsw r3,r3", "bl 0x10")))

    def test_an_offset_added_on_its_own(self):
        self.assertIn("addresses", second.signs(rows("add r3,r3,r0", "addi r3,r3,8", "blr")))
        self.assertNotIn("addresses", second.signs(rows("addi r1,r1,112", "blr")))

    def test_a_field_read_again(self):
        self.assertIn("volatile", second.signs(rows("lwz r9,48(r31)", "lwz r9,48(r31)")))
        self.assertEqual(second.signs(rows("lwz r9,48(r31)", "bl 0x10", "lwz r9,48(r31)")), [])

    def test_a_parameter_copied(self):
        self.assertIn("volatile", second.signs(rows("mr r0,r3", "stw r0,180(r9)")))


class Variants(unittest.TestCase):
    def test_every_form_first(self):
        found = [("k", "-O2", CALL)]
        out = second.with_second(found, rows("bl 0x10", "extsw r3,r3"))
        self.assertEqual([k for k, _f, _c in out], ["k|unsigned-result", "k"])

    def test_nothing_asked_for(self):
        found = [("k", "-O2", CALL)]
        self.assertIs(second.with_second(found, rows("bl 0x10", "blr")), found)

    def test_the_most_variants(self):
        found = [("k%d" % i, "-O2", CALL.replace("p1, p0", "p1, %d" % i)) for i in range(900)]
        out = second.with_second(found, rows("bl 0x10", "extsw r3,r3"))
        self.assertEqual(len(out), len(found) + second.MAX_VARIANTS)


if __name__ == "__main__":
    unittest.main()
