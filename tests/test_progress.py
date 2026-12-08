"""Tests for tools/progress.py, on synthetic claims and documents."""

import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import progress  # noqa: E402
import verify_bodies as vb  # noqa: E402


def claim(name, size, package=None, callees=None, toc=None):
    c = vb.Claim(name, 0x1000, size, ["-O2"], package)
    c.callees = callees or {}
    if toc:
        c.toc, c.slot = {"disc": toc}, {"disc": toc - 0x100}
    return c


class CountTest(unittest.TestCase):
    def test_the_builds_are_counted_apart(self):
        numbers = progress.counts([claim("a.c", 8, package=0x2000), claim("b.c", 12)])
        self.assertEqual(numbers, {"disc_bodies": 2, "disc_bytes": 20,
                                   "package_bodies": 1, "package_bytes": 8})

    def test_the_report_has_no_percentage(self):
        items = [claim("a.c", 8, package=0x2000), claim("b.c", 12, toc=0x88FF38)]
        kinds = {"a.c": {"leaf"}, "b.c": {"leaf", "toc"}}
        report = progress.report(items, kinds)
        self.assertEqual(report["version"], 2)
        text = repr(report)
        self.assertNotIn("percent", text)
        self.assertEqual(report["measures"]["matched_functions"], 2)
        self.assertEqual(report["measures"]["matched_code"], "20")
        toc = next(c for c in report["categories"] if c["id"] == "toc")
        self.assertEqual(toc["measures"], {"matched_functions": 1, "matched_code": "12"})
        package = next(c for c in report["categories"] if c["id"] == "package")
        self.assertEqual(package["measures"]["matched_functions"], 1)


class CheckTest(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.root = self.temp.name
        os.makedirs(os.path.join(self.root, "docs"))
        os.makedirs(os.path.join(self.root, "src"))
        self.numbers = {"disc_bodies": 2, "disc_bytes": 20, "package_bodies": 1, "package_bytes": 8}

    def tearDown(self):
        self.temp.cleanup()

    def write(self, disc="2", package="1", rows=("a.c", "b.c")):
        files = {
            "README.md": "| Byte-exact bodies | **%s** on the disc; %s of them matched |\n" % (disc, package),
            "docs/STATE.md": "> **%s byte-exact bodies** on the disc, %s of them\n" % (disc, package),
            "src/README.md": "".join("| [`text/%s`](text/%s) | x |\n" % (r, r) for r in rows)
            + "**%s byte-exact bodies on the disc, the target; %s of them\n" % (disc, package),
        }
        for path, text in files.items():
            with open(os.path.join(self.root, *path.split("/")), "w", encoding="utf-8") as handle:
                handle.write(text)

    def test_agreeing_documents(self):
        self.write()
        self.assertEqual(progress.check(self.numbers, ["a.c", "b.c"], self.root), [])

    def test_a_stale_count(self):
        self.write(disc="1")
        problems = progress.check(self.numbers, ["a.c", "b.c"], self.root)
        self.assertEqual(len(problems), 3)
        self.assertIn("says 1 on the disc", problems[0])

    def test_a_count_with_a_separator(self):
        self.write(disc="2", package="1")
        numbers = dict(self.numbers, disc_bodies=2)
        self.assertEqual(progress.check(numbers, ["a.c", "b.c"], self.root), [])

    def test_the_table_lists_every_file_once(self):
        self.write(rows=("a.c", "a.c", "c.c"))
        problems = progress.check(self.numbers, ["a.c", "b.c"], self.root)
        self.assertIn("src/README.md: no row for text/b.c", problems)
        self.assertIn("src/README.md: a row for text/c.c, which is not in src/text", problems)
        self.assertIn("src/README.md: text/a.c is listed more than once", problems)


class TreeTest(unittest.TestCase):
    def test_the_repository_claims_parse(self):
        items, kinds, problems = progress.claims()
        self.assertEqual(problems, [])
        self.assertEqual(set(kinds), {c.file for c in items})


if __name__ == "__main__":
    unittest.main()
