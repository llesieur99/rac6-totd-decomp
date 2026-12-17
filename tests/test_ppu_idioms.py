"""Small synthetic loops, library shapes and vector operations."""
import os
import sys
import unittest
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))

import lift_idioms
import ppu_idioms as idioms
import ppu_lift as lift
from ppu_lift import Node


def decoded(lines):
    return [lift.parse(text) for text in lines]


class Loops(unittest.TestCase):
    def test_edges_are_relative_to_the_instruction(self):
        self.assertEqual(idioms.edges([(0x48000008, ""), (0x4200fffc, ""), (0, "")]),
                         {0: 2, 1: 0})
        for bad in (0x48000001, 0x48000002, 0x48000008, 0x4200fffc):
            self.assertIsNone(idioms.edges([(bad, "")]))

    def test_hit_can_continue_the_outer_scan_or_leave_both_loops(self):
        ops = decoded(["lbz r8,0(r3)", "lbz r9,0(r4)", "cmpw r8,r9", "beq hit",
                       "lbz r9,1(r4)", "bne inner", "addi r3,r3,1",
                       "lbz r8,0(r3)", "bne outer", "subf r5,r7,r3", "blr"])
        jumps = {5: 3, 8: 2, 3: 6}
        form = idioms.character_set(ops, jumps)
        self.assertEqual(form.kind, "strspn")
        self.assertIn("if (!*q)", form.code)
        jumps[3] = 9
        self.assertEqual(idioms.character_set(ops, jumps).kind, "strcspn")
        ops[9] = lift.parse("mr r3,r3")
        form = idioms.character_set(ops, jumps)
        self.assertEqual(form.kind, "strpbrk")
        self.assertIn("return (char *)p", form.code)
        self.assertIsNone(idioms.character_set(ops, {5: 3, 8: 4, 3: 9}))

    def test_bounded_search_requires_two_exits_and_a_consistent_stride(self):
        ops = decoded(["lwz r7,20(r3)", "ble fail", "lwz r8,4(r3)", "cmpw r8,r4",
                       "beq found", "lwz r8,4(r9)", "cmpw r8,r4", "beq found",
                       "addi r3,r3,4", "bdnz loop", "li r9,-1", "extsw r3,r9", "blr"])
        edges = {1: 10, 4: 11, 7: 11, 9: 5}
        form = idioms.indexed_search(ops, edges)
        self.assertIn("int items[4]", form.code)
        self.assertIn("char prefix[4]", form.code)
        self.assertIsNone(idioms.indexed_search(ops, {**edges, 7: 10}))
        ops[8] = lift.parse("addi r3,r3,8")
        self.assertIsNone(idioms.indexed_search(ops, edges))

    def test_signed_division_requires_the_two_inputs(self):
        ops = decoded(["divw r6,r4,r5", "stw r6,0(r3)", "mullw r8,r6,r5",
                       "subf r9,r8,r4", "stw r9,4(r3)"])
        counts = idioms.Counter(op for op, _ in ops)
        self.assertEqual(idioms.arithmetic(ops, counts).kind, "quotient-remainder")
        ops[0] = lift.parse("divw r6,r5,r4")
        self.assertIsNone(idioms.arithmetic(ops, counts))

    def test_stale_listing_refused_before_compilation(self):
        memory = SimpleNamespace(read_vaddr=lambda a, size: bytes(size))
        with patch("ppu_idioms.propose", return_value=idioms.Form("example", "body")):
            with self.assertRaisesRegex(ValueError, "listing differs"):
                lift_idioms.select({"40": [(1, "other")]}, {64}, SimpleNamespace(elf=memory))


class Vectors(unittest.TestCase):
    target = SimpleNamespace(bases={}, arities={}, arity=lambda _: None)

    def lift(self, op):
        rows = [(0, s) for s in ("lvx v1,r0,r3", "lvx v2,r0,r4", op,
                                  "stvx v0,r0,r5", "blr")]
        return lift.lift_variants(rows, 0x200, self.target)[1]

    def test_word_and_float_intrinsics(self):
        for mn, intrinsic in {**lift.VECTOR_FLOAT, **lift.VECTOR_BITS}.items():
            operands = "v1,v2,v1" if mn in ("vsel", "vmaddfp", "vnmsubfp") else "v1,v2"
            with self.subTest(mn=mn):
                z = self.lift(mn + " v0," + operands)[0][2]
                self.assertIn("__builtin_vec_" + intrinsic, z)
                self.assertEqual("(vector float)" in z, mn in lift.VECTOR_FLOAT)

    def test_splat_and_self_xor(self):
        self.assertIn("__builtin_vec_splat", self.lift("vspltw v0,v1,3")[0][2])
        self.assertFalse(self.lift("vspltw v0,v1,4"))
        self.assertIn("{0, 0, 0, 0}", self.lift("vxor v0,v7,v7")[0][2])
        self.assertFalse(self.lift("vxor v0,v7,v6"))

    def test_vector_parameter_occupies_two_slots(self):
        ops = decoded(["cmpwi cr7,r4,0", "beqlr cr7", "mtctr r9", "clrldi r6,r3,32",
                       "add r3,r3,r7", "stvx v2,r0,r6", "bdnz start", "blr"])
        self.assertIn("vector unsigned int value",
                      idioms.vector_fill(ops, {6: 3}, 0, self.target).code)
        ops[4] = lift.parse("add r3,r3,r5")
        self.assertIsNone(idioms.vector_fill(ops, {6: 3}, 0, self.target))

    def test_clear_needs_a_contiguous_aligned_range_and_separate_flag(self):
        mem = SimpleNamespace(segment_for=lambda a: SimpleNamespace(vaddr=0x200, memsz=512, flags=6))
        target = SimpleNamespace(elf=mem)
        vec = Node("OP", "vector", "zero")
        def propose(array, offset, flag):
            events = [("store", lift.VECTOR, Node("G", array), 0, vec),
                      ("store", lift.VECTOR, Node("A", Node("G", array), offset), 0, vec),
                      ("store", "unsigned int", Node("G", flag), 0, Node("K", 1))]
            with patch("ppu_lift.lift", return_value=SimpleNamespace(events=events, slots=[4, 8])):
                return idioms.vector_clear([], 0, target)
        self.assertIn("g_00000200[1] = zero", propose(0x200, 16, 0x300).code)
        for args in [(0x204, 16, 0x300), (0x200, 32, 0x300), (0x200, 16, 0x210),
                     (0x200, 16, 0x400)]:
            self.assertIsNone(propose(*args))


if __name__ == "__main__":
    unittest.main()
