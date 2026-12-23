import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import ppu_branch  # noqa: E402
import ppu_tables  # noqa: E402
from ppu_lift import Unknown  # noqa: E402

ADDRESS = 0x10000
BLR, BCTR = 0x4E800020, 0x4E800420


def goto(by):
    return 0x48000000 | (by * 4 & 0x03FFFFFC)


def bc(by, true, bit, cr=7):
    return 0x40000000 | (12 if true else 4) << 21 | (cr * 4 + bit) << 16 | (by * 4 & 0xFFFC)


def rows(*items):
    """(word, text) rows; a word goes with a branch, a table's entry is the
    rows from the table to the code it reaches."""
    out = []
    for item in items:
        if isinstance(item, int):
            out.append((item * 4 & 0xFFFFFFFF, ".long 0x%x" % (item * 4 & 0xFFFFFFFF)))
        elif isinstance(item, tuple):
            out.append((item[1], item[0]))
        else:
            out.append(({"blr": BLR, "bctr": BCTR}.get(item, 0), item))
    return out


LOOKUP = ("lwz r11,256(r2)", "rldic r9,r0,2,30", "lwzx r4,r9,r11", "extsw r3,r4",
          "add r0,r3,r11", "mtctr r0", "bctr")


def small(first="lwz r0,8(r3)", table=(8, 12, 10, 12, 5), last=4):
    """Five values: 0, 1 and 3, 2 and 4 return 21, 7, 8 and 18, others 0."""
    return rows(first, "li r3,0", "cmplwi cr7,r0,%d" % last, ("bgt cr7,0", bc(14, True, 1)),
                *LOOKUP, *table,
                "li r3,18", "extsw r3,r3", "blr",
                "li r3,21", ("b 0", goto(-3)), "li r3,8", ("b 0", goto(-5)),
                "li r3,7", ("b 0", goto(-7)))


class FakeTarget:
    bases = {ADDRESS: 0x800000}
    arities = {}
    pure = {}
    results = {}

    def entry(self, slot, size=4):
        raise KeyError(slot)

    def named(self, callee):
        return None

    arity = float_arity = read_positions = named

    def struct_args(self, callee):
        return set()


class ReadTest(unittest.TestCase):
    def test_no_table_leaves_the_rows(self):
        code = rows("li r3,1", "blr")
        self.assertEqual((code, []), ppu_tables.expanded(code, ADDRESS))

    def test_the_values_of_each_case(self):
        table = ppu_tables.tables(small())[0]
        self.assertEqual("r0", table.value)
        self.assertEqual({19: [0], 23: [1, 3], 21: [2], 16: [4]}, table.cases)
        self.assertEqual(17, table.default)
        self.assertEqual(256, table.entry)

    def test_a_branch_to_each_case_and_to_the_default(self):
        code, _found = ppu_tables.expanded(small(), ADDRESS)
        texts = [t for _w, t in code]
        self.assertFalse([t for t in texts if t.startswith((".long", "bctr", "bgt", "lwzx"))])
        reached = {}
        for i, (w, t) in enumerate(code):
            if t == ppu_tables.CASE_BRANCH:
                reached[texts[i - 1]] = texts[i + ppu_tables.target_of(w, 0) // 4]
        self.assertEqual({"cmpwi cr5,r0,0": "li r3,21", "cmpwi cr5,r0,1": "li r3,7",
                          "cmpwi cr5,r0,2": "li r3,8", "cmpwi cr5,r0,4": "li r3,18"}, reached)
        last = max(i for i, t in enumerate(texts) if t == ppu_tables.CASE_BRANCH) + 1
        self.assertEqual("extsw r3,r3", texts[last + ppu_tables.target_of(code[last][0], 0) // 4])

    def test_a_call_keeps_its_target(self):
        code = small()
        at = len(code) - 6
        code[at] = (0x48000001 | (0x400 & 0x03FFFFFC), "bl 0")
        new, _found = ppu_tables.expanded(code, ADDRESS)
        i = next(i for i, (_w, t) in enumerate(new) if t == "bl 0")
        self.assertEqual(4 * at + 0x400, 4 * i + ppu_tables.target_of(new[i][0], 0))

    def test_a_check_of_another_size(self):
        with self.assertRaises(Unknown):
            ppu_tables.tables(small(last=5))

    def test_a_check_in_the_first_condition_field(self):
        code = small()
        code[2:4] = rows("cmplwi r0,4", ("bgt 0", bc(14, True, 1, 0)))
        self.assertEqual("r0", ppu_tables.tables(code)[0].value)

    def test_a_value_copied_before_the_jump(self):
        code = small()
        code[:3] = rows("mr r0,r4", "cmplwi cr7,r4,4", "li r4,-1")
        self.assertEqual("r0", ppu_tables.tables(code)[0].value)

    def test_a_value_written_over(self):
        code = small()
        code[1:3] = rows("cmplwi cr7,r0,4", "li r0,4")
        with self.assertRaises(Unknown):
            ppu_tables.tables(code)

    def test_the_default_that_returns(self):
        code = small()
        code[3] = (0x4F9D0020, "bgtlr cr7")
        new, found = ppu_tables.expanded(code, ADDRESS)
        self.assertIsNone(found[0].default)
        last = max(i for i, (_w, t) in enumerate(new) if t == ppu_tables.CASE_BRANCH)
        self.assertEqual("blr", new[last + 1][1])

    def test_the_entries_in_the_order_the_code_reads_them(self):
        code = rows("lwz r5,512(r2)") + small()
        found = [type("T", (), {"entry": 256})]
        self.assertEqual([0x800200, 0x800100],
                         ppu_tables.slots(code, 0x800000, [0x800200], found))


class TextTest(unittest.TestCase):
    def table(self, cases, size, default=0):
        return ppu_tables.Table(0, size, set(), "r3", dict(enumerate(cases)), default, 0, 0)

    def test_the_other_values_of_a_case(self):
        code = ("    switch (p0) {\n    case 0: {\n        g = 1;\n        break;\n    }\n"
                "    case 2:\n        g = 2;\n        break;\n    }\n    return;")
        self.assertEqual(
            "    switch (p0) {\n    case 0:\n    case 1: {\n        g = 1;\n        break;\n    }\n"
            "    case 2:\n        g = 2;\n        break;\n    }\n    return;",
            ppu_tables.labelled(code, [self.table([[0, 1], [2]], 3)]))

    def test_the_constant_taken_from_the_value(self):
        for value in ("p0 - 5", "p0 + -0x5"):
            code = "switch (%s) {\ncase 0:\n    return 1;\ncase 3:\n    return 2;\n}" % value
            self.assertEqual("switch (p0) {\ncase 5:\n    return 1;\ncase 8:\n    return 2;\n}",
                             ppu_tables.labelled(code, [self.table([[0], [3]], 4)]))

    def test_a_last_value_with_the_default(self):
        code = "switch (p0) {\ncase 0:\n    return 1;\ncase 1:\n    return 2;\ndefault:\n    return 0;\n}"
        self.assertIn("case 2:\ndefault:\n",
                      ppu_tables.labelled(code, [self.table([[0], [1]], 3)]))

    def test_a_code_without_the_switch(self):
        self.assertIsNone(ppu_tables.labelled("return 0;", [self.table([[0], [1]], 2)]))


class LiftTest(unittest.TestCase):
    def test_the_padding_of_a_case_only_the_table_reaches(self):
        # 25 instructions: the label after a jump is on eight bytes
        code = small()
        self.assertEqual({16, 19, 21, 23}, ppu_tables.reached(code))
        self.assertEqual(4, ppu_branch.section_padding(code, ADDRESS, "-O2"))

    def test_a_switch(self):
        fn, variants = ppu_branch.lift_variants(small(), ADDRESS, FakeTarget())
        self.assertEqual([0x800100], fn.slots)
        self.assertTrue(variants)
        for _key, _flags, code in variants:
            self.assertIn("switch (", code)
        self.assertIn("    case 1:\n    case 3:\n        return 7;\n", variants[0][2])
        self.assertIn("    default:\n        return 0;\n", variants[0][2])


if __name__ == "__main__":
    unittest.main()
