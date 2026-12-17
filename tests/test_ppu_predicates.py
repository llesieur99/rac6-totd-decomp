"""Synthetic AltiVec, CR6 and loop tests. No retail executable needed."""
import os
import sys
import unittest
from types import SimpleNamespace

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))

import ppu_branch as branch
import ppu_lift as lift
import ppu_predicates as predicates
from ppu_lift import Node as N
from test_ppu_branch import ADDRESS, CR7_EQ, FakeTarget, bc, program


class Comparisons(unittest.TestCase):
    def test_masks_and_reductions_are_distinct(self):
        for mn, (relation, typ) in lift.VECTOR_COMPARE.items():
            for shift, selector in ((25, 2), (27, 0)):
                with self.subTest(mn=mn, selector=selector):
                    rows = program("lvx v1,r0,r3", "lvx v2,r0,r4",
                                   mn + ". v0,v1,v2", "mfocrf r3,2",
                                   "rlwinm r3,r3,%d,31,31" % shift, "blr")
                    _, variants = lift.lift_variants(rows, ADDRESS, FakeTarget())
                    marker = "__builtin_vec_vcmp%s_p(%d," % (relation, selector)
                    self.assertTrue(any(marker in code for _, _, code in variants))
            for suffix in ("", "."):
                rows = program("lvx v1,r0,r3", "lvx v2,r0,r4", mn + suffix + " v0,v1,v2",
                               "stvx v0,r0,r5", "blr")
                _, variants = lift.lift_variants(rows, ADDRESS, FakeTarget())
                self.assertIn("__builtin_vec_cmp" + relation, variants[0][2])
                self.assertIn("(" + typ + ")", variants[0][2])

    def test_branch_polarity_uses_the_selected_cr6_bit(self):
        for bit, selector in ((24, 2), (26, 0)):
            for taken in (True, False):
                name = {24: ("bge", "blt"), 26: ("bne", "beq")}[bit][taken]
                rows = program("lvx v3,r0,r3", "lvx v4,r0,r4", "vcmpgefp. v0,v3,v4",
                               "li r3,0", (name + " cr6,end", lambda at: bc(at, ADDRESS+24, taken, bit)),
                               "li r3,1", "clrldi r3,r3,63", "blr")
                _, variants = branch.lift_variants(rows, ADDRESS, FakeTarget())
                text = variants[0][2]
                self.assertIn("__builtin_vec_vcmpge_p(%d," % selector, text)
                self.assertIn(" == 0)" if taken else " != 0)", text)
                self.assertLess(text.index("return (1 & 1)"), text.index("return (0 & 1)"))

    def test_mask_does_not_define_cr6_or_clobber_cr0(self):
        rows = program("lvx v1,r0,r3", "lvx v2,r0,r4", "vcmpequw v0,v1,v2",
                       "mfocrf r3,2", "rlwinm r3,r3,25,31,31", "blr")
        self.assertFalse(lift.lift_variants(rows, ADDRESS, FakeTarget())[1])
        rows = program("cmpwi r5,0", "lvx v1,r0,r3", "lvx v2,r0,r4",
                       "vcmpequw. v0,v1,v2", "?br cr0,eq,1", "blr")
        fn = lift.lift(rows, ADDRESS, FakeTarget())
        self.assertEqual(fn.events[-1][1].args[1].kind, "P")
        with self.assertRaises(lift.Unknown):
            lift.vector_test("vcmpequw", N("K", 1), N("K", 2), "gt")


class LoopTests(unittest.TestCase):
    def test_test_before_increment_uses_current_offset(self):
        rows = program("li r6,0", "stwx r6,r3,r6", "cmpwi cr7,r6,12", "addi r6,r6,4",
                       ("bne cr7,body", lambda at: bc(at, ADDRESS+4, False, CR7_EQ)), "blr")
        fn, variants = branch.lift_variants(rows, ADDRESS, FakeTarget())
        self.assertTrue(fn.loops[0].test_before_update)
        code = variants[0][2]
        self.assertLess(code.index("again0 ="), code.index("+= 4"))
        self.assertLess(code.index("+= 4"), code.index("while (again0)"))

    def test_test_after_increment_still_uses_the_new_offset(self):
        rows = program("li r6,0", "stwx r6,r3,r6", "addi r6,r6,4", "cmpwi cr7,r6,12",
                       ("bne cr7,body", lambda at: bc(at, ADDRESS+4, False, CR7_EQ)), "blr")
        fn, variants = branch.lift_variants(rows, ADDRESS, FakeTarget())
        self.assertFalse(fn.loops[0].test_before_update)
        self.assertNotIn("again0", variants[0][2])

    def test_substitution_preserves_load_identity(self):
        node = N("L", "unsigned int", N("V", 3), 0)
        node.at = 96
        changed = branch.substitute(node, {branch.key(node.args[1]): N("V", 5)}, set())
        self.assertEqual(changed.at, node.at)
        self.assertNotEqual(branch.key(node), branch.key(changed))
        self.assertIs(node, branch.substitute(node, {}, set()))

    def test_table_scan_needs_a_sentinel_in_the_current_record(self):
        current = N("V", 2)
        def recover(offset):
            word = N("L", "unsigned int", N("A", current, 64), offset)
            test = N("CMP", "w", N("OP", "&", word, N("K", 1)), N("K", 0))
            loop = SimpleNamespace(kind="cond", test_before_update=True, carried={1: 2},
                                   update={2: N("OP", "+", current, N("K", 256))},
                                   cond=("cond", test, "eq", True), init={2: N("G", 0x800)})
            return predicates.cursor(SimpleNamespace(loops=[loop]), current)
        shape = recover(60)
        self.assertEqual(shape.stride, 256)
        code = predicates.affine_source(shape, False, False)
        self.assertLess(code.index("block->words[15]"), code.index("++p;"))
        with self.assertRaises(lift.Unknown):
            recover(60 + 256)


class Affine(unittest.TestCase):
    def chain(self, order=(0, 1, 2), offsets=(0, 16, 32, 48)):
        point = N("L", lift.VECTOR, N("P", 0), 0)
        rows = [N("L", lift.VECTOR, N("A", N("P", 1), d), 0) for d in offsets]
        total = rows[3]
        for lane, row in zip(order, rows):
            splat = N("OP", "vector", "vspltw", point, lane)
            total = N("OP", "vector", "vmaddfp", splat, row, total)
        return total

    def test_recover_consecutive_vectors_and_lane_order(self):
        point, base, at = predicates.affine(self.chain())
        self.assertEqual((point.kind, base.kind, base.args, at), ("L", "P", (1,), 0))
        for wrong in (self.chain((0, 2, 1)), self.chain(offsets=(0, 16, 48, 32)),
                      self.chain(offsets=(0, 16, 33, 48))):
            with self.assertRaises(lift.Unknown):
                predicates.affine(wrong)

    def test_distinguish_a_mask_from_a_normalised_result(self):
        self.assertEqual(predicates.boolean(N("OP", "&", N("K", 1), N("K", 1))), 1)
        with self.assertRaises(lift.Unknown):
            predicates.boolean(N("OP", "&", N("K", 1), N("K", 255)))
        code = predicates.affine_source(predicates.Layout("record", offset=64), True, False)
        self.assertIn("unsigned char {fn}", code)
        self.assertIn("zero - s3) != 0", code)

    def test_key_parameter_forms(self):
        for mode, term in (("vector", "V needle"), ("pair", "value.key.high"),
                           ("words", "{a, b, c, d}")):
            code = predicates.key_source(mode, 0x400, 0x900, 12, 40, 76, 8)
            self.assertIn(term, code)
            self.assertIn("g_00000900.objects[i]->flags |= 8", code)
            self.assertIn("char gap2[24]", code)


if __name__ == "__main__":
    unittest.main()
