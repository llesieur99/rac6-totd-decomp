"""Tests for tools/rebuild_program.py, on synthetic executables.

The retail executables and the compiler are not needed: what is tested is
how the claimed extents are checked for a second owner, and how the
linked candidates' bytes are written into a copy of the retail image.
"""

import hashlib
import io
import os
import struct
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from unittest import mock

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import rebuild_program as rp  # noqa: E402
import verify_bodies as vb  # noqa: E402
from ppu_elf import ElfError, PpuElf  # noqa: E402

BASE = 0x10000
DATA = 0x100


def retail_elf(body: bytes) -> bytes:
    """A big-endian ELF64 with one loadable segment at BASE, from file
    offset DATA."""
    out = bytearray(DATA + len(body))
    out[0:16] = b"\x7fELF\x02\x02\x01" + b"\x00" * 9
    struct.pack_into(">HH", out, 0x10, 2, 0x15)
    struct.pack_into(">QQ", out, 0x20, 0x40, 0)
    struct.pack_into(">5H", out, 0x36, 56, 1, 64, 0, 0)
    struct.pack_into(">II6Q", out, 0x40, 1, 5, DATA, BASE, BASE, len(body), len(body), 0x10)
    out[DATA:] = body
    return bytes(out)


def candidate(sections: list[tuple[bytes, int, bytes]]) -> bytes:
    """A big-endian ELF64 holding (name, address, bytes) sections."""
    names = b"\x00" + b"".join(name + b"\x00" for name, _a, _d in sections) + b".shstrtab\x00"
    out = bytearray(0x40)
    placed = []
    for name, address, data in sections:
        placed.append((names.index(name + b"\x00"), address, len(out), len(data)))
        out += data
    strtab = len(out)
    out += names
    while len(out) % 8:
        out.append(0)
    shoff = len(out)
    out += bytes(64 * (len(sections) + 2))
    out[0:16] = b"\x7fELF\x02\x02\x01" + b"\x00" * 9
    struct.pack_into(">Q", out, 0x28, shoff)
    struct.pack_into(">HHH", out, 0x3A, 64, len(sections) + 2, len(sections) + 1)
    for index, (name_off, address, offset, size) in enumerate(placed, 1):
        struct.pack_into(">IIQQQQ", out, shoff + 64 * index, name_off, 1, 6, address, offset, size)
    struct.pack_into(">IIQQQQ", out, shoff + 64 * (len(sections) + 1), names.index(b".shstrtab"), 3,
                     0, 0, strtab, len(names))
    return bytes(out)


def claim(name: str, address: int, size: int, slot: int | None = None) -> vb.Claim:
    out = vb.Claim(file=name, disc=address, size=size, flags=["-O2"])
    if slot is not None:
        out.toc["disc"] = BASE + 0x8000
        out.slot["disc"] = slot
    return out


BODY = bytes(range(0x40))


class PinnedTest(unittest.TestCase):
    def test_both_builds_have_a_pinned_hash(self):
        for build in ("disc", "package"):
            self.assertRegex(rp.pinned(build) or "", r"^[0-9a-f]{64}$")


class OwnersTest(unittest.TestCase):
    def test_adjacent_extents_have_one_owner_each(self):
        _extents, overlaps = rp.owners([claim("a.c", BASE, 8), claim("b.c", BASE + 8, 8)], "disc")
        self.assertEqual(overlaps, [])

    def test_an_overlap_is_reported(self):
        _extents, overlaps = rp.owners([claim("a.c", BASE, 8), claim("b.c", BASE + 4, 8)], "disc")
        self.assertEqual(len(overlaps), 1)
        self.assertIn("a.c", overlaps[0])
        self.assertIn("b.c", overlaps[0])

    def test_a_claim_on_the_other_build_is_not_counted(self):
        extents, _overlaps = rp.owners([claim("a.c", BASE, 8)], "package")
        self.assertEqual(extents, [])


class ComposeTest(unittest.TestCase):
    def setUp(self):
        self.gate = tempfile.mkdtemp()
        self.retail = retail_elf(BODY)
        self.elf = PpuElf(self.retail)

    def write(self, stem: str, sections) -> None:
        with open(os.path.join(self.gate, stem + ".disc.elf"), "wb") as handle:
            handle.write(candidate(sections))

    def test_the_retail_bytes_rebuild_the_retail_image(self):
        self.write("a", [(b".text", BASE + 8, BODY[8:16])])
        image, stats = rp.compose(self.retail, self.elf, [claim("a.c", BASE + 8, 8)], "disc", self.gate)
        self.assertEqual(bytes(image), self.retail)
        self.assertEqual((stats["bodies"], stats["body_bytes"]), (1, 8))

    def test_only_the_claimed_extent_is_taken_from_the_candidate(self):
        # the candidate's .text runs past the claim: the padding is not written
        self.write("a", [(b".text", BASE + 8, BODY[8:16] + b"\xFF" * 4)])
        image, _stats = rp.compose(self.retail, self.elf, [claim("a.c", BASE + 8, 8)], "disc", self.gate)
        self.assertEqual(bytes(image), self.retail)

    def test_a_different_body_changes_the_image(self):
        self.write("a", [(b".text", BASE + 8, b"\x00" * 8)])
        image, _stats = rp.compose(self.retail, self.elf, [claim("a.c", BASE + 8, 8)], "disc", self.gate)
        self.assertNotEqual(bytes(image), self.retail)
        self.assertEqual(bytes(image[DATA + 8:DATA + 16]), b"\x00" * 8)

    def test_a_missing_candidate_is_listed(self):
        _image, stats = rp.compose(self.retail, self.elf, [claim("a.c", BASE, 8)], "disc", self.gate)
        self.assertEqual(stats["missing"], ["a.c"])

    def test_the_toc_entries_are_written_at_the_slot(self):
        self.write("a", [(b".text", BASE, BODY[0:8]), (b".toc", BASE + 0x20, b"\xAA\xBB\xCC\xDD")])
        image, stats = rp.compose(self.retail, self.elf, [claim("a.c", BASE, 8, slot=BASE + 0x20)],
                                  "disc", self.gate)
        self.assertEqual(bytes(image[DATA + 0x20:DATA + 0x24]), b"\xAA\xBB\xCC\xDD")
        self.assertEqual((stats["entries"], stats["entry_bytes"]), (1, 4))

    def test_entries_apart_are_written_each_at_its_slot(self):
        first, second = bytes.fromhex("11223344"), bytes.fromhex("AABBCCDD")
        self.write("a", [(b".text", BASE, BODY[0:8]), (b".toc.e0", BASE + 0x30, first),
                         (b".toc.e1", BASE + 0x20, second)])
        image, stats = rp.compose(self.retail, self.elf, [claim("a.c", BASE, 8, slot=BASE + 0x20)],
                                  "disc", self.gate)
        self.assertEqual(bytes(image[DATA + 0x20:DATA + 0x24]), second)
        self.assertEqual(bytes(image[DATA + 0x30:DATA + 0x34]), first)
        self.assertEqual((stats["entries"], stats["entry_bytes"]), (2, 8))

    def test_two_functions_may_share_an_entry_holding_the_same_bytes(self):
        entry = BODY[0x20:0x24]
        self.write("a", [(b".text", BASE, BODY[0:8]), (b".toc", BASE + 0x20, entry)])
        self.write("b", [(b".text", BASE + 8, BODY[8:16]), (b".toc", BASE + 0x20, entry)])
        claims = [claim("a.c", BASE, 8, slot=BASE + 0x20), claim("b.c", BASE + 8, 8, slot=BASE + 0x20)]
        image, stats = rp.compose(self.retail, self.elf, claims, "disc", self.gate)
        self.assertEqual(stats["conflicts"], [])
        self.assertEqual(bytes(image), self.retail)

    def test_two_owners_of_one_code_byte_are_a_conflict(self):
        self.write("a", [(b".text", BASE, BODY[0:8])])
        self.write("b", [(b".text", BASE + 4, BODY[4:12])])
        _image, stats = rp.compose(self.retail, self.elf, [claim("a.c", BASE, 8), claim("b.c", BASE + 4, 8)],
                                   "disc", self.gate)
        self.assertEqual(len(stats["conflicts"]), 4)

    def test_an_extent_outside_the_file_is_refused(self):
        with self.assertRaises(ElfError):
            rp.file_offset(self.elf, BASE + len(BODY) - 4, 8)


class MainTest(unittest.TestCase):
    def run_main(self, text: bytes, pinned: str | None = None) -> tuple[int, str]:
        directory = tempfile.mkdtemp()
        gate = os.path.join(directory, "gate")
        os.makedirs(gate)
        retail = os.path.join(directory, "EBOOT.elf")
        with open(retail, "wb") as handle:
            handle.write(retail_elf(BODY))
        with open(os.path.join(gate, "a.disc.elf"), "wb") as handle:
            handle.write(candidate([(b".text", BASE, text)]))
        claims = ([claim("a.c", BASE, 8)], {"a.c": {"leaf"}}, [])
        out = io.StringIO()
        if pinned is None:
            pinned = hashlib.sha256(retail_elf(BODY)).hexdigest()
        with mock.patch.object(rp.progress, "claims", return_value=claims), \
                mock.patch.object(rp, "pinned", return_value=pinned), redirect_stdout(out):
            code = rp.main(["--gate", gate, "--disc", retail, "--disc-only"])
        return code, out.getvalue()

    def test_the_retail_image_passes(self):
        code, out = self.run_main(BODY[0:8])
        self.assertEqual(code, 0)
        self.assertIn("the retail executable, byte for byte", out)
        self.assertIn("the pinned one", out)

    def test_an_executable_other_than_the_pinned_one_fails(self):
        code, out = self.run_main(BODY[0:8], pinned="0" * 64)
        self.assertEqual(code, 1)
        self.assertIn("is not the pinned executable", out)

    def test_a_different_image_fails(self):
        code, out = self.run_main(b"\x00" * 8)
        self.assertEqual(code, 1)
        self.assertIn("bytes differ from the retail executable", out)


if __name__ == "__main__":
    unittest.main()
