"""Tests for tools/ppu_screen.py: reading the functions of an object."""
import os
import struct
import sys
import unittest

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
