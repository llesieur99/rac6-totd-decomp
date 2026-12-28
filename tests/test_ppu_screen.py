"""Tests for tools/ppu_screen.py: reading the functions of an object, and
compiling the units of a screen."""
import os
import struct
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "tools"))

import ppu_screen  # noqa: E402


def section(name_off, sh_type, offset, size, link=0, info=0, align=1, entsize=0):
    return (struct.pack(">II", name_off, sh_type)
            + struct.pack(">QQQQ", 0, 0, offset, size)
            + struct.pack(">II", link, info)
            + struct.pack(">QQ", align, entsize))


def object_file(code: bytes, section_size: int) -> bytes:
    """A relocatable ELF64 with one function `f`, alone in `.text.f`, whose
    section is `section_size` bytes long."""
    shstr = b"\0.text.f\0.symtab\0.strtab\0.shstrtab\0"
    strtab = b"\0f\0"
    symbols = bytes(24) + struct.pack(">IBBHQQ", 1, 0x12, 0, 1, 0, len(code))
    text = code + b"\x60\x00\x00\x00" * ((section_size - len(code)) // 4)
    out = bytearray(64)
    offsets = []
    for blob in (text, symbols, strtab, shstr):
        offsets.append(len(out))
        out += blob
    shoff = len(out)
    out += section(0, 0, 0, 0)
    out += section(1, 1, offsets[0], len(text), align=8)
    out += section(9, 2, offsets[1], len(symbols), link=3, info=1, entsize=24)
    out += section(17, 3, offsets[2], len(strtab))
    out += section(25, 3, offsets[3], len(shstr))
    out[:4] = b"\x7fELF"
    struct.pack_into(">Q", out, 0x28, shoff)
    struct.pack_into(">3H", out, 0x3A, 64, 5, 4)
    return bytes(out)


class ElfFunctionsTest(unittest.TestCase):
    CODE = bytes.fromhex("38600000" "60000000" "4e800020")

    def test_the_padding_after_a_function(self):
        pads = {}
        found = ppu_screen.elf_functions(object_file(self.CODE, 16), pads)
        self.assertEqual(found["f"], (self.CODE, []))
        self.assertEqual(pads, {"f": 4})

    def test_no_padding(self):
        pads = {}
        ppu_screen.elf_functions(object_file(self.CODE, 12), pads)
        self.assertEqual(pads, {"f": 0})


if __name__ == "__main__":
    unittest.main()


class FileTocTest(unittest.TestCase):
    """A load through the pointer to the file's own TOC (-mminimal-toc)."""

    class Disc:
        def __init__(self, words):
            self.words = words

        def read_vaddr(self, address, n):
            return b"".join(self.words[address + k].to_bytes(4, "big") for k in range(0, n, 4))

    def test_the_entries_hold_the_same(self):
        # the unit's .toc1: a global's address at 0, a float at 4
        toc1 = {"data": bytes(4) + bytes.fromhex("3F80000000000000"),
                "relocs": {0: ("g_10100000_7280_3", 0)}}
        pointer = 0x85F0EC
        disc = self.Disc({pointer - 0x8000 + 8: 0x10100000,
                          pointer - 0x8000: 0x3F800000, pointer - 0x8000 + 4: 0})
        lwz_unit, lwz_disc = 0x813E8000, 0x813E8008        # lwz r9,-32768/-32760(r30)
        self.assertTrue(ppu_screen.same_entry(lwz_unit, lwz_disc, toc1, pointer, disc))
        lfs_unit, lfs_disc = 0xC01E8004, 0xC01E8000        # lfs f0,-32764/-32768(r30)
        self.assertTrue(ppu_screen.same_entry(lfs_unit, lfs_disc, toc1, pointer, disc))
        # another entry, another register, or another base: not the same
        self.assertFalse(ppu_screen.same_entry(lwz_unit, 0x813E8000, toc1, pointer, disc))
        self.assertFalse(ppu_screen.same_entry(lwz_unit, 0x815E8008, toc1, pointer, disc))
        self.assertFalse(ppu_screen.same_entry(0x81298000, 0x81298008, toc1, pointer, disc))


class UnitTest(unittest.TestCase):
    def test_a_unit_too_large_for_its_toc_is_split(self):
        sizes = []

        def compile_units(units, run, cell, image):
            for name, _flags in units:
                with open(os.path.join(run, name + ".c"), encoding="utf-8") as handle:
                    count = handle.read().count("void c_")
                sizes.append(count)
                if count > 1:
                    with open(os.path.join(run, name + ".err"), "w", encoding="utf-8") as handle:
                        handle.write("/tmp/x.s:12: Error: operand out of range (0x000000000000fe54 "
                                     "is not between 0xffffffffffff8000 and 0x0000000000007fff)\n")
                else:
                    open(os.path.join(run, name + ".o"), "wb").close()

        cands = [(0x10000, "k%d" % k, "-O2", "void {fn}(void)\n{\n}\n") for k in range(4)]
        with tempfile.TemporaryDirectory() as work, \
                mock.patch.object(ppu_screen, "compile_units", compile_units), \
                mock.patch.object(ppu_screen, "elf_functions", lambda *_a: {}):
            result = ppu_screen.screen(cands, None, {0x10000: 4}, work, "", None)
        self.assertEqual(sizes, [4, 2, 2, 1, 1, 1, 1])
        self.assertEqual(result, {(0x10000, "k%d" % k): False for k in range(4)})

    def test_a_candidate_in_cplusplus_has_a_unit_of_its_own(self):
        seen = {}

        def compile_units(units, run, cell, image):
            for name, flags in units:
                with open(os.path.join(run, ppu_screen.file_of(name)), encoding="utf-8") as handle:
                    seen[ppu_screen.file_of(name)] = (flags, handle.read())
                open(os.path.join(run, name + ".o"), "wb").close()

        code = "void {fn}(int *p0, int p1)\n{\n    *p0 = (p1 == 3);\n}\n"
        cands = [(0x10000, "c", "-O2", code), (0x10000, "x", "-O2", ppu_screen.ppu_handles.ppu_cxx.MARK + code)]
        with tempfile.TemporaryDirectory() as work, \
                mock.patch.object(ppu_screen, "compile_units", compile_units), \
                mock.patch.object(ppu_screen, "elf_functions", lambda *_a: {}):
            result = ppu_screen.screen(cands, None, {0x10000: 4}, work, "", None)
        self.assertEqual(result, {(0x10000, "c"): False, (0x10000, "x"): False})
        (plain,), (cxx,) = ([v for n, v in seen.items() if n.endswith(e)] for e in (".c", ".cpp"))
        self.assertEqual((plain[0], cxx[0]), ("-O2", "-O2 -fno-exceptions"))
        self.assertNotIn('extern "C"', plain[1])
        self.assertIn('extern "C" void ', cxx[1])

    def test_the_functions_a_cplusplus_error_names_by_its_line(self):
        parts = {"a": "int x;\nint y;\n", "b": "int z;\n"}
        self.assertEqual(ppu_screen.refused("/w/x0_0.cpp:2: error: no\n", parts), {"a"})
        self.assertEqual(ppu_screen.refused("/w/x0_0.cpp:4: error: no\n", parts), {"b"})
        self.assertEqual(ppu_screen.refused("/w/x0_0.cpp:4: warning: well\n", parts), set())

    def test_another_failure_of_a_unit_is_reported(self):
        def compile_units(units, run, cell, image):
            for name, _flags in units:
                with open(os.path.join(run, name + ".err"), "w", encoding="utf-8") as handle:
                    handle.write("ppu-lv2-as: cannot open\n")

        cands = [(0x10000, "k%d" % k, "-O2", "void {fn}(void)\n{\n}\n") for k in range(2)]
        with tempfile.TemporaryDirectory() as work, \
                mock.patch.object(ppu_screen, "compile_units", compile_units):
            with self.assertRaises(RuntimeError):
                ppu_screen.screen(cands, None, {0x10000: 4}, work, "", None)
