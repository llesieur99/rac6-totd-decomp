"""Synthetic caller evidence and object-code diagnostics for C units."""
import os
import sys
import unittest
from types import SimpleNamespace

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))

import extend_unit as extend
import ppu_callers
import ppu_lift
import ppu_refine
import verify_bodies as vb
from ppu_lift import Node as N


def caller(address, field=16, kind="unsigned int", via_cast=False):
    source = N("C", 0)
    base = N("Z", source)
    outgoing = N("OP", "extsw", source) if via_cast else source
    return SimpleNamespace(
        address=address,
        calls={
            0: dict(id=0, target=0x100, at=address, arity=(1, 1), snap={0: N("P", 0)}),
            1: dict(id=1, target=0x200, at=address+12, arity=(3, 3), snap={2: outgoing, 5: source}),
        },
        events={address: [("load", N("L", kind, base, field))]})


class Group(unittest.TestCase):
    def test_owner_recovers_real_definition_and_flags(self):
        text = "/* header */\nvoid *sub_100(int n) { return 0; }\nint sub_200(void) { return 0; }"
        claims = [vb.Claim("unit.c", a, 8, [*ppu_lift.FLAGS.split(), vb.FUNCTION_SECTIONS],
                           symbol="sub_%X" % a) for a in (0x100, 0x200)]
        code, pointers, flags = extend.owner(text, claims)
        self.assertEqual(pointers, {0x100})
        self.assertEqual(flags, ppu_lift.FLAGS)
        self.assertNotIn("header", code)
        for attr, value in (("package", 0x300), ("bss", ("data", 0x800, 4)),
                            ("flags", ["-O1"]), ("symbol", None)):
            prev = getattr(claims[1], attr)
            setattr(claims[1], attr, value)
            with self.assertRaises(ValueError):
                extend.owner(text, claims)
            setattr(claims[1], attr, prev)

    def test_only_rebind_known_callees(self):
        src = ("extern char *{callee:100}(int)" + ppu_lift.HIDDEN + ";\n"
               "extern int {callee:200}(void);\n"
               "void {fn}(int n) { {callee:100}(n); {callee:200}(); }")
        code = extend.bind(src, {0x100})
        self.assertNotIn("hidden", code)
        self.assertIn("sub_100(n)", code)
        self.assertIn("extern int {callee:200}", code)
        self.assertIsNone(extend.bind("void {fn}() { {callee:100}(); }", {0x100}))

    def test_branch_and_patch_point(self):
        rows = [(0x4bfffffd, "bl previous"), (0, "other")]
        self.assertEqual(list(extend.local_targets(0x200, rows)), [0x1fc])
        for next_word in (ppu_lift.NOP_WORD, ppu_lift.TOC_RESTORE_WORD):
            self.assertFalse(list(extend.local_targets(0x200, [rows[0], (next_word, "")])))

    def test_draft_keeps_old_code_and_excludes_conflicts(self):
        flags = [*ppu_lift.FLAGS.split(), vb.FUNCTION_SECTIONS]
        claims = [vb.Claim("unit.c", a, 8, flags, symbol="sub_%X" % a,
                           callees={"sub_700": (0x700, None)}) for a in (256, 512)]
        prefix = ("extern void sub_700(int);\nvoid sub_100(void) {}\n"
                  "void sub_200(void) { sub_100(); }\n")
        form = dict(code="void {fn}(void) { sub_100(); }", size=12, padding=4, slots=[])
        conflict = dict(form, code="extern void {callee:700}(float);\n" + form["code"])
        candidates = {"300": form, "304": form, "104": form, "400": form,
                      "500": dict(form, slots=[16]), "600": conflict}
        draft, skipped = extend.draft(prefix, claims, candidates, claims, {0x400})
        self.assertIn(prefix, draft)
        result = vb.parse_claims("unit.c", draft)
        self.assertEqual([(r.disc, r.size) for r in result], [(256, 8), (512, 8), (768, 16)])
        self.assertEqual(set(skipped), {"104", "304", "400", "500", "600"})


class Evidence(unittest.TestCase):
    def test_consensus_uses_distinct_callers_and_clamps_to_arity(self):
        facts = ppu_callers.Callers()
        for _ in range(2):
            facts.observe(caller(0x300))
        self.assertFalse(facts.layout(0x100))
        self.assertFalse(facts.pointer_parameters({0x100}))
        facts.observe(caller(0x400))
        self.assertEqual(facts.layout(0x100)[16]["callers"], [0x300, 0x400])
        self.assertEqual(facts.pointer_parameters({0x100}), {(0x200, 2): [0x300, 0x400]})
        facts.observe(caller(0x500, 18, "unsigned short"))
        self.assertFalse(facts.layout(0x100))

    def test_conflicting_prototypes_and_fields(self):
        facts = ppu_callers.Callers()
        a, b = caller(0x300), caller(0x400)
        facts.observe(a)
        facts.observe(b)
        facts.observe(caller(0x500, kind="float"))
        self.assertFalse(facts.layout(0x100))
        other = caller(0x600)
        other.calls[0]["target"] = 0x888
        facts.observe(other)
        self.assertFalse(facts.pointer_parameters({0x100}))

    def test_pointer_field_needs_independent_dereferences(self):
        facts = ppu_callers.Callers()
        for a in (0x300, 0x400):
            fn = caller(a)
            base = fn.events[a][0][1]
            fn.events[a].append(("load", N("L", "float", N("Z", base), 12)))
            facts.observe(fn)
            if a == 0x300:
                self.assertEqual(facts.view(0x100), "")
        self.assertIn("char pad_0[16];", facts.view(0x100))
        self.assertIn("void *field_10;", facts.view(0x100))

    def test_store_and_load_share_one_offset(self):
        facts = ppu_callers.Callers()
        facts.observe(caller(0x300))
        other = caller(0x500)
        other.events = {0: [("store", "unsigned int", N("A", N("C", 0), 12), 4, N("K", 2))]}
        facts.observe(other)
        self.assertEqual(facts.layout(0x100)[16]["type"], "unsigned int")


class Feedback(unittest.TestCase):
    def test_retry_requires_matching_registers_and_a_proven_pointer(self):
        move = (0x7c651b78).to_bytes(4, "big")
        sign = (0x7c6507b4).to_bytes(4, "big")
        first = bytes(4)
        delta = ppu_refine.measure(0x300, first + move, first + sign, [])
        self.assertEqual(delta.copies, ((4, 3, 5),))
        for word in (0x7c661b78, 0x7c652378):
            self.assertFalse(ppu_refine.measure(0x300, word.to_bytes(4, "big"), sign, []).copies)
        src = ("extern void {callee:200}(int, int, int);\nvoid {fn}(int n) {\n"
               "    int r0 = sub_100(n);\n    {callee:200}(1, 0, r0);\n}\n")
        args = (delta, {0x100}, {(0x200, 2)})
        revised = ppu_refine.forward_pointer(src, 0x300, caller(0x300), *args)
        self.assertIn("void *r0", revised)
        self.assertIn("int, int, void *", revised)
        cast = caller(0x300, via_cast=True)
        self.assertIsNone(ppu_refine.forward_pointer(src, 0x300, cast, *args))
        self.assertIsNone(ppu_refine.forward_pointer(src, 0x300, caller(0x300), delta, set(), {}))

    def test_remainder_feedback_needs_unchanged_divide(self):
        def ops(register, divisor):
            return b"".join(w.to_bytes(4, "big") for w in
                            (31 << 26 | divisor << 16 | 491 << 1,
                             31 << 26 | register << 21 | 235 << 1))
        a = ops(5, 4)
        line = "result.remainder = dividend % divisor;"
        for b in (ops(4, 4), ops(4, 5), a):
            d = ppu_refine.measure(0, a, b, [])
            change = ppu_refine.quotient_remainder(line, d, b, a)
            self.assertEqual(bool(change), b == ops(4, 4))
        self.assertLess(ppu_refine.measure(0, a, a, []).rank(),
                        ppu_refine.measure(0, a, a[:4], []).rank())


if __name__ == "__main__":
    unittest.main()
