#!/usr/bin/env python3
"""The project's progress: what the accepted sources claim, counted.

Every number is derived from the repository - the headers of src/text and
the published catalogue - so the tool needs neither the game nor the
compiler, and runs in CI.  It writes a report in objdiff's report format
(version 2), the format of decomp.dev and of the sibling projects:

    python tools/progress.py [--report build/progress/report.json]
    python tools/progress.py --check

The project publishes **counts, not percentages**: no percentage is
published until the complete-program gate passes (docs/EVIDENCE.md).  The
report therefore carries the counts of objdiff's measures - functions and
bytes, matched and in total - and leaves its percentage fields out.  A
count never mixes scopes: the disc's bodies, the package's bodies and
their bytes are separate numbers.

With --check, the tool checks the places that state the counts against the
tree: the headline of README.md, the summary of docs/STATE.md and of
src/README.md, and the table of src/README.md, which must list every file
of src/text once.  A lot that adds bodies without updating them fails.

Exit status: 0, 1 when --check finds a stale statement, 2 on a usage error.
"""

from __future__ import annotations

import argparse
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import verify_bodies as vb  # noqa: E402

ROOT = vb.ROOT
REPORT = os.path.join(ROOT, "build", "progress", "report.json")
TARGET = os.path.join(ROOT, "config", "target.json")
SOURCE_LINE = re.compile(r"^\s*\*\s*Source\s*:", re.M)

# Where the counts are stated, and how to read them there.  Each pattern
# captures the disc's count, and the package's where it is stated.
STATEMENTS = (
    ("README.md", re.compile(r"\| Byte-exact bodies \| \*\*([\d,]+)\*\* on the disc; ([\d,]+) of them")),
    ("docs/STATE.md", re.compile(r"\*\*([\d,]+) byte-exact bodies\*\* on the disc, ([\d,]+) of them")),
    ("src/README.md", re.compile(r"\*\*([\d,]+) byte-exact bodies on the disc, the target; ([\d,]+) of them")),
)
TABLE_ROW = re.compile(r"^\| \[`text/([^`]+)`\]", re.M)


def claims(src: str = vb.SRC) -> tuple[list[vb.Claim], dict[str, set[str]], list[str]]:
    """The claims of src/text, the kinds of each file, and the problems."""
    out, kinds, problems = [], {}, []
    for name in sorted(n for n in os.listdir(src) if n.endswith(".c")):
        with open(os.path.join(src, name), encoding="utf-8") as handle:
            text = handle.read()
        try:
            claim = vb.parse_claim(name, text)
        except vb.ClaimError as exc:
            problems.append("%s: %s" % (name, exc))
            continue
        out.append(claim)
        kind = {"calls"} if any(not alias.startswith("g_") for alias in claim.callees) else {"leaf"}
        if claim.toc:
            kind.add("toc")
        if SOURCE_LINE.search(text.partition("*/")[0]):
            kind.add("sibling")
        kinds[name] = kind
    return out, kinds, problems


def catalogue_size(build: str) -> int:
    with open(vb.CATALOGUES[build], encoding="utf-8") as handle:
        return sum(1 for line in handle if line.startswith("0x"))


def text_bytes() -> int | None:
    """The disc's text segment, from config/target.json."""
    try:
        with open(TARGET, encoding="utf-8") as handle:
            target = json.load(handle)
    except (OSError, ValueError):
        return None
    for segment in target.get("segments", []):
        if segment.get("role") == "text":
            return int(segment["filesz"], 16)
    return None


def counts(items: list[vb.Claim]) -> dict:
    disc = [c for c in items]
    package = [c for c in items if c.package is not None]
    return {
        "disc_bodies": len(disc), "disc_bytes": sum(c.size for c in disc),
        "package_bodies": len(package), "package_bytes": sum(c.size for c in package),
    }


def measures(items: list[vb.Claim], total_functions: int | None = None,
             total_code: int | None = None) -> dict:
    """objdiff's measures, counts only.  64-bit counts are strings in the
    format's JSON."""
    out = {"matched_functions": len(items), "matched_code": str(sum(c.size for c in items))}
    if total_functions is not None:
        out["total_functions"] = total_functions
    if total_code is not None:
        out["total_code"] = str(total_code)
    return out


def report(items: list[vb.Claim], kinds: dict[str, set[str]]) -> dict:
    total_functions, total_code = catalogue_size("disc"), text_bytes()
    units = []
    for claim in sorted(items, key=lambda c: c.disc):
        stem = os.path.splitext(claim.file)[0]
        units.append({
            "name": stem,
            "measures": measures([claim]),
            "functions": [{"name": stem, "size": str(claim.size),
                           "metadata": {"virtual_address": str(claim.disc)}}],
            "metadata": {"progress_categories": sorted(kinds[claim.file] | {"disc"}
                                                       | ({"package"} if claim.package is not None else set()))},
        })
    categories = []
    for cid, name in (("disc", "The disc (the target)"), ("package", "Also matched in the package"),
                      ("leaf", "Leaves"), ("calls", "With calls"), ("toc", "Reading the TOC"),
                      ("sibling", "From the sibling project's sources")):
        members = [c for c in items if cid == "disc" or (cid == "package" and c.package is not None)
                   or cid in kinds[c.file]]
        categories.append({"id": cid, "name": name, "measures": measures(members)})
    return {"version": 2, "measures": measures(items, total_functions, total_code),
            "units": units, "categories": categories}


def check(numbers: dict, files: list[str], root: str = ROOT) -> list[str]:
    """The statements of the counts that do not agree with the tree."""
    problems = []
    for path, pattern in STATEMENTS:
        try:
            with open(os.path.join(root, *path.split("/")), encoding="utf-8") as handle:
                text = handle.read()
        except OSError:
            problems.append("%s: missing" % path)
            continue
        found = pattern.findall(text)
        if not found:
            problems.append("%s: the count is not stated in the expected form" % path)
        for disc, package in found:
            if (int(disc.replace(",", "")), int(package.replace(",", ""))) != (
                    numbers["disc_bodies"], numbers["package_bodies"]):
                problems.append("%s: says %s on the disc and %s in the package; the tree has %d and %d"
                                % (path, disc, package, numbers["disc_bodies"], numbers["package_bodies"]))
    with open(os.path.join(root, "src", "README.md"), encoding="utf-8") as handle:
        rows = TABLE_ROW.findall(handle.read())
    listed = set(rows)
    for name in sorted(set(files) - listed):
        problems.append("src/README.md: no row for text/%s" % name)
    for name in sorted(listed - set(files)):
        problems.append("src/README.md: a row for text/%s, which is not in src/text" % name)
    for name in sorted({r for r in rows if rows.count(r) > 1}):
        problems.append("src/README.md: text/%s is listed more than once" % name)
    return problems


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--report", default=REPORT, help="where the report is written (default: %(default)s)")
    parser.add_argument("--check", action="store_true",
                        help="check the counts stated in the documents; write no report")
    args = parser.parse_args(argv)

    items, kinds, problems = claims()
    numbers = counts(items)
    print("disc: %d bodies, %d bytes   package: %d bodies, %d bytes"
          % (numbers["disc_bodies"], numbers["disc_bytes"], numbers["package_bodies"], numbers["package_bytes"]))
    for cid in ("leaf", "calls", "toc", "sibling"):
        print("  %-8s %d" % (cid, sum(1 for k in kinds.values() if cid in k)))
    for problem in problems:
        print("claim: %s" % problem)
    if args.check:
        stale = check(numbers, [c.file for c in items] + [p.split(":", 1)[0] for p in problems])
        for problem in stale:
            print("stale: %s" % problem)
        return 1 if stale or problems else 0
    os.makedirs(os.path.dirname(os.path.abspath(args.report)), exist_ok=True)
    with open(args.report, "w", encoding="utf-8", newline="\n") as handle:
        json.dump(report(items, kinds), handle, indent=1)
        handle.write("\n")
    print("wrote %s" % os.path.relpath(args.report, ROOT).replace(os.sep, "/"))
    return 1 if problems else 0


if __name__ == "__main__":
    raise SystemExit(main())
