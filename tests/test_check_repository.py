"""Tests for the repository guard's listing detector.

The public text may name an instruction - the measurements are built on
them - but it may not carry a listing of the retail code.
"""

import os
import sys
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import check_repository  # noqa: E402


class ListingTest(unittest.TestCase):
    def test_a_listing_is_detected(self):
        listing = [
            "0x10210:  stdu   r1, -0x70(r1)",
            "0x10214:  mflr   r0",
            "0x10218:  std    r0, 0x80(r1)",
        ]
        for line in listing:
            self.assertTrue(check_repository.LISTING.match(line), line)

    def test_a_listing_without_the_colon(self):
        self.assertTrue(check_repository.LISTING.match("0x6F0250  stdu   r1, -0xa0(r1)"))
        self.assertTrue(check_repository.LISTING.match("0x00010200  bl     0x10638"))

    def test_prose_is_not_a_listing(self):
        # one instruction named in a sentence is a measurement
        self.assertIsNone(check_repository.LISTING.match(
            "the delay slot holds `ld r2, 0x28(r1)` in 22,707 calls"))
        self.assertIsNone(check_repository.LISTING.match(
            "| `ld r2,0x28(r1)` | **22,707** | 28,690 |"))
        self.assertIsNone(check_repository.LISTING.match(
            "the function at 0x6F0250 is 80 bytes long"))
        self.assertIsNone(check_repository.LISTING.match(
            "the compiler leaves a nop there"))

    def test_a_table_of_addresses_is_not_a_listing(self):
        self.assertIsNone(check_repository.LISTING.match("| `0x10210` | 44 | -O1 |"))
        self.assertIsNone(check_repository.LISTING.match(
            "the stub at 0x10200 is four instructions long"))

    def test_the_shape_of_a_stub_is_a_listing(self):
        # the stub of the target, which is exactly the kind of line the
        # guard has to catch
        self.assertTrue(check_repository.LISTING.match("  0x00010200  std    r2, 0x28(r1)"))
        self.assertTrue(check_repository.LISTING.match("  0x00010204  addis  r2, r2, 2"))


class PersonalPathTest(unittest.TestCase):
    # The examples are put together at run time, so that this file holds
    # no path of its own for the guard to find.
    DRIVE = "X" + ":"
    SEP = chr(92)

    def test_a_drive_path_is_personal(self):
        for line in ("python try.py " + self.SEP.join([self.DRIVE, "games", "disc", "EBOOT.elf"]),
                     'ELF = r"' + self.SEP.join([self.DRIVE, "Users", "someone", "EBOOT.elf"]) + '"',
                     "--cell " + self.DRIVE + "/toolchain/out",
                     "(see " + self.DRIVE + "/dumps/game)"):
            self.assertTrue(check_repository.PERSONAL_PATH.search(line), line)

    def test_a_home_directory_is_personal(self):
        for home in ("Users", "home"):
            line = "cd /" + home + "/someone/projects"
            self.assertTrue(check_repository.PERSONAL_PATH.search(line), line)

    def test_a_source_file_of_the_games_build_is_not(self):
        path = self.DRIVE.lower() + "/rcf/code/devel/a_file.cpp"
        call = '    sub_1000(2, "%s", 0x44, "allocate");'
        body, other = "src/text/sub_2000.c", "docs/STATE.md"
        self.assertIsNone(check_repository.personal_path(call % path, body))
        # in a body only, in a string only, and that root only
        self.assertTrue(check_repository.personal_path(call % path, other))
        self.assertTrue(check_repository.personal_path(" * see " + path, body))
        for line in (path.replace("rcf", "work"), path.replace(self.DRIVE.lower(), "c" + ":"),
                     path + " " + self.DRIVE + "/games"):
            self.assertTrue(check_repository.personal_path(call % line, body), line)

    def test_relative_paths_and_addresses_are_not(self):
        for line in ("python tools/compare_body.py --elf work/disc/EBOOT.elf",
                     "see https://github.com/ps3dev/ps3toolchain",
                     '"-v", "%s:/src:ro" % os.path.abspath(path)',
                     "the stub at 0x10200: four instructions",
                     "a ratio of 3:2, and a time of 12:30",
                     "mounted in the image at /usr/local/cell"):
            self.assertIsNone(check_repository.PERSONAL_PATH.search(line), line)


if __name__ == "__main__":
    unittest.main()


class WorkHistoryTest(unittest.TestCase):
    """The public text describes the result, not the history of the work."""

    def test_a_batch_of_the_work_is_refused(self):
        for line in ("**The tenth wave** (2026-12-08) took 339 functions",
                     "so are 191 of the fifth wave",
                     "Waves of bodies",
                     "the package is not run for this lot",
                     "Work only in work/lots/<lot>/"):
            self.assertTrue(check_repository.WORK_HISTORY.search(line), line)

    def test_a_quantity_is_not_a_batch(self):
        for line in ("the working copy needs a lot of space",
                     "lots of functions call a stub",
                     "a lot",
                     "the waveform of the sound",
                     "the slot moved by one entry",
                     "the TOC's lowest address"):
            self.assertIsNone(check_repository.WORK_HISTORY.search(line), line)
