"""Tests for tools/verify_bodies.py, on synthetic headers, words and files.

The compiler and the retail executables are not needed: what is tested is
how a claim is read, how the link step rewrites a delay slot, how a body
is compared and how the claims are checked against the placement table.
"""

import os
import struct
import sys
import tempfile
import unittest
from unittest import mock

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import verify_bodies as vb  # noqa: E402


def source(package=True, callee=True, extent="0x006D9344 .. 0x006D9368 (36 bytes, 9 instructions)",
           flags="-O2 -falign-functions=4", code=None):
    lines = ["/*", " * A wrapper.", " *",
             " * Address  : 0x006D9344",
             " * Extent   : " + extent]
    if package:
        lines += [" * Package  : NPUA80965 v01.00, at 0x007049B4 .. 0x007049D8",
                  " *            (the first target; the same source matches there too)"]
    if callee == "disc-only":
        lines.append(" * Callee   : `sub_70F6EC`, at 0x006E407C (disc)")
    elif callee:
        lines.append(" * Callee   : `sub_70F6EC`, at 0x006E407C (disc) and 0x0070F6EC (package)")
    if flags:
        lines.append(" * Flags    : " + flags)
    lines.append(" */")
    if code is None:
        code = ("\nvoid sub_70F6EC(void);\n\nvoid sub_7049B4(void)\n{\n"
                "    sub_70F6EC();\n}\n")
    return "\n".join(lines) + "\n" + code


class ParseClaimTest(unittest.TestCase):
    def test_a_claim_on_both_builds(self):
        claim = vb.parse_claim("sub_7049B4.c", source())
        self.assertEqual(claim.disc, 0x6D9344)
        self.assertEqual(claim.size, 36)
        self.assertEqual(claim.package, 0x7049B4)
        self.assertEqual(claim.flags, ["-O2", "-falign-functions=4"])
        self.assertEqual(claim.callees, {"sub_70F6EC": (0x6E407C, 0x70F6EC)})
        self.assertEqual(claim.symbols("disc"), {"sub_70F6EC": 0x6E407C})
        self.assertEqual(claim.symbols("package"), {"sub_70F6EC": 0x70F6EC})
        self.assertEqual(claim.address("package"), 0x7049B4)

    def test_a_claim_on_the_disc_only(self):
        leaf = "\nint sub_6D9344(void)\n{\n    return 0;\n}\n"
        claim = vb.parse_claim("sub_6D9344.c", source(package=False, callee=False, code=leaf))
        self.assertIsNone(claim.package)
        self.assertIsNone(claim.address("package"))
        self.assertEqual(claim.callees, {})

    def test_the_defined_function_is_not_a_callee(self):
        leaf = "\nint sub_6D9344(void)\n{\n    return 0;\n}\n"
        claim = vb.parse_claim("sub_6D9344.c", source(callee=False, code=leaf))
        self.assertEqual(claim.callees, {})

    def test_an_extent_that_disagrees_is_refused(self):
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", source(extent="0x006D9344 .. 0x006D9367 (36 bytes, 9 instructions)"))
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", source(extent="0x006D9340 .. 0x006D9364 (36 bytes, 9 instructions)"))

    def test_a_header_without_flags_is_refused(self):
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", source(flags=None))

    def test_a_call_the_header_does_not_place_is_refused(self):
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", source(callee=False))

    def test_a_package_claim_needs_the_callee_in_the_package(self):
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", source(callee="disc-only"))
        claim = vb.parse_claim("x.c", source(package=False, callee="disc-only"))
        self.assertEqual(claim.symbols("disc"), {"sub_70F6EC": 0x6E407C})


class LinkStepTest(unittest.TestCase):
    BASE = 0x2000

    @staticmethod
    def bl(at, target):
        return 0x48000001 | ((target - at) & 0x03FFFFFC)

    def test_the_script_places_the_body_and_the_callees(self):
        script = vb.linker_script(0x6D9344, {"sub_70F6EC": 0x6E407C})
        self.assertIn("  .sub_70F6EC = 0x6E407C;\n", script)
        self.assertIn("  sub_70F6EC = 0x6E407C;\n", script)
        self.assertIn("  .text 0x6D9344 : { *(.text) }\n", script)

    def test_a_call_through_a_stub_gets_the_toc_restore(self):
        stub = 0x1000
        words = [self.bl(self.BASE, stub), vb.NOP, 0x4E800020]
        self.assertEqual(vb.apply_link_rule(words, self.BASE, {stub}), 1)
        self.assertEqual(words[1], vb.TOC_RESTORE)

    def test_other_calls_and_branches_are_left_alone(self):
        stub = 0x1000
        words = [self.bl(self.BASE, 0x3000), vb.NOP,                    # not a stub
                 self.bl(self.BASE + 8, stub), 0x7C0802A6,              # no nop to rewrite
                 0x48000000 | ((stub - (self.BASE + 16)) & 0x03FFFFFC),  # b, without link
                 vb.NOP]
        before = list(words)
        self.assertEqual(vb.apply_link_rule(words, self.BASE, {stub}), 0)
        self.assertEqual(words, before)

    def test_the_rule_on_a_linked_file(self):
        stub = 0x1000
        code = struct.pack(">3I", self.bl(self.BASE, stub), vb.NOP, 0x4E800020)
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "candidate.elf")
            with open(path, "wb") as handle:
                handle.write(linked_elf(code, self.BASE))
            with open(path, "rb") as handle:
                self.assertEqual(vb.text_section(handle.read())[1:], (self.BASE, 12))
            out = vb.link_step(path, frozenset({stub}))
            self.assertEqual(struct.unpack(">3I", out)[1], vb.TOC_RESTORE)
            self.assertEqual(vb.link_step(path, frozenset({stub})), out)


def linked_elf(code: bytes, address: int) -> bytes:
    """A minimal big-endian ELF64 with a .text section at `address`."""
    shstrtab = b"\x00.text\x00.shstrtab\x00"
    text_off = 0x40
    shstr_off = text_off + len(code)
    shoff = (shstr_off + len(shstrtab) + 7) & ~7
    out = bytearray(shoff + 3 * 64)
    out[0:16] = b"\x7fELF\x02\x02\x01" + b"\x00" * 9
    struct.pack_into(">HH", out, 0x10, 2, 0x15)
    struct.pack_into(">Q", out, 0x28, shoff)
    struct.pack_into(">HHH", out, 0x34, 64, 56, 0)
    struct.pack_into(">HHH", out, 0x3A, 64, 3, 2)
    out[text_off:text_off + len(code)] = code
    out[shstr_off:shstr_off + len(shstrtab)] = shstrtab
    struct.pack_into(">IIQQQQIIQQ", out, shoff + 64, 1, 1, 6, address, text_off, len(code), 0, 0, 4, 0)
    struct.pack_into(">IIQQQQIIQQ", out, shoff + 128, 7, 3, 0, 0, shstr_off, len(shstrtab), 0, 0, 1, 0)
    return bytes(out)


class CompareTest(unittest.TestCase):
    def test_match(self):
        self.assertEqual(vb.compare_code(b"\x01\x02\x03\x04", b"\x01\x02\x03\x04", 0x100, 4),
                         "match: 4 bytes at 0x100")

    def test_first_difference(self):
        self.assertEqual(vb.compare_code(b"\x01\x02\x03\x04", b"\x01\x02\x09\x04", 0x100, 4),
                         "difference at 0x102 (+2 bytes in)")

    def test_a_body_of_another_size_fails(self):
        self.assertTrue(vb.compare_code(b"\x01\x02\x03\x04", b"\x01\x02", 0x100, 4).startswith("size:"))
        self.assertEqual(vb.status("size: the linked body is 2 bytes, the claim says 4"), "FAIL")
        self.assertEqual(vb.status("not claimed"), "not claimed")


class TableTest(unittest.TestCase):
    TABLE = ("package\tdisc\talias\trole\tevidence\n"
             "0x007049B4\t0x006D9344\tsub_7049B4\taccepted\tbody-gate\n"
             "0x0070F6EC\t0x006E407C\tsub_70F6EC\tcallee\tcall-site\n"
             "0x00800000\t-\tsub_800000\tparked\tnone\n")

    def rows(self, text=None):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "table.tsv")
            with open(path, "w", encoding="utf-8") as handle:
                handle.write(text or self.TABLE)
            return vb.read_table(path)

    def test_a_consistent_claim(self):
        claim = vb.parse_claim("sub_7049B4.c", source())
        self.assertEqual(vb.check_table([claim], self.rows(), complete=True), [])
        self.assertIsNone(self.rows()[0x800000][0])

    def test_a_disc_address_the_table_contradicts(self):
        text = self.TABLE.replace("0x007049B4\t0x006D9344", "0x007049B4\t0x006D9348")
        claim = vb.parse_claim("sub_7049B4.c", source())
        self.assertEqual(len(vb.check_table([claim], self.rows(text), complete=False)), 1)

    def test_a_callee_the_table_does_not_place(self):
        text = self.TABLE.replace("0x0070F6EC\t0x006E407C", "0x0070F6EC\t-")
        claim = vb.parse_claim("sub_7049B4.c", source())
        self.assertEqual(len(vb.check_table([claim], self.rows(text), complete=False)), 1)

    def test_a_body_gate_row_no_file_claims(self):
        self.assertEqual(len(vb.check_table([], self.rows(), complete=True)), 1)
        self.assertEqual(vb.check_table([], self.rows(), complete=False), [])

    def test_a_disc_only_claim_the_table_places(self):
        leaf = "\nint sub_6D9344(void)\n{\n    return 0;\n}\n"
        claim = vb.parse_claim("sub_6D9344.c", source(package=False, callee=False, code=leaf))
        problems = vb.check_table([claim], self.rows(), complete=False)
        self.assertEqual(len(problems), 1)
        self.assertIn("claims the disc only", problems[0])


class CommandTest(unittest.TestCase):
    LINKS = {"disc.elf": "disc.lds", "package.elf": "package.lds"}

    def test_in_a_container(self):
        commands = vb.compile_commands(os.path.join("src", "text", "a.c"), "out", ["-O2"],
                                       self.LINKS, "cell", "an-image")
        self.assertEqual(len(commands), 1)
        command = commands[0]
        self.assertEqual(command[:3], ["docker", "run", "--rm"])
        self.assertIn("an-image", command)
        script = command[-1]
        self.assertIn("/usr/local/cell/host-linux/ppu/bin/ppu-lv2-gcc -c -nostdinc -fno-builtin -O2", script)
        self.assertIn("-T /out/disc.lds -o /out/disc.elf", script)
        self.assertIn("-T /out/package.lds -o /out/package.elf", script)

    def test_natively(self):
        commands = vb.compile_commands("a.c", "out", ["-O1"], self.LINKS, "cell", None)
        self.assertEqual(len(commands), 3)
        self.assertEqual(commands[0][0], os.path.join("cell", "host-linux", "ppu", "bin", "ppu-lv2-gcc"))
        self.assertIn("-O1", commands[0])
        self.assertEqual(commands[1][0], os.path.join("cell", "host-linux", "ppu", "bin", "ppu-lv2-ld"))


class MainTest(unittest.TestCase):
    ENV = ("RAC6_CELL", "RAC6_DOCKER_IMAGE", "RAC6_DISC_ELF", "RAC6_PACKAGE_ELF")

    def run_main(self, argv):
        environ = {k: v for k, v in os.environ.items() if k not in self.ENV}
        with mock.patch.dict(os.environ, environ, clear=True), \
                mock.patch("sys.stderr"), mock.patch("sys.stdout"):
            return vb.main(argv)

    def test_the_compiler_is_required(self):
        self.assertEqual(self.run_main([]), 2)

    def test_a_missing_compiler_is_reported(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.assertEqual(self.run_main(["--cell", tmp]), 2)

    def test_a_missing_executable_is_reported(self):
        with tempfile.TemporaryDirectory() as tmp:
            missing = os.path.join(tmp, "none.elf")
            self.assertEqual(self.run_main(["--cell", tmp, "--docker", "an-image",
                                            "--disc", missing, "--disc-only"]), 2)


if __name__ == "__main__":
    unittest.main()
