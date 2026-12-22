"""Tests for tools/compiler/build.py, without git, Docker or the sources.

What is tested is the recipe itself: the commit it pins, how it fetches
(without converting the line endings), how it checks the sources, what it
mounts in the container and how it reads the compiler's version.
"""

import hashlib
import os
import tempfile
import unittest
from unittest import mock

import importlib.util

# Loaded under its own name: "build" is also the name of a common package.
_PATH = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                     "tools", "compiler", "build.py")
_SPEC = importlib.util.spec_from_file_location("rac6_compiler_build", _PATH)
build = importlib.util.module_from_spec(_SPEC)
_SPEC.loader.exec_module(build)


def write(root, name, data):
    path = os.path.join(root, *name.split("/"))
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as handle:
        handle.write(data)


class PinTest(unittest.TestCase):
    def test_the_commit_is_a_full_hash(self):
        self.assertRegex(build.PINNED["commit"], r"^[0-9a-f]{40}$")

    def test_every_pinned_file_has_a_sha256(self):
        for name, digest in build.SOURCE_HASHES.items():
            self.assertRegex(digest, r"^[0-9a-f]{64}$", name)

    def test_the_version_file_is_pinned(self):
        self.assertIn("gcc/gcc/version.c", build.SOURCE_HASHES)


    def test_the_second_compiler_is_pinned_the_same_way(self):
        self.assertRegex(build.PINNED_402["commit"], r"^[0-9a-f]{40}$")
        self.assertNotEqual(build.PINNED_402["commit"], build.PINNED["commit"])
        self.assertEqual(set(build.SOURCE_HASHES_402), set(build.SOURCE_HASHES))
        for name, digest in build.SOURCE_HASHES_402.items():
            self.assertRegex(digest, r"^[0-9a-f]{64}$", name)
            # its assembler and its linker are the first one's
            self.assertEqual(digest == build.SOURCE_HASHES[name], name.startswith("binutils/"))


class FetchTest(unittest.TestCase):
    def test_the_line_endings_are_kept_before_the_checkout(self):
        commands = build.fetch_commands("src")
        config = [i for i, c in enumerate(commands) if "core.autocrlf" in c]
        checkout = [i for i, c in enumerate(commands) if "checkout" in c]
        self.assertEqual(len(config), 1)
        self.assertIn("false", commands[config[0]])
        self.assertLess(config[0], checkout[0])

    def test_the_commit_is_fetched_not_the_branch(self):
        fetch = [c for c in build.fetch_commands("src") if "fetch" in c][0]
        self.assertIn(build.PINNED["commit"], fetch)
        self.assertNotIn(build.PINNED["branch"], fetch)


    def test_the_commit_of_the_second_compiler(self):
        fetch = [c for c in build.fetch_commands("src", build.PINNED_402) if "fetch" in c][0]
        self.assertIn(build.PINNED_402["commit"], fetch)


class CheckSourcesTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = self.temp.name
        self.files = {"a/one.c": b"int one;\n", "b/two.sh": b"#!/bin/sh\n"}
        self.hashes = {name: hashlib.sha256(data).hexdigest() for name, data in self.files.items()}
        patcher = mock.patch.object(build, "SOURCE_HASHES", self.hashes)
        patcher.start()
        self.addCleanup(patcher.stop)

    def tearDown(self):
        self.temp.cleanup()

    def test_the_pinned_files_pass(self):
        for name, data in self.files.items():
            write(self.root, name, data)
        self.assertEqual(build.check_sources(self.root), [])

    def test_a_missing_file_is_reported(self):
        write(self.root, "a/one.c", self.files["a/one.c"])
        self.assertEqual(build.check_sources(self.root), ["b/two.sh: missing"])

    def test_carriage_returns_are_named_as_such(self):
        write(self.root, "a/one.c", b"int one;\r\n")
        write(self.root, "b/two.sh", self.files["b/two.sh"])
        problems = build.check_sources(self.root)
        self.assertEqual(len(problems), 1)
        self.assertIn("carriage returns", problems[0])

    def test_another_content_is_reported_with_both_hashes(self):
        write(self.root, "a/one.c", b"int two;\n")
        write(self.root, "b/two.sh", self.files["b/two.sh"])
        problems = build.check_sources(self.root)
        self.assertEqual(len(problems), 1)
        self.assertIn(self.hashes["a/one.c"], problems[0])


class DockerTest(unittest.TestCase):
    def test_the_sources_are_mounted_read_only(self):
        command = build.docker_run_command("image", "src", "out")
        mounts = [command[i + 1] for i, word in enumerate(command) if word == "-v"]
        self.assertTrue(any(m.endswith(":/src:ro") for m in mounts))
        self.assertTrue(any(m.endswith(":/usr/local/cell") for m in mounts))
        self.assertEqual(command[-2:], ["sh", "/build-ppu.sh"])

    def test_the_patches_are_mounted_in_order(self):
        command = build.docker_run_command("image", "src", "out", ["b.diff", "a.diff"])
        mounts = [command[i + 1] for i, word in enumerate(command) if word == "-v"]
        patches = [m for m in mounts if ":/patches/" in m]
        self.assertEqual(len(patches), 2)
        self.assertTrue(patches[0].endswith(":/patches/00-b.diff:ro"))
        self.assertTrue(patches[1].endswith(":/patches/01-a.diff:ro"))
        self.assertFalse(any(":/patches/" in m for m in
                             build.docker_run_command("image", "src", "out")))

    def test_the_second_compiler_takes_the_first_ones_assembler(self):
        command = build.docker_run_command("image", "src", "out", base="cell")
        self.assertTrue(any(w.endswith(":/base:ro") for w in command))
        self.assertFalse(any(w.endswith(":/base:ro")
                             for w in build.docker_run_command("image", "src", "out")))

    def test_the_published_patch_has_unix_line_endings(self):
        folder = os.path.join(build.HERE, "patches")
        for name in os.listdir(folder):
            if name.endswith(".diff"):
                with open(os.path.join(folder, name), "rb") as handle:
                    self.assertNotIn(b"\r", handle.read(), name)

    def test_a_patch_that_is_not_a_diff_is_refused(self):
        with mock.patch("sys.stderr"):
            self.assertEqual(build.main(["--patch", "nothing.txt", "--check-only"]), 2)

    def test_the_recipe_is_built_from_its_own_directory(self):
        command = build.docker_build_command("image")
        self.assertEqual(command[-1], build.HERE)
        self.assertTrue(os.path.isfile(os.path.join(build.HERE, "Dockerfile")))
        self.assertTrue(os.path.isfile(os.path.join(build.HERE, "build-ppu.sh")))
        self.assertTrue(os.path.isfile(os.path.join(build.HERE, "setup.sh")))


class ScriptTest(unittest.TestCase):
    def test_the_shell_scripts_have_unix_line_endings(self):
        for name in ("build-ppu.sh", "setup.sh"):
            with open(os.path.join(build.HERE, name), "rb") as handle:
                self.assertNotIn(b"\r", handle.read(), name)


class StampTest(unittest.TestCase):
    def test_the_expected_compiler(self):
        self.assertTrue(build.stamp_ok(
            "ppu-lv2-gcc (GCC) 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $)\n"
            "Copyright (C) 2006 Free Software Foundation, Inc.\n"))

    def test_another_revision(self):
        self.assertFalse(build.stamp_ok("ppu-lv2-gcc (GCC) 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1826 $)"))

    def test_the_second_compiler(self):
        said = "ppu-lv2-gcc (GCC) 4.0.2 (CELL 4.1.28, $Rev: 1757 $)\n"
        self.assertTrue(build.stamp_ok(said, build.STAMP_402))
        self.assertFalse(build.stamp_ok(said))

    def test_nothing(self):
        self.assertFalse(build.stamp_ok(""))


class MainTest(unittest.TestCase):
    def test_check_only_without_sources_is_a_usage_error(self):
        with tempfile.TemporaryDirectory() as root:
            with mock.patch("sys.stderr"):
                self.assertEqual(build.main(["--check-only", "--source", root]), 2)

    def test_the_second_compiler_needs_the_first(self):
        with tempfile.TemporaryDirectory() as root, mock.patch("sys.stderr"), \
                mock.patch.object(build, "run") as run:
            self.assertEqual(build.main(["--compiler", "4.0.2", "--source", root,
                                         "--base", os.path.join(root, "none")]), 2)
            run.assert_not_called()


if __name__ == "__main__":
    unittest.main()
