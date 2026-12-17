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

    def test_no_alignment_word_after_return(self):
        elf = Image()
        target = NS(elf=elf, bases=dict.fromkeys((0x1000, 0x1080, 0x1090), 0x8000))
        struct.pack_into(">I", elf.data, 124, jobs.objects.BLR)
        for i, mode in ((128, 0), (144, 1)):
            elf.data[i:i+12] = jobs.objects.RUN
            elf.data[i+7] = mode
            struct.pack_into(">I", elf.data, i+12, 0x48000000 | (-(i+12) & 0x3fffffc))
        self.assertEqual(jobs.span(target, 0x1000), 128)
        del target.bases[0x1090]
        with self.assertRaises(ValueError):
            jobs.span(target, 0x1000)

    def test_high_base_and_signed_low_half(self):
        base = N("A", N("G", 0x2000), 0x20000)
        self.assertEqual(jobs.offset(N("OP", "+", base, N("K", -256))), (0x2000, 0x1ff00))
        for low in (N("K", -32769), N("K", 32768), N("P", 0)):
            with self.assertRaises(ValueError):
                jobs.offset(N("OP", "+", base, low))

    def test_storage_order_and_xor_priority(self):
        fn, paths, target, end = example()
        fn.events[2] = [("cond", N("CMP", "w", N("OP", "^", N("P", 1),
                                                   N("K", 0xffff0000)), N("K", -1)), "eq", True)]
        fn.calls[4] = dict(target=0x350, tail=False, snap={
            0: N("A", N("G", 0x1200), 104), 1: N("A", N("G", 0x1200), 128),
            2: N("K", 16), 3: N("K", 0)})
        fn.events[5].insert(0, ("call", 4))
        job = jobs.registration(fn, paths, target, end, 0)
        self.assertEqual(job.preceding, (jobs.Setup(0x350, 104, 128, 16, 4),))
        text = jobs.source(job, (*job.callees, 0x350))
        self.assertLess(text.index("sub_350(base"), text.index("sub_300(base"))
        self.assertNotIn("four bytes of alignment", text)
        fn.calls[4]["snap"][3] = N("K", 2)
        with self.assertRaises(ValueError):
            jobs.registration(fn, paths, target, end)

    def test_constructor_loop_needs_both_zero_stores_and_stride(self):
        counter = N("K", 251)
        loop = NS(kind="ctr", header=10, body={10}, early=set(), region=set(),
                  count=(counter, False), carried={("r", 9): 1},
                  init={1: N("G", 0x1200)}, update={1: N("OP", "+", N("V", 1), N("K", 8))})
        addr = N("Z", N("V", 1))
        fn = NS(loops=[loop], events={10: [("store", "unsigned short", addr, 0, N("K", 0)),
                                         ("store", "unsigned int", addr, 4, N("K", 0))]})
        self.assertEqual(jobs.entry_count(fn, 0x1200), 251)
        with self.assertRaises(ValueError):
            jobs.entry_count(fn, 0x1204)
        loop.update[1] = N("OP", "+", N("V", 1), N("K", 4))
        with self.assertRaises(ValueError):
            jobs.entry_count(fn, 0x1200)
        loop.update[1] = N("OP", "+", N("V", 1), N("K", 8))
        fn.events[10][0] = ("store", "unsigned short", addr, 0, N("K", 1))
        with self.assertRaises(ValueError):
            jobs.entry_count(fn, 0x1200)

    def test_handle_in_storage_and_scalar_control(self):
        job = replace(jobs.registration(*example()), offsets=(40, 64, 32))
        self.assertEqual(job.storage_size, 96)
        self.assertEqual(replace(job, offsets=(44, 64, 32)).storage_size, 0)
        text = jobs.source(job, job.callees)
        controls = jobs.controls(job, job.callees)
        self.assertIn("JobHandle handle[1];", text)
        self.assertIn("(Address)&handle[0]", text)
        self.assertIn("JobHandle handle;", controls["scalar"])
        self.assertNotIn("handle[0]", controls["scalar"])
        claims = vb.parse_claims("unit_200.cpp", text)
        for c in claims:
            self.assertEqual(c.bss, ("g_00001200", 0x1200, 96))
            self.assertNotIn("g_00001200", c.symbols("disc"))
        script = vb.linker_script(job.routine, {}, bss=claims[0].bss)
        self.assertIn(".bss 0x1200 : { *(.bss) }", script)
        self.assertNotIn("g_00001200 =", script)
        for bad in (text.replace("96 bytes", "0 bytes"),
                    text.replace("96 bytes", "no size"),
                    text.replace("Slots ", "Unused "),
                    text.replace("g_00001200", "job_00001000")):
            with self.assertRaises(vb.ClaimError):
                vb.parse_claims("unit_200.cpp", bad)

    def test_bss_must_be_one_object_in_writable_zero_fill(self):
        segment = NS(vaddr=0x1000, filesz=0x100, memsz=0x200, flags=6)
        retail = NS(segment_for=lambda _: segment)
        section = NS(type=8, flags=3, index=2, addr=0x1100, size=32)
        symbol = NS(name="state", type=1, shndx=2, value=0x1100, size=32)
        linked = NS(section=lambda _: section, symbols=lambda: [symbol])
        obj = "state", 0x1100, 32
        self.assertEqual(vb.check_bss(retail, linked, obj), "")
        for altered, field, bad in ((segment, "flags", 4), (segment, "filesz", 0x101),
                                    (segment, "memsz", 0x11f), (section, "type", 1),
                                    (section, "flags", 2), (section, "size", 64),
                                    (symbol, "shndx", 0), (symbol, "type", 2),
                                    (symbol, "name", "other"), (symbol, "value", 0x1104)):
            before = getattr(altered, field)
            setattr(altered, field, bad)
            self.assertTrue(vb.check_bss(retail, linked, obj), field)
            setattr(altered, field, before)


class WordStores(unittest.TestCase):
    def test_relative_offset_is_an_integer_with_a_wide_base(self):
        base = N("L", "unsigned int", N("G", 0x1000), 16)
        offset = N("L", "unsigned int", N("Z", base), 32)
        addr = N("OP", "+", base, N("A", offset, 48))
        out = N("P", 0)
        value = jobs.lift.word_store(out, 0, addr)
        roles, ptrs, types = jobs.lift.analyse([("store", "unsigned int", out, 0, value)], [], None)
        self.assertIn(base, ptrs)
        self.assertNotIn(offset, ptrs)
        ctx = jobs.lift.Ctx(ptrs, types, roles)
        ctx.local[base], ctx.local[offset] = "image", "disp"
        self.assertEqual(jobs.lift.c_expr(value, ctx),
                         "(unsigned int)((unsigned long long)(unsigned int)image + (disp + 0x30))")
        other = N("OP", "+", N("L", "unsigned int", N("G", 0x1000), 16), addr.args[2])
        self.assertIs(jobs.lift.word_store(out, 0, other), other)

    def test_increment_of_same_word_is_not_a_pointer_increment(self):
        base = N("G", 0x1000)
        load = N("L", "unsigned int", base, 8)
        value = N("A", load, 1)
        result = jobs.lift.word_store(base, 8, value)
        self.assertEqual(result.args[:2], ("+", load))
        self.assertIs(jobs.lift.word_store(base, 4, value), value)
        self.assertIs(jobs.lift.word_store(N("G", 0x2000), 8, value), value)


if __name__ == "__main__":
    unittest.main()
