"""Synthetic controls for the SPU job lifter. No game data or compiler."""
import os
import struct
import sys
import unittest
from dataclasses import replace
from types import SimpleNamespace as NS

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tools"))

import ppu_jobs as jobs
from ppu_lift import Node as N
import verify_bodies as vb


class Image:
    def __init__(self):
        self.data = bytearray(1024)
        struct.pack_into(">8I", self.data, 16, 64, 512, 0, 0, 0xc0dec0de, 0, 0x4000, 4)

    def segment_for(self, addr):
        if 0x1000 <= addr < 0x1400:
            return NS(vaddr=0x1000, filesz=len(self.data), flags=6, memsz=2048)

    def read_vaddr(self, addr, size):
        return bytes(self.data[addr - 0x1000:addr - 0x1000 + size])


def example():
    def eq(arg, value):
        return ("cond", N("CMP", "w", N("P", arg), N("K", value)), "eq", True)

    def call(address, *args):
        return dict(target=address, snap=dict(enumerate(args)), tail=False)

    state = N("G", 0x1200)
    handle = N("A", state, 32)
    calls = {1: call(0x300, state, N("A", state, 64), N("K", 32)),
             2: call(0x400, handle, N("G", 0x1000), N("G", 128), N("K", 0)),
             3: call(0x500, handle)}
    events = {1: [eq(0, 1)], 2: [eq(1, 65535)], 3: [eq(0, 0)], 4: [eq(1, 65535)],
              5: [("call", 1), ("call", 2)], 6: [("call", 3)]}
    fn = NS(address=0x200, base=0x8000, slots=[24, 8, 12], calls=calls, events=events)
    paths = [dict(blocks=blocks, ways=dict(zip(blocks, outcomes))) for blocks, outcomes in (
        ([1, 2, 5], [True, True]), ([1, 2], [True, False]),
        ([1, 3, 4, 6], [False, True, True]), ([1, 3, 4], [False, True, False]),
        ([1, 3], [False, False]))]
    target = NS(elf=Image(), entry={8: 0x1200, 12: 0x1000, 24: 128}.__getitem__)
    return fn, paths, target, 0x280


class Jobs(unittest.TestCase):
    def test_stored_length_is_not_the_footprint(self):
        elf = Image()
        self.assertTrue(jobs.valid_image(elf, 0x1000, 128))
        for size in (0, 64, 127, 528, 2048):
            self.assertFalse(jobs.valid_image(elf, 0x1000, size))
        for i in (16, 32, 40, 44):
            elf = Image()
            elf.data[i] ^= 1
            self.assertFalse(jobs.valid_image(elf, 0x1000, 128))
        elf = Image()
        del elf.data[80:]
        self.assertFalse(jobs.valid_image(elf, 0x1000, 128))

    def test_guards_and_effects(self):
        for mutation in ("missing", "extra", "priority", "unconditional"):
            fn, paths, target, end = example()
            if mutation == "missing":
                paths.pop()
            elif mutation == "extra":
                fn.events[5].append(("store",))
            elif mutation == "priority":
                fn.events[2] = fn.events[1]
            else:
                paths[-1]["blocks"].append(6)
            with self.assertRaises(ValueError):
                jobs.registration(fn, paths, target, end)

    def test_same_handle_and_count_relocation_are_required(self):
        for mutation in ("handle", "size", "slot", "mode", "callee"):
            fn, paths, target, end = example()
            if mutation == "handle":
                fn.calls[3]["snap"][0] = N("G", 0x1200)
            elif mutation == "size":
                fn.calls[2]["snap"][2] = N("K", 128)
            elif mutation == "slot":
                fn.slots[1] = 12
            elif mutation == "mode":
                fn.calls[2]["snap"][3] = N("K", 1)
            else:
                fn.calls[2]["target"] = None
            with self.assertRaises(ValueError):
                jobs.registration(fn, paths, target, end)

    def test_both_callers_must_branch_to_the_same_static_routine(self):
        elf = Image()
        target = NS(elf=elf, bases=dict.fromkeys((0x1000, 0x1080, 0x1090), 0x8000))
        struct.pack_into(">II", elf.data, 120, jobs.objects.BLR, jobs.lift.NOP_WORD)
        for i, mode in ((128, 0), (144, 1)):
            elf.data[i:i+12] = jobs.objects.RUN
            elf.data[i+7] = mode
            struct.pack_into(">I", elf.data, i+12, 0x48000000 | (-(i+12) & 0x3fffffc))
        self.assertEqual(jobs.span(target, 0x1000), 124)
        for i in (127, 135, 143, 151, 159):
            elf.data[i] ^= 1
            with self.assertRaises(ValueError):
                jobs.span(target, 0x1000)
            elf.data[i] ^= 1
        target.bases[0x1090] += 4
        with self.assertRaises(ValueError):
            jobs.span(target, 0x1000)

    def test_shared_claim_and_controls(self):
        job = jobs.registration(*example())
        resolved = (0x300, 0x888, 0x500)
        text = jobs.source(job, resolved)
        self.assertIn("sub_400(base + 0x20", text)
        self.assertIn("(unsigned int)job_00001000_size", text)
        self.assertNotIn("sub_888(", text)
        self.assertTrue(all(len(s) <= 79 for s in text.splitlines()))
        claims = vb.parse_claims("unit_200.cpp", text)
        self.assertEqual([(c.disc, c.size) for c in claims], [(512, 128), (640, 16), (656, 16)])
        self.assertEqual(claims[0].slots["disc"], [8, 12, 24])
        self.assertEqual(claims[0].symbols("disc")["job_00001000_size"], 128)
        for variant in (job, replace(job, slots=(0, 4, 8)), replace(job, slots=(0, 12, 16))):
            controls = jobs.controls(variant, resolved)
            self.assertEqual(set(controls), {"image", "size", "state", "slot", "callee", "rename"})
            for s in controls.values():
                self.assertNotEqual(s, jobs.source(variant, resolved))
                self.assertEqual(len(vb.parse_claims("unit_200.cpp", s)), 3)


if __name__ == "__main__":
    unittest.main()
