"""Tests for tools/verify_bodies.py, on synthetic headers, words and files.

The compiler and the retail executables are not needed: what is tested is
how a claim is read, how the link step rewrites a delay slot, how a body
is compared and how the claims are checked against the placement table.
"""

import contextlib
import io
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


class SelectedBuildsTest(unittest.TestCase):
    def test_only_selected_package_claims_require_a_package_elf(self):
        with tempfile.TemporaryDirectory() as tmp:
            disc = os.path.join(tmp, "disc.elf")
            with open(disc, "wb") as f:
                f.write(b"invalid fixture")
            for name, package in (("a.c", ""), ("b.c", " * Package  : NPUA80965 v01.00, at 0x20000 .. 0x20004\n")):
                with open(os.path.join(tmp, name), "w", encoding="utf-8") as f:
                    f.write("/*\n * Address  : 0x10000\n * Extent   : 0x10000 .. 0x10004 (4 bytes)\n"
                            + package + " * Flags    : -O2\n */\nvoid f(void) {}\n")
            args = ["--src", tmp, "--cell", tmp, "--docker", "unused", "--disc", disc,
                    "--package", os.path.join(tmp, "missing")]
            for selection, needs_package in ((["a.c"], False), (["b.c"], True), (["--disc-only", "b.c"], False)):
                with self.subTest(selection=selection), contextlib.redirect_stderr(io.StringIO()) as err:
                    self.assertEqual(vb.main(args + selection), 2)
                    message = err.getvalue()
                    self.assertIn("package's executable" if needs_package else "not an ELF", message)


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


def toc_source(base=" * TOC      : 0x0088FF38 (disc), the module descriptor's",
               slot=" * Slot     : 0x0088AA84 (disc)", package=False, glob=None):
    lines = ["/*", " * Address  : 0x00069888",
             " * Extent   : 0x00069888 .. 0x00069890 (8 bytes, 2 instructions)"]
    if package:
        lines.append(" * Package  : NPUA80965 v01.00, at 0x00070000 .. 0x00070008")
    lines += [line for line in (base, slot, glob) if line]
    lines += [" * Flags    : -O2 -falign-functions=4", " */"]
    return "\n".join(lines) + "\nfloat sub_69888(void)\n{\n    return 75.5f;\n}\n"


class CompilerTest(unittest.TestCase):
    """The compiler a file names is the one that compiles it."""

    FIRST = " * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),\n"
    SECOND = " * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),\n"

    def text(self, line):
        return source(package=False, callee="disc-only").replace(" * Flags ", line + " * Flags ")

    def test_the_version_is_read(self):
        for line, version in (("", "4.1.1"), (self.FIRST, "4.1.1"), (self.SECOND, "4.0.2")):
            with self.subTest(version=version, line=line):
                self.assertEqual(vb.parse_claim("a.c", self.text(line)).compiler, version)

    def test_a_compiler_the_gate_has_not_is_refused(self):
        with self.assertRaisesRegex(vb.ClaimError, "GCC 3.4.6"):
            vb.parse_claim("a.c", self.text(self.SECOND.replace("4.0.2", "3.4.6")))

    def test_each_file_is_compiled_with_the_root_of_its_compiler(self):
        for line, root in ((self.FIRST, "first"), (self.SECOND, "second")):
            with self.subTest(root=root), tempfile.TemporaryDirectory() as tmp:
                claim = vb.parse_claim("a.c", self.text(line))
                options = {"cells": {"4.1.1": "first", "4.0.2": "second"}, "image": "an-image",
                           "keep": None, "src": tmp}
                failed = mock.Mock(returncode=1, stdout="", stderr="refused")
                with mock.patch.dict(vb._WORKER, {"options": options, "elf": {"disc": None}}), \
                        mock.patch.object(vb.subprocess, "run", return_value=failed) as run:
                    vb.gate([claim])
                self.assertTrue(any(root + ":" in w for w in run.call_args_list[0][0][0]))

    def test_the_second_compiler_is_asked_for_only_by_a_file_that_names_it(self):
        for line, message in ((self.SECOND, "--cell-402"), (self.FIRST, "executable is not at")):
            with self.subTest(message=message), tempfile.TemporaryDirectory() as tmp:
                with open(os.path.join(tmp, "a.c"), "w", encoding="utf-8") as f:
                    f.write(self.text(line))
                args = ["--src", tmp, "--cell", tmp, "--docker", "unused",
                        "--disc", os.path.join(tmp, "missing"), "a.c"]
                with mock.patch.dict(os.environ), contextlib.redirect_stderr(io.StringIO()) as err:
                    os.environ.pop("RAC6_CELL_402", None)
                    self.assertEqual(vb.main(args), 2)
                self.assertIn(message, err.getvalue())


class TocClaimTest(unittest.TestCase):
    def test_a_base_and_its_slot(self):
        claim = vb.parse_claim("sub_69888.c", toc_source())
        self.assertEqual(claim.toc, {"disc": 0x88FF38})
        self.assertEqual(claim.slot, {"disc": 0x88AA84})

    def test_a_base_without_a_slot_is_refused(self):
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", toc_source(slot=None))
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", toc_source(base=None))

    def test_a_slot_out_of_reach_is_refused(self):
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", toc_source(slot=" * Slot     : 0x00887F37 (disc)"))
        claim = vb.parse_claim("x.c", toc_source(slot=" * Slot     : 0x00887F38 (disc)"))
        self.assertEqual(claim.slot["disc"] - claim.toc["disc"], -0x8000)

    def test_a_package_claim_needs_the_package_base(self):
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", toc_source(package=True))
        claim = vb.parse_claim("x.c", toc_source(
            package=True, base=" * TOC      : 0x0088FF38 (disc) and 0x008AB078 (package)",
            slot=" * Slot     : 0x0088AA84 (disc) and 0x008A5BC4 (package)"))
        self.assertEqual(claim.toc, {"disc": 0x88FF38, "package": 0x8AB078})

    def test_a_global_is_placed_like_a_callee(self):
        claim = vb.parse_claim("x.c", toc_source(glob=" * Global   : `g_100E6CE0`, at 0x100E6CE0 (disc)"))
        self.assertEqual(claim.symbols("disc"), {"g_100E6CE0": 0x100E6CE0})

    def test_the_script_puts_the_base_and_the_entries(self):
        script = vb.linker_script(0x69888, {}, 0x88FF38, 0x88AA84)
        self.assertIn("  .got 0x887F38 : { __toc_window = .; }\n", script)
        self.assertIn("  .toc 0x88AA84 : { *(.toc) }\n", script)
        self.assertNotIn(".got", vb.linker_script(0x69888, {}))

    def test_the_strings_are_placed(self):
        claim = vb.parse_claim("x.c", toc_source(glob=" * Strings  : 0x10000768 (disc)"))
        self.assertEqual(claim.strings, {"disc": 0x10000768})
        script = vb.linker_script(0x69888, {}, 0x88FF38, 0x88AA84, strings=0x10000768)
        self.assertIn("  .rodata 0x10000768 : { *(.rodata*) }\n", script)
        self.assertNotIn(".rodata", vb.linker_script(0x69888, {}, 0x88FF38, 0x88AA84))
        # a claim of the package gives the package's address too
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", toc_source(
                package=True, base=" * TOC      : 0x0088FF38 (disc) and 0x008AB078 (package)",
                slot=" * Slot     : 0x0088AA84 (disc) and 0x008A5BC4 (package)",
                glob=" * Strings  : 0x10000768 (disc)"))

    def test_a_function_placed_by_its_descriptor(self):
        claim = vb.parse_claim("x.c", toc_source(
            glob=" * Function : `sub_13E10`, at 0x00013E10 (disc), its descriptor at 0x00859FB8"))
        self.assertEqual(claim.descriptors, {"sub_13E10": (0x13E10, 0x859FB8)})
        script = vb.linker_script(0x69888, {"sub_13E10": 0x13E10}, descriptors={"sub_13E10": 0x859FB8})
        # the dot-alias at the code, the plain name at the descriptor
        self.assertIn("  .sub_13E10 = 0x13E10;\n", script)
        self.assertIn("  sub_13E10 = 0x859FB8;\n", script)
        self.assertNotIn("  sub_13E10 = 0x13E10;\n", script)
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", toc_source(
                package=True, base=" * TOC      : 0x0088FF38 (disc) and 0x008AB078 (package)",
                slot=" * Slot     : 0x0088AA84 (disc) and 0x008A5BC4 (package)",
                glob=" * Function : `sub_13E10`, at 0x00013E10 (disc), its descriptor at 0x00859FB8"))

    def test_a_file_toc_is_placed(self):
        claim = vb.parse_claim("x.c", toc_source(glob=" * File TOC : 0x008570EC (disc)"))
        self.assertEqual(claim.file_toc, {"disc": 0x8570EC})
        script = vb.linker_script(0x69888, {}, 0x88FF38, 0x88AA84, file_toc=0x8570EC)
        self.assertIn("  .toc1 0x8570EC : { *(.toc1) }\n", script)
        self.assertNotIn(".toc1", vb.linker_script(0x69888, {}, 0x88FF38, 0x88AA84))
        # it is reached through the TOC: the slot is given
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", toc_source(base=None, slot=None,
                                             glob=" * File TOC : 0x008570EC (disc)"))
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", toc_source(
                package=True, base=" * TOC      : 0x0088FF38 (disc) and 0x008AB078 (package)",
                slot=" * Slot     : 0x0088AA84 (disc) and 0x008A5BC4 (package)",
                glob=" * File TOC : 0x008570EC (disc)"))

    def test_the_entries_are_compared(self):
        self.assertEqual(vb.compare_toc(bytes.fromhex("42970000"), bytes.fromhex("42970000"), 0x88AA84), "")
        self.assertEqual(vb.compare_toc(bytes.fromhex("4297000042970000"), bytes.fromhex("4297000042980000"),
                                        0x88AA84),
                         "TOC entry at 0x88AA88: the retail holds 42970000, the candidate 42980000")

    def test_the_entries_of_a_linked_file(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "candidate.elf")
            with open(path, "wb") as handle:
                handle.write(linked_elf(bytes.fromhex("4E800020"), 0x1000, b".toc"))
            self.assertEqual(vb.toc_entries(path), (0x1000, bytes.fromhex("4E800020")))
            with open(path, "wb") as handle:
                handle.write(linked_elf(bytes.fromhex("4E800020"), 0x1000))
            self.assertIsNone(vb.toc_entries(path))


def sections_elf(sections: list[tuple[bytes, int, bytes]]) -> bytes:
    """A minimal big-endian ELF64 with the sections given: (name, address,
    bytes)."""
    names = b"\x00" + b"".join(name + b"\x00" for name, _a, _b in sections) + b".shstrtab\x00"
    data, offsets, at = b"", [], 0x40
    for _name, _address, body in sections:
        offsets.append(at + len(data))
        data += body
    shstr_off = 0x40 + len(data)
    shoff = (shstr_off + len(names) + 7) & ~7
    count = len(sections) + 2
    out = bytearray(shoff + count * 64)
    out[0:16] = b"\x7fELF\x02\x02\x01" + b"\x00" * 9
    struct.pack_into(">HH", out, 0x10, 2, 0x15)
    struct.pack_into(">Q", out, 0x28, shoff)
    struct.pack_into(">HHH", out, 0x34, 64, 56, 0)
    struct.pack_into(">HHH", out, 0x3A, 64, count, count - 1)
    out[0x40:0x40 + len(data)] = data
    out[shstr_off:shstr_off + len(names)] = names
    name_at = 1
    for index, ((name, address, body), offset) in enumerate(zip(sections, offsets)):
        struct.pack_into(">IIQQQQIIQQ", out, shoff + 64 * (index + 1), name_at, 1, 3, address,
                         offset, len(body), 0, 0, 4, 0)
        name_at += len(name) + 1
    struct.pack_into(">IIQQQQIIQQ", out, shoff + 64 * (count - 1), name_at, 3, 0, 0, shstr_off,
                     len(names), 0, 0, 1, 0)
    return bytes(out)


class Memory:
    """The retail's bytes at some addresses."""
    def __init__(self, *at: tuple[int, bytes]):
        self.at = at

    def read_vaddr(self, address: int, size: int) -> bytes:
        for start, body in self.at:
            if start <= address and address + size <= start + len(body):
                return body[address - start:address - start + size]
        raise ValueError("unmapped")


APART = " * Slots    : 0x0088B2D8, 0x0088FAF8,\n *            0x0088FB20 (disc)"

ASM = """\t.section\t".toc","aw"
.LC1:
\t.tc32 .LC0[TC],.LC0
.LC2:
\t.tc32 g_10100000[TC],g_10100000
\t.section\t.text.f,"ax",@progbits
.f:
\tlwz 4,.LC1@toc(2)
.L3:
\tblr
\t.section\t.rodata.str1.8,"aMS",@progbits,1
\t.align 3
.LC0:
\t.string\t"invalid"
"""


class ApartTest(unittest.TestCase):
    def test_the_slots_of_entries_apart(self):
        claim = vb.parse_claim("x.c", toc_source(slot=APART))
        self.assertEqual(claim.slots, {"disc": [0x88B2D8, 0x88FAF8, 0x88FB20]})
        self.assertEqual(claim.slot, {"disc": 0x88B2D8})
        self.assertEqual(vb.parse_claim("x.c", toc_source()).slots, {})

    def test_what_entries_apart_do_not_take(self):
        for header in (" * Slots    : 0x0088FAF8, 0x0088B2D8 (disc)",
                       " * Slots    : 0x0088B2D8, 0x0088B2D8 (disc)",
                       " * Slots    : 0x0088B2D8 (disc)",
                       " * Slots    : 0x00887F00, 0x0088B2D8 (disc)",
                       APART + "\n * Slot     : 0x0088AA84 (disc)",
                       APART + "\n * Strings  : 0x100067A8 (disc)",
                       APART + "\n * File TOC : 0x008570EC (disc)"):
            with self.assertRaises(vb.ClaimError, msg=header):
                vb.parse_claim("x.c", toc_source(slot=header))
        with self.assertRaises(vb.ClaimError):
            vb.parse_claim("x.c", toc_source(
                package=True, base=" * TOC      : 0x0088FF38 (disc) and 0x008AB078 (package)",
                slot=APART))

    def test_each_entry_and_each_piece_in_a_section_of_its_own(self):
        asm, entries, pieces = vb.split_entries(ASM)
        self.assertEqual((entries, pieces), (2, 1))
        lines = asm.split("\n")
        self.assertEqual(lines[lines.index(".LC1:") - 1], '\t.section\t".toc.e0","aw"')
        self.assertEqual(lines[lines.index(".LC2:") - 1], '\t.section\t".toc.e1","aw"')
        self.assertEqual(lines[lines.index(".LC0:") - 1], '\t.section\t".rodata.l0","a"')
        # a label of the code is left alone
        self.assertEqual(lines[lines.index(".L3:") - 1], "\tlwz 4,.LC1@toc(2)")

    def test_the_script_places_each_entry_and_each_piece(self):
        script = vb.linker_script(0x69888, {}, 0x88FF38, None, apart=[0x88FB20, 0x88B2D8],
                                  pieces=[0x10014758, 0x100067A8])
        self.assertIn("  .got 0x887F38 : { __toc_window = .; }\n", script)
        self.assertLess(script.index(".toc.e1 0x88B2D8"), script.index(".toc.e0 0x88FB20"))
        self.assertLess(script.index(".rodata.l1 0x100067A8"), script.index(".rodata.l0 0x10014758"))
        self.assertNotIn("*(.toc) ", script)
        probe = vb.linker_script(0x69888, {}, 0x88FF38, None, apart=[0x88B2D8, 0x88B2E0],
                                 pieces=[0x89FF38, None])
        self.assertIn("  .rodata.l1 ALIGN(8) : { *(.rodata.l1) }\n", probe)

    def test_each_entry_goes_to_the_slot_that_holds_its_value(self):
        string, glob = 0x10014758, 0x10100000
        probe = sections_elf([(b".toc.e0", 0x88B2D8, struct.pack(">I", 0x89FF38)),
                              (b".toc.e1", 0x88B2E0, struct.pack(">I", glob)),
                              (b".rodata.l0", 0x89FF38, b"invalid\x00")])
        slots = [0x88B2D8, 0x88FAF8]
        retail = Memory((slots[0], struct.pack(">I", glob)),
                        (slots[1], struct.pack(">I", string)),
                        (string, b"invalid\x00"))
        self.assertEqual(vb.place_apart(probe, slots, 2, 1, retail),
                         (([slots[1], slots[0]], [string]), ""))
        # another string on the disc: no slot holds the candidate's
        other = Memory((slots[0], struct.pack(">I", glob)),
                       (slots[1], struct.pack(">I", string)),
                       (string, b"invalix\x00"))
        placement, failed = vb.place_apart(probe, slots, 2, 1, other)
        self.assertIsNone(placement)
        self.assertIn("TOC entry 0", failed)
        # a datum no label opens is not placed
        stray = sections_elf([(b".toc.e0", 0x88B2D8, struct.pack(">I", glob)),
                              (b".rodata", 0x89FF38, b"x\x00")])
        self.assertIn("no label opens", vb.place_apart(stray, slots[:1], 1, 0, retail)[1])


# what the compiler writes for a file with a TOC of its own
FILE_ASM = """\t.section\t".toc","aw"
\t.section\t".text"
\t.section\t".toc1","aw"
.LCTOC1 = .+32768
.LC1:
\t.long g_1
.LC2:
\t.quad 0x3f80000000000000
\t.section\t".text"
.f:
\tlwz 3,.LC1-.LCTOC1(30)
\tlfs 1,.LC2-.LCTOC1(30)
\t.section\t".toc","aw"
.LCTOC0:
\t.tc32 .LCTOC1[TC],.LCTOC1
\t.section\t.rodata.str1.8,"aMS",@progbits,1
.LC0:
\t.string\t"invalid"
"""


class FileSlotsTest(unittest.TestCase):
    TOC = " * File TOC : 0x008570EC (disc)\n"

    def test_the_slots_of_the_files_own_toc(self):
        claim = vb.parse_claim("x.c", toc_source(
            slot=" * Slot     : 0x0088AA84 (disc)\n" + self.TOC
            + " * File slots : 0x00857100, 0x00857120 (disc),"))
        self.assertEqual(claim.file_slots, {"disc": [0x857100, 0x857120]})
        self.assertEqual(claim.file_toc, {"disc": 0x8570EC})

    def test_what_the_slots_do_not_take(self):
        slot = " * Slot     : 0x0088AA84 (disc)\n"
        for header in (slot + " * File slots : 0x00857100 (disc)",
                       slot + self.TOC + " * File slots : 0x00857120, 0x00857100 (disc)",
                       slot + self.TOC + " * File slots : 0x00857100, 0x00857100 (disc)",
                       slot + self.TOC + " * File slots : 0x008570E8 (disc)",
                       slot + self.TOC + " * File slots : 0x008670EC (disc)",
                       slot + self.TOC + " * Strings  : 0x100067A8 (disc)\n"
                       " * File slots : 0x00857100 (disc)"):
            with self.assertRaises(vb.ClaimError, msg=header):
                vb.parse_claim("x.c", toc_source(slot=header))

    def test_the_entries_leave_the_assembly_whole(self):
        asm, entries, pieces = vb.split_file_toc(FILE_ASM)
        self.assertEqual([(lines[0], size) for lines, size in entries], [(".LC1:", 4), (".LC2:", 8)])
        self.assertEqual(pieces, 1)
        self.assertNotIn(".LCTOC1 =", asm)
        # every instruction and the pointer's entry stay as the compiler wrote them
        kept = [line for line in FILE_ASM.split("\n") if line.startswith("\tl") or ".tc32" in line]
        self.assertEqual([line for line in asm.split("\n") if line in kept], kept)

    def test_an_unknown_line_of_the_files_toc_is_refused(self):
        with self.assertRaises(vb.ElfError):
            vb.split_file_toc(FILE_ASM.replace("\t.long g_1", "\t.byte 1"))

    def test_each_entry_is_laid_at_its_offset(self):
        entries = vb.split_file_toc(FILE_ASM)[1]
        lines = vb.laid_file_toc(entries, [0x20, 0x8]).split("\n")
        self.assertEqual(lines[:8], ['\t.section\t".toc1","aw"', ".LCTOC1 = .+32768", "\t.space 8",
                                     ".LC2:", "\t.quad 0x3f80000000000000", "\t.space 16",
                                     ".LC1:", "\t.long g_1"])
        with self.assertRaises(vb.ElfError):
            vb.laid_file_toc(entries, [0xC, 0x8])

    def test_the_first_link_lays_the_strings_on_their_alignment(self):
        for base in (0x8AFE5C, 0x88FF78):
            at = vb.past_reach(base)
            self.assertEqual(at % 16, 0)
            self.assertTrue(0 <= at - base - 2 * vb.TOC_REACH < 16)


def cpp_source(flags="-O2 -falign-functions=4 -ffunction-sections -fno-rtti", second=True):
    """A C++ file that claims two functions of one definition by symbol."""
    lines = ["/*", " * The destructor of a class.", " *",
             " * Symbol   : `_ZN1BD1Ev`, the destructor of the complete object",
             " * Address  : 0x00010000",
             " * Extent   : 0x00010000 .. 0x0001000C (12 bytes, 3 instructions)",
             " * Package  : not claimed.  The pairing does not place it,",
             " *            and a match there is not claimed"]
    if second:
        lines += [" * Symbol   : `_ZN1BD0Ev`, the deleting destructor",
                  " * Address  : 0x00010010",
                  " * Extent   : 0x00010010 .. 0x00010044 (52 bytes, 13 instructions)"]
    lines += [" * Global   : `_ZTV1A`, at 0x00020000 (disc)",
              " * Callee   : `_ZdlPv`, at 0x00013D20 (disc)",
              " * Flags    : " + flags, " */"]
    return "\n".join(lines) + ("\nstruct A { virtual ~A() {} virtual void f(); };\n"
                               "struct B : A { virtual ~B(); };\nB::~B() {}\n")


class SymbolClaimTest(unittest.TestCase):
    def test_one_claim_per_symbol(self):
        d1, d0 = vb.parse_claims("b.cpp", cpp_source())
        self.assertEqual((d1.symbol, d1.disc, d1.size), ("_ZN1BD1Ev", 0x10000, 12))
        self.assertEqual((d0.symbol, d0.disc, d0.size), ("_ZN1BD0Ev", 0x10010, 52))
        # the other fields are the file's, shared by both
        for claim in (d1, d0):
            self.assertEqual(claim.callees, {"_ZTV1A": (0x20000, None), "_ZdlPv": (0x13D20, None)})
            self.assertIn("-ffunction-sections", claim.flags)
            self.assertIsNone(claim.package)

    def test_a_c_file_is_one_claim(self):
        claims = vb.parse_claims("sub_7049B4.c", source())
        self.assertEqual(len(claims), 1)
        self.assertIsNone(claims[0].symbol)

    def test_what_a_file_by_symbol_needs(self):
        with self.assertRaises(vb.ClaimError):       # each function in its section
            vb.parse_claims("b.cpp", cpp_source(flags="-O2 -falign-functions=4"))
        with self.assertRaises(vb.ClaimError):       # a C++ file names its symbols
            vb.parse_claims("b.cpp", source())
        twice = cpp_source().replace("`_ZN1BD0Ev`", "`_ZN1BD1Ev`")
        with self.assertRaises(vb.ClaimError):
            vb.parse_claims("b.cpp", twice)

    def test_flags_over_two_lines(self):
        text = cpp_source(flags="-O2 -falign-functions=4\n *            -ffunction-sections -fno-rtti")
        claim = vb.parse_claims("b.cpp", text)[0]
        self.assertEqual(claim.flags, ["-O2", "-falign-functions=4", "-ffunction-sections", "-fno-rtti"])
        # an indented line that is not flags ends them
        claim = vb.parse_claim("x.c", source(flags="-O2\n *            (the file's)"))
        self.assertEqual(claim.flags, ["-O2"])

    def test_the_sources(self):
        self.assertTrue(vb.is_source("b.cpp") and vb.is_source("sub_10000.c"))
        self.assertFalse(vb.is_source("README.md"))

    def test_each_section_at_its_address(self):
        script = vb.linker_script(0x10000, {}, sections=[("_ZN1BD0Ev", 0x10010, 52),
                                                         ("_ZN1BD1Ev", 0x10000, 12)])
        self.assertIn("  .text._ZN1BD1Ev 0x10000 : { *(.text._ZN1BD1Ev) }", script)
        self.assertIn("  .text._ZN1BD0Ev 0x10010 : { *(.text._ZN1BD0Ev) }", script)
        # the file's other code goes after the last claimed function
        self.assertIn("  .text 0x10050 : { *(.text*) }", script)
        self.assertLess(script.index("_ZN1BD1Ev 0x10000"), script.index("_ZN1BD0Ev 0x10010"))


class DefinitionTest(unittest.TestCase):
    def test_a_function_in_c_linkage_is_a_definition(self):
        text = 'extern "C" void sub_10000(int p0)\n{\n}\n\nint sub_10010(void)\n{\n}\n'
        self.assertEqual(vb.DEFINITION.findall(text), ["sub_10000", "sub_10010"])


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


def segment_elf(code: bytes, vaddr: int = 0x10000) -> bytes:
    """A minimal big-endian ELF64 with one loadable segment holding `code`."""
    off = 0x200
    out = bytearray(max(0x400, off + len(code)))
    out[0:16] = b"\x7fELF\x02\x02\x01\x66" + b"\x00" * 8
    struct.pack_into(">HH", out, 0x10, 2, 0x15)
    struct.pack_into(">Q", out, 0x18, vaddr)
    struct.pack_into(">Q", out, 0x20, 0x40)
    struct.pack_into(">Q", out, 0x28, 0x100)
    struct.pack_into(">HHH", out, 0x34, 64, 56, 1)
    struct.pack_into(">HHH", out, 0x3A, 64, 1, 0)
    out[0x40:0x40 + 56] = (struct.pack(">II", 1, 0x5)
                           + struct.pack(">6Q", off, vaddr, vaddr, len(code), len(code), vaddr))
    out[off:off + len(code)] = code
    return bytes(out)


class StubSetTest(unittest.TestCase):
    # std r2,0x28(r1) / addis r2,r2,1 / addi r2,r2,-0xC4 / b <target>
    STUB = [0xF8410028, 0x3C420001, 0x3842FF3C, 0x48000100]
    FUNCTION = [0x38600000, 0x4E800020]      # li r3,0 / blr

    IMPORT = [0x39800000, 0x658C0085, 0x818C6C70, 0xF8410028,
              0x800C0000, 0x804C0004, 0x7C0903A6, 0x4E800420]

    def test_the_stubs_before_and_between_the_functions(self):
        words = self.STUB + self.FUNCTION + self.STUB + self.STUB + self.FUNCTION + self.IMPORT
        elf = vb.PpuElf(segment_elf(struct.pack(">%dI" % len(words), *words)), "synthetic")
        # the table before the first function, then a group the linker put
        # between two functions, then a library import stub
        self.assertEqual(vb.stub_set(elf, 0x10010),
                         frozenset({0x10000, 0x10018, 0x10028, 0x10040}))

    def test_a_first_function_outside_every_segment(self):
        elf = vb.PpuElf(segment_elf(struct.pack(">4I", *self.STUB)), "synthetic")
        with self.assertRaises(vb.ElfError):
            vb.stub_set(elf, 0x90000)


def linked_elf(code: bytes, address: int, name: bytes = b".text") -> bytes:
    """A minimal big-endian ELF64 with one section, .text by default, at
    `address`."""
    shstrtab = b"\x00" + name + b"\x00.shstrtab\x00"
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
    struct.pack_into(">IIQQQQIIQQ", out, shoff + 128, len(name) + 2, 3, 0, 0, shstr_off, len(shstrtab),
                     0, 0, 1, 0)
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


def whole_source(data=" * Data     : `.opd`, at 0x0087E108 (disc)\n", slot=" * Slot     : 0x008AA088 (disc)\n",
                 extra="", package=False, base=" * TOC      : 0x008AFE5C (disc)\n"):
    """A C file that gives its data, claims two functions and leaves one."""
    return ("/*\n * Symbol   : `first`\n * Address  : 0x00677818\n"
            " * Extent   : 0x00677818 .. 0x00677820 (8 bytes, 2 instructions)\n"
            + (" * Package  : NPUA80965 v01.00, at 0x00691190 .. 0x00691198\n" if package else "")
            + " * Symbol   : `second`\n * Address  : 0x00677828\n"
            " * Extent   : 0x00677828 .. 0x00677830 (8 bytes, 2 instructions)\n"
            " * Placed   : `third`, at 0x00677820 (disc)\n" + base + slot + data + extra
            + " * Flags    : -O3 -ffunction-sections\n */\nint first(void) { return 1; }\n")


# what the compiler writes for the strings of a file and a table of them
WHOLE_ASM = """\t.section\t".toc","aw"
\t.section\t".text"
\t.section\t.rodata.str1.8,"aMS",@progbits,1
\t.align 3
.LC0:
\t.string\t"a closed file"
\t.zero\t2
.LC1:
\t.string\t"file"
\t.section\t".data.rel.ro.local","aw"
table.1:
\t.long\t.LC1
\t.section\t.rodata
flags.2:
.L5:
\t.long\t1
\t.section\t".toc","aw"
.LC2:
\t.tc32 .LC0[TC],.LC0
"""


class WholeFileTest(unittest.TestCase):
    """A file given with its data: every section of it at its address."""

    def test_the_data_and_the_functions_left_unclaimed(self):
        first, second = vb.parse_claims("x.c", whole_source(
            " * Data     : `.opd`, at 0x0087E108 (disc)\n"
            " * Data     : `.data.rel.ro.local`, at 0x00840E48 (disc), 200 bytes\n"))
        self.assertEqual(first.data, {".opd": 0x87E108, ".data.rel.ro.local": 0x840E48})
        self.assertEqual(first.placed, {"third": 0x677820})
        self.assertEqual((second.symbol, second.slot), ("second", {"disc": 0x8AA088}))

    def test_a_file_without_an_entry_gives_its_base_alone(self):
        claim = vb.parse_claims("x.c", whole_source(slot=""))[0]
        self.assertEqual((claim.toc, claim.slot), ({"disc": 0x8AFE5C}, {}))

    def test_what_a_whole_file_does_not_take(self):
        opd = " * Data     : `.opd`, at 0x0087E108 (disc)\n"
        for text in (whole_source(opd + opd),
                     whole_source(opd.replace(".opd", ".text")),
                     whole_source(""),                         # a function placed, no data
                     whole_source(base=""),
                     whole_source(slot=" * Slots    : 0x008AA088, 0x008AA090 (disc)\n"),
                     whole_source(slot=" * Slot     : 0x009AA088 (disc)\n"),
                     whole_source(extra=" * Strings  : 0x1002B400 (disc)\n"),
                     whole_source(extra=" * Placed   : `third`, at 0x00677900 (disc)\n"),
                     whole_source(extra=" * Placed   : `first`, at 0x00677900 (disc)\n"),
                     toc_source(glob=" * Data     : `.opd`, at 0x0087E108 (disc)")):
            with self.subTest(text=text), self.assertRaises(vb.ClaimError):
                vb.parse_claims("x.c", text)

    def test_each_section_and_function_has_its_place(self):
        lines = vb.linker_script(0x677818, {}, 0x8AFE5C, 0x8AA088,
                                 [("first", 0x677818, 8), ("second", 0x677828, 8)], None, pieces=[None],
                                 data={".opd": 0x87E108, ".rodata": 0x1002B510},
                                 placed={"third": 0x677820}).split("\n")
        self.assertIn("  .opd 0x87E108 : { *(.opd) }", lines)
        self.assertIn("  .rodata 0x1002B510 : { *(.rodata) }", lines)
        at = [lines.index("  .text.%s 0x%X : { *(.text.%s) }" % (name, address, name))
              for name, address in (("first", 0x677818), ("third", 0x677820), ("second", 0x677828))]
        self.assertEqual(at, list(range(at[0], at[0] + 3)))
        self.assertEqual(lines[at[2] + 1], "  .text ALIGN(16) : { *(.text*) }")

    def test_the_other_build_links_the_claimed_functions_alone(self):
        script = vb.linker_script(0x691190, {}, None, None, [("first", 0x691190, 8)], alone=True)
        self.assertIn("/DISCARD/", script)
        self.assertNotIn("  .text 0x", script)

    def test_a_function_that_reads_the_toc_is_seen(self):
        self.assertTrue(vb.reads_toc(struct.pack(">2I", 0x80629AA8, 0x4E800020)))   # lwz r3,x(r2)
        self.assertFalse(vb.reads_toc(struct.pack(">2I", 0xE8410028, 0x4E800020)))  # ld r2,40(r1)

    def test_only_the_strings_leave_their_section(self):
        asm, pieces = vb.split_strings(WHOLE_ASM)
        self.assertEqual(pieces, 2)
        self.assertEqual(asm.count('.section\t".rodata.l'), 2)
        self.assertEqual([line for line in asm.split("\n") if '".rodata.l' not in line],
                         WHOLE_ASM.split("\n"))

    def linked(self, table):
        text = b"a closed file\0\0\0", b"file\0\0\0\0"
        return sections_elf([(b".toc", 0x8AA088, struct.pack(">I", 0x8BFE60)),
                             (b".data.rel.ro.local", 0x840E48, struct.pack(">2I", table, 7)),
                             (b".rodata.l0", 0x8BFE60, text[0]), (b".rodata.l1", 0x8BFE70, text[1])])

    def test_a_string_goes_where_the_word_that_holds_it_says(self):
        retail = Memory((0x8AA088, struct.pack(">I", 0x10048998)),
                        (0x840E48, struct.pack(">2I", 0x100489B0, 7)))
        holders = [".toc", ".data.rel.ro.local"]
        self.assertEqual(vb.place_strings(self.linked(0x8BFE70), holders, 2, retail),
                         ([0x10048998, 0x100489B0], ""))
        # the same string through two words, at two addresses
        self.assertIn("two addresses", vb.place_strings(self.linked(0x8BFE60), holders, 2, retail)[1])
        # a string no word holds
        self.assertIn("no word", vb.place_strings(self.linked(0), holders, 2, retail)[1])

    def test_a_string_kept_as_the_end_of_another(self):
        self.assertEqual(vb.shared_ends([0x100, 0x108, 0x200], [16, 8, 8]), {1: (0, 8)})
        self.assertEqual(vb.shared_ends([0x100, 0x110], [16, 8]), {})
        # the end of an end: both stand in the longest
        self.assertEqual(vb.shared_ends([0x110, 0x108, 0x100], [8, 16, 24]), {0: (2, 16), 1: (2, 8)})
        asm = vb.join_ends(vb.split_strings(WHOLE_ASM)[0], {1: (0, 8)}).split("\n")
        self.assertIn("\t.set\t.LC1,.LC0+8", asm)
        self.assertNotIn(".LC1:", asm)
        self.assertNotIn('\t.string\t"file"', asm)
        for line in ("\t.long\t.LC1", "table.1:", "\t.tc32 .LC0[TC],.LC0", '\t.string\t"a closed file"'):
            self.assertIn(line, asm)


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
