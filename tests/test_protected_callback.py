"""Synthetic examples for load identities and protected callbacks."""
import os
import sys
import unittest
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))

import ppu_branch as branch
from ppu_lift import Node as N
from test_ppu_branch import ADDRESS, FakeTarget, program


class LoadIdentity(unittest.TestCase):
    def test_reload_after_an_indirect_store_gets_its_own_value(self):
        rows = program("lwz r9,12(r3)", "stw r4,0(r9)", "lwz r8,12(r3)",
                       "addi r8,r8,12", "stw r8,12(r3)", "blr")
        fn, variants = branch.lift_variants(rows, ADDRESS, FakeTarget())
        loads = [e[1] for e in fn.events[ADDRESS] if e[0] == "load"]
        self.assertEqual([v.at for v in loads], [ADDRESS, ADDRESS + 8])
        self.assertNotEqual(branch.key(loads[0]), branch.key(loads[1]))
        self.assertTrue(any("v1 =" in z and "v1 + 0xc" in z for _, _, z in variants))

    def test_same_instruction_on_two_paths_has_one_key(self):
        left = N("L", "unsigned int", N("P", 1), 4)
        right = N("L", "unsigned int", N("P", 1), 4)
        left.at = right.at = ADDRESS
        self.assertEqual(branch.key(left), branch.key(right))


def callback():
    def reload(at):
        return N("L", "unsigned int", N("SB"), at)

    def spill(at, value):
        return ("store", "unsigned int", N("SB"), at, value)

    def install(base, value):
        return ("store", "unsigned int", base, 24, value)

    old = N("L", "unsigned int", N("Z", N("P", 0)), 24)
    test = ("cond", N("CMP", "w", N("C", 0), N("K", 0)), "eq", False)
    first = [spill(-16, N("P", 0)), spill(-12, N("P", 1)), spill(-8, N("P", 2)),
             spill(-32, N("K", 0)), ("load", old),
             install(N("Z", N("P", 0)), N("SA", -64)), spill(-64, old),
             ("call", 0), test]
    save = dict(target=0x100, id=0, at=0x40, tail=False, snap={0: N("SA", -60)})
    invoke = dict(target=None, id=1, at=0x60, tail=False, fnptr=reload(-12),
                  snap={0: reload(-16), 1: reload(-8)})
    blocks = {1: SimpleNamespace(term=("cond",), succ=[2, 3]),
              2: SimpleNamespace(succ=[3]), 3: SimpleNamespace(term=("ret",))}
    events = {1: first, 2: [("call", 1)], 3: [install(reload(-16), reload(-64))]}
    ends = [({}, ("ret", 3), {("r", 3): N("OP", "extsw", reload(-32))}, set())
            for _ in range(2)]
    return SimpleNamespace(entry=1, blocks=blocks, events=events, frame=192,
                           loops=[], calls={0: save, 1: invoke}, ends=ends)


class ProtectedCallback(unittest.TestCase):
    def test_context_is_measured_between_link_and_status(self):
        fn = callback()
        code = branch.protected_callback(fn, {0x100}, None)
        self.assertIn("context[7]", code)
        self.assertIn("prefix[24]", code)
        self.assertIn("volatile int status;", code)
        self.assertIn("returns_twice", code)
        self.assertIn("{callee:100}", code)
        self.assertIn("state->handler = current.previous;", code)
        self.assertIsNone(branch.protected_callback(fn, set(), None))

    def test_resolved_target_keeps_the_direct_stub(self):
        with patch("ppu_arity.resolve", return_value=0x700):
            self.assertIsNone(branch.protected_callback(callback(), {0x800}, None))
            self.assertIn("{callee:100}", branch.protected_callback(callback(), {0x700}, None))

    def test_only_zero_calls_the_callback(self):
        fn = callback()
        fn.events[1][-1] = (*fn.events[1][-1][:-1], True)
        self.assertIsNone(branch.protected_callback(fn, {0x100}, None))
        fn.blocks[1].succ.reverse()
        self.assertIsNotNone(branch.protected_callback(fn, {0x100}, None))

    def test_reject_other_callback_spills_exit_values_or_effects(self):
        for mutation in ("arguments", "status", "link", "store", "alignment", "spill"):
            fn = callback()
            if mutation == "arguments":
                fn.calls[1]["snap"][1] = fn.calls[1]["snap"][0]
            elif mutation == "status":
                fn.ends[1][2][("r", 3)] = N("K", 0)
            elif mutation == "link":
                fn.events[3] = []
            elif mutation == "store":
                fn.events[2].append(fn.events[1][0])
            elif mutation == "alignment":
                fn.calls[0]["snap"][0] = N("SA", -59)
            else:
                fn.events[1][0] = fn.events[1][1]
            with self.subTest(mutation=mutation):
                self.assertIsNone(branch.protected_callback(fn, {0x100}, None))


if __name__ == "__main__":
    unittest.main()
