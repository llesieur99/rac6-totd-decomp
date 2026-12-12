"""Tests for tools/progress.py, on synthetic claims and documents."""

import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "tools"))

import progress  # noqa: E402
import verify_bodies as vb  # noqa: E402


def claim(name, size, package=None, callees=None, toc=None, disc=0x1000):
    c = vb.Claim(name, disc, size, ["-O2"], package)
    c.callees = callees or {}
    if toc:
        c.toc, c.slot = {"disc": toc}, {"disc": toc - 0x100}
    return c


class CountTest(unittest.TestCase):
    def test_the_builds_are_counted_apart(self):
        numbers = progress.counts([claim("a.c", 8, package=0x2000), claim("b.c", 12)])
        self.assertEqual(numbers, {"disc_bodies": 2, "disc_bytes": 20,
                                   "package_bodies": 1, "package_bytes": 8})

    def test_a_range_has_one_owner(self):
        # the same address in two files, and an extent inside another's
        items = [claim("a.c", 8, disc=0x1000), claim("unit_1000.c", 16, disc=0x1000),
                 claim("c.c", 4, disc=0x1008), claim("d.c", 4, disc=0x1010)]
        self.assertEqual(progress.overlaps(items),
                         ["unit_1000.c: 0x1000 is inside the extent a.c claims",
                          "c.c: 0x1008 is inside the extent unit_1000.c claims"])
        self.assertEqual(progress.overlaps(items[2:]), [])

    def test_the_report_covers_the_catalogue(self):
        # the catalogue starts at 0x1000, 0x1010 and 0x1030; the text ends at
        # 0x1040.  a.c is accepted at 0x1010 (8 bytes, then padding), b.c at
        # 0x1034, inside the span of 0x1030, which the catalogue misses.
        items = [claim("a.c", 8, package=0x2000, disc=0x1010), claim("b.c", 4, disc=0x1034)]
        report = progress.report(items, [0x1000, 0x1010, 0x1030], 0x1040, {0x1000: "sub_F00"})
        self.assertEqual(report["version"], 2)
        m = report["measures"]
        self.assertEqual(len(m), 16)
        self.assertEqual((m["total_code"], m["matched_code"]), ("32", "12"))
        self.assertEqual((m["total_functions"], m["matched_functions"]), (4, 2))
        self.assertEqual(m["matched_code_percent"], 37.5)
        self.assertEqual(m["matched_functions_percent"], 50.0)
        self.assertEqual((m["complete_units"], m["complete_code"]), (0, "0"))
        names = [u["name"] for u in report["units"]]
        self.assertEqual(names, ["text/0000xxxx/a", "text/0000xxxx/b", "text/0000xxxx/unclaimed"])
        unclaimed = report["units"][2]["functions"]
        self.assertEqual([(f["name"], f["size"]) for f in unclaimed], [("sub_F00", "16"), ("sub_1030", "4")])
        self.assertEqual(report["units"][0]["metadata"]["source_path"], "src/text/a.c")
        self.assertFalse(any(u["metadata"]["complete"] for u in report["units"]))

    def test_the_tree_report_holds_every_accepted_body(self):
        items, _kinds, _problems = progress.claims()
        report = progress.report(items, progress.catalogue("disc"), progress.text_end(),
                                 progress.disc_aliases())
        self.assertEqual(report["measures"]["matched_functions"], len(items))
        self.assertEqual(int(report["measures"]["matched_code"]), sum(c.size for c in items))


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
