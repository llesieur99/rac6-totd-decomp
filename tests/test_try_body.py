"""Tests for tools/try_body.py and tools/todo.py, on synthetic words.

Neither the compiler nor the retail executables are needed: what is tested
is how a difference is classed, how a claim is completed from the command
line, and how a function is put in its class.
"""

import argparse
import os
import sys
import tempfile
import unittest
from types import SimpleNamespace
from unittest.mock import patch

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import todo  # noqa: E402
import try_body  # noqa: E402

MFLR_R0 = 0x7C0802A6
MTLR_R0 = 0x7C0803A6
MFCTR_R0 = 0x7C0902A6
ADDI_R1 = 0x38210070
ADDI_R1_OTHER = 0x38210080
BLR = 0x4E800020
NOP = 0x60000000


def blob(*words):
    return b"".join(w.to_bytes(4, "big") for w in words)


class ClassifyTest(unittest.TestCase):
    def test_equal_words(self):
        self.assertEqual(try_body.classify(BLR, BLR), "")

    def test_another_displacement_is_operands(self):
        self.assertEqual(try_body.classify(ADDI_R1, ADDI_R1_OTHER), "operands")

    def test_another_extended_opcode_is_opcode(self):
        # mflr and mtlr share the primary opcode 31
        self.assertEqual(try_body.classify(MFLR_R0, MTLR_R0), "opcode")

    def test_another_special_register_is_operands(self):
        # mflr and mfctr are both mfspr
        self.assertEqual(try_body.classify(MFLR_R0, MFCTR_R0), "operands")

    def test_missing_and_extra(self):
        self.assertEqual(try_body.classify(BLR, None), "missing")
        self.assertEqual(try_body.classify(None, NOP), "extra")


class WordDiffTest(unittest.TestCase):
    def test_a_swapped_epilogue(self):
        rows = try_body.word_diff(blob(MTLR_R0, ADDI_R1, BLR), blob(ADDI_R1, MTLR_R0, BLR, NOP))
        self.assertEqual([r[3] for r in rows], ["opcode", "opcode", "", "extra"])
        self.assertEqual(try_body.summary(rows),
                         "3 of 4 words differ (1 extra, 2 opcode); the first at +0x0")

    def test_a_match(self):
        rows = try_body.word_diff(blob(BLR), blob(BLR))
        self.assertEqual(try_body.summary(rows), "all 1 words match")


class ObjdumpTest(unittest.TestCase):
    def test_a_line_is_read_without_its_comment(self):
        text = ("Disassembly of section .data:\n\n"
                "0000000000010210 <.data>:\n"
                "   10210:\tf8 21 ff 91 \tstdu    r1,-112(r1) # ffffffffffffff90\n"
                "   10214:\t7c 08 02 a6 \tmflr    r0\n")
        self.assertEqual(try_body.parse_objdump(text),
                         {0x10210: "stdu r1,-112(r1)", 0x10214: "mflr r0"})


class PackagePlacementTest(unittest.TestCase):
    @staticmethod
    def image(address, body):
        seg = SimpleNamespace(is_load=True, flags=5, offset=0, vaddr=address, filesz=len(body))
        def read(at, size):
            return body[at-address:at-address+size]
        return SimpleNamespace(data=body, program_headers=lambda: [seg], read_vaddr=read)

    def test_unique_alignment_and_displacement(self):
        pattern = bytes.fromhex("8062000c 4e800020")
        other = bytes.fromhex("8062fff8 4e800020")
        elf = self.image(0x8000, b"x" + pattern + b"xxx" + other)
        self.assertEqual(try_body.unique_body(elf, pattern, 2), 0x800c)
        self.assertIsNone(try_body.unique_body(elf, pattern, None))
        self.assertIsNone(try_body.unique_body(self.image(0, pattern + other), pattern, 2))
        self.assertIsNone(try_body.unique_body(self.image(0, bytes.fromhex("8063fff8 4e800020")), pattern, 2))

    def test_matching_code_requires_descriptor_and_global_evidence(self):
        # Map a TOC entry after each synthetic text segment.
        dcode = bytes.fromhex("8062000c 4e800020")
        pcode = bytes.fromhex("8062fff8 4e800020")
        disc = self.image(0x1000, dcode + bytes(4) + bytes.fromhex("00004000"))
        pkg = self.image(0x2000, pcode + bytes(4) + bytes.fromhex("00005000"))
        claim = try_body.vb.Claim("f.c", 0x1000, 8, [])
        claim.toc["disc"], claim.slot["disc"] = 0x1000, 0x100c
        claim.callees["g_00004000"] = (0x4000, None)
        with patch.object(try_body, "descriptor", side_effect=lambda e: [(0x1000, 0x1000)] if e is disc else [(0x2000, 0x2014)]), \
                patch.object(try_body, "writable_data", return_value=[(0x4000, 0x6000)]):
            self.assertEqual(try_body.find_package(claim, disc, pkg),
                             (0x2000, {"g_00004000": 0x5000}, 0x2014, 0x200c))
            claim.slot["disc"] += 4
            with self.assertRaises(try_body.vb.ClaimError):
                try_body.find_package(claim, disc, pkg)


class ClaimTest(unittest.TestCase):
    def namespace(self, **values):
        base = {"build": "disc", "address": None, "size": None, "flags": None, "callee": None,
                "toc": None, "slot": None}
        base.update(values)
        return argparse.Namespace(**base)

    def draft(self, text):
        handle = tempfile.NamedTemporaryFile("w", suffix=".c", delete=False, encoding="utf-8")
        with handle:
            handle.write(text)
        self.addCleanup(os.unlink, handle.name)
        return handle.name

    def test_a_draft_without_a_header_takes_the_command_line(self):
        path = self.draft("void f(void) { }\n")
        claim = try_body.claim_of(path, self.namespace(address=0x100, size=8, flags="-O2",
                                                       callee=[("g", 0x200)]))
        self.assertEqual(claim, (0x100, 8, ["-O2"], {"g": 0x200}, None, None))

    def test_a_draft_without_an_address_is_refused(self):
        path = self.draft("void f(void) { }\n")
        with self.assertRaises(try_body.vb.ClaimError):
            try_body.claim_of(path, self.namespace(size=8, flags="-O2"))

    def test_the_command_line_overrides_the_header(self):
        path = self.draft("/*\n * Address  : 0x00010210\n"
                          " * Extent   : 0x00010210 .. 0x00010218 (8 bytes, 2 instructions)\n"
                          " * Flags    : -O1\n */\nvoid f(void) { }\n")
        self.assertEqual(try_body.claim_of(path, self.namespace(flags="-O2")),
                         (0x10210, 8, ["-O2"], {}, None, None))

    def test_the_toc_of_the_header_and_of_the_command_line(self):
        path = self.draft("/*\n * Address  : 0x00069888\n"
                          " * Extent   : 0x00069888 .. 0x00069890 (8 bytes, 2 instructions)\n"
                          " * TOC      : 0x0088FF38 (disc)\n * Slot     : 0x0088AA84 (disc)\n"
                          " * Flags    : -O2\n */\nfloat f(void) { return 75.5f; }\n")
        self.assertEqual(try_body.claim_of(path, self.namespace())[4:], (0x88FF38, 0x88AA84))
        self.assertEqual(try_body.claim_of(path, self.namespace(toc=0x88FF00, slot=0x88AA80))[4:],
                         (0x88FF00, 0x88AA80))

    def test_the_first_toc_access(self):
        self.assertEqual(try_body.first_toc_access(blob(0xC022AB4C, BLR)), 0xAB4C - 0x10000)
        self.assertEqual(try_body.first_toc_access(blob(0x80640010, 0x80620010)), 0x10)
        self.assertIsNone(try_body.first_toc_access(blob(BLR)))

    def test_a_callee_argument(self):
        self.assertEqual(try_body.callee_argument("sub_10200=0x10200"), ("sub_10200", 0x10200))
        with self.assertRaises(argparse.ArgumentTypeError):
            try_body.callee_argument("0x10200")


class TodoTest(unittest.TestCase):
    LWZ_R3_TOC = 0x80620010          # lwz r3, 0x10(r2)
    LWZ_R3_R4 = 0x80640010           # lwz r3, 0x10(r4)
    BCTR = 0x4E800420

    def test_padding_is_not_part_of_the_body(self):
        self.assertEqual(todo.body_words(blob(BLR, NOP, 0)), [BLR])

    def test_a_toc_read(self):
        self.assertTrue(todo.uses_toc([self.LWZ_R3_TOC, BLR]))
        self.assertFalse(todo.uses_toc([self.LWZ_R3_R4, BLR]))

    def test_a_call_target(self):
        # bl +8 from 0x1000
        self.assertEqual(todo.call_targets([0x48000009], 0x1000), [0x1008])
        # bl -4 from 0x1000
        self.assertEqual(todo.call_targets([0x4BFFFFFD], 0x1000), [0xFFC])

    def classify(self, words, starts=(), accepted=None, parked=(), address=0x1000):
        feature = todo.features(words, address)
        return todo.classify(feature, words, set(starts), accepted or {}, set(parked), address)[0]

    def test_classes(self):
        self.assertEqual(self.classify([BLR]), "ready")
        self.assertEqual(self.classify([BLR], accepted={blob(BLR): "f.c"}), "twin")
        self.assertEqual(self.classify([self.LWZ_R3_TOC, BLR]), "toc")
        self.assertEqual(self.classify([self.BCTR]), "table")
        self.assertEqual(self.classify([0x48000009, BLR]), "unbounded")
        self.assertEqual(self.classify([0x48000009, BLR], starts=[0x1008]), "ready")
        self.assertEqual(self.classify([BLR], parked=[0x1000]), "parked")

    def test_a_body_that_calls_is_no_twin(self):
        words = [0x48000009, BLR]
        self.assertEqual(self.classify(words, starts=[0x1008], accepted={blob(*words): "f.c"}), "ready")

    def test_parked_rows_of_the_table(self):
        table = {0x100: (0x90, "sub_100", "parked", "none"), 0x200: (None, "sub_200", "parked", "none"),
                 0x300: (0x280, "sub_300", "accepted", "body-gate")}
        self.assertEqual(todo.parked_addresses("disc", table), {0x90})
        self.assertEqual(todo.parked_addresses("package", table), {0x100, 0x200})


if __name__ == "__main__":
    unittest.main()
