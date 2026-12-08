"""Tests for tools/check_target.py, on synthetic metadata only."""
from __future__ import annotations

import copy
import json
import os
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "tools"))

import check_target  # noqa: E402

DIGEST = "0" * 64


def program(exe_size: int, elf_size: int) -> dict:
    return {
        "executable": {"size": exe_size, "sha256": DIGEST},
        "ppu_elf": {"size": elf_size, "sha256": DIGEST},
        "segments": [{"index": 0, "vaddr": "0x10000", "filesz": "0x100", "role": "text"}],
    }


def disc_target() -> dict:
    target = {
        "game": "a game", "platform": "PlayStation 3", "title_id": "BCUS00000",
        "build": "disc", "content_id": None, "matching_compiler": None,
        "package": {"size": 100, "file_entries": 3, "files": 2, "directories": 1,
                    "content_id": "UP0000-NPUA00000_00-EXAMPLE000000000"},
    }
    target.update(program(1000, 900))
    target["package"].update(program(1100, 1000))
    target["package"]["executable"]["content_id"] = "UP0000-NPUA00000_00-EXAMPLE000000000"
    return target


class CheckTargetTest(unittest.TestCase):
    def run_check(self, target: dict) -> list[str]:
        with tempfile.TemporaryDirectory() as folder:
            path = os.path.join(folder, "target.json")
            with open(path, "w", encoding="utf-8") as handle:
                json.dump(target, handle)
            return check_target.check(path)

    def test_the_disc_target_with_its_second_build_is_clean(self):
        self.assertEqual(self.run_check(disc_target()), [])

    def test_the_build_must_be_named(self):
        target = disc_target()
        target["build"] = "cartridge"
        self.assertIn("the target's build is neither 'disc' nor 'package'", self.run_check(target))

    def test_the_target_elf_cannot_outgrow_its_executable(self):
        target = disc_target()
        target["ppu_elf"]["size"] = 2000
        self.assertIn("the target: the rebuilt ELF is larger than the executable it comes from",
                      self.run_check(target))

    def test_the_second_build_is_checked_too(self):
        target = disc_target()
        target["package"]["executable"]["sha256"] = "not a digest"
        self.assertIn("the package's build: the executable sha256 is not 64 hexadecimal characters",
                      self.run_check(target))

    def test_the_second_build_keeps_its_content_id(self):
        target = disc_target()
        target["package"]["executable"]["content_id"] = "UP0000-NPUA99999_00-ANOTHER00000000"
        self.assertIn("the package's executable content id differs from the package's",
                      self.run_check(target))

    def test_a_package_target_still_checks_its_content_id(self):
        target = copy.deepcopy(disc_target())
        target["build"] = "package"
        target["content_id"] = "UP0000-NPUA00000_00-EXAMPLE000000000"
        target["executable"]["content_id"] = "UP0000-NPUA11111_00-OTHER0000000000"
        self.assertIn("the executable's content id differs from the target's", self.run_check(target))

    def test_the_pinned_file_is_clean(self):
        self.assertEqual(check_target.check(), [])


if __name__ == "__main__":
    unittest.main()
