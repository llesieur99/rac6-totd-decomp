#!/usr/bin/env python3
"""The project's progress: what the accepted sources claim, counted.

Every number is derived from the repository - the headers of src/text and
the published catalogue - so the tool needs neither the game nor the
compiler, and runs in CI.  It writes a report in objdiff's report format
(version 2), the format of decomp.dev and of the sibling projects:

    python tools/progress.py [--report build/progress/report.json]
    python tools/progress.py --check

The report is the disc's, the target's, and covers its whole catalogue:
each accepted body is a unit of its own, named after its file, and the
functions no source claims are grouped in one unit per 64 KB of the text
segment, `text/<block>/unclaimed`, each sized from its start to the next
start.  objdiff's sixteen measures are written in full, the percentages
included; CI uploads the report as the artifact `BCUS98127_report`, which
ByteMatch (bytematch.dev) reads.  A percentage there is a share of the
catalogue that the accepted bodies cover, not a match of the program:
only the complete-program gate can say that, and it is closed
(docs/EVIDENCE.md).  So no unit is `complete`, and the complete measures
are 0.  A count never mixes scopes: the disc's bodies, the package's
bodies and their bytes are separate numbers.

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
    for name in sorted(n for n in os.listdir(src) if vb.is_source(n)):
        with open(os.path.join(src, name), encoding="utf-8") as handle:
            text = handle.read()
        try:
            file_claims = vb.parse_claims(name, text)
        except vb.ClaimError as exc:
            problems.append("%s: %s" % (name, exc))
            continue
        out += file_claims
        claim = file_claims[0]
        kind = {"calls"} if any(not alias.startswith("g_") for alias in claim.callees) else {"leaf"}
        if claim.toc:
            kind.add("toc")
        if SOURCE_LINE.search(text.partition("*/")[0]):
            kind.add("sibling")
        kinds[name] = kind
    return out, kinds, problems + overlaps(out)


def overlaps(items: list[vb.Claim]) -> list[str]:
    """A problem for each claim whose extent on the disc starts inside an
    earlier one's: a range has one owner (AGENTS.md, rule 1), and a body
    claimed twice would be counted twice."""
    out, end, owner = [], -1, None
    for start, stop, name in sorted((c.disc, c.disc + c.size, c.file) for c in items):
        if start < end:
            out.append("%s: 0x%X is inside the extent %s claims" % (name, start, owner))
        if stop > end:
            end, owner = stop, name
    return out


BLOCK = 0x10000  # the unclaimed functions are grouped by 64 KB of the text segment


def catalogue(build: str = "disc") -> list[int]:
    """The starts of the build's catalogue, in address order."""
    with open(vb.CATALOGUES[build], encoding="utf-8") as handle:
        return sorted(int(line.split("	", 1)[0], 16) for line in handle if line.startswith("0x"))


def text_end() -> int:
    """The end of the disc's text segment, from config/target.json."""
    with open(TARGET, encoding="utf-8") as handle:
        target = json.load(handle)
    for segment in target.get("segments", []):
        if segment.get("role") == "text":
            return int(segment["vaddr"], 16) + int(segment["filesz"], 16)
    raise ValueError("config/target.json: no text segment")


def disc_aliases() -> dict[int, str]:
    """The aliases config/package-to-disc.tsv gives disc addresses."""
    return {disc: alias for disc, alias, _role, _evidence in vb.read_table(vb.TABLE).values()
            if disc is not None and alias != "-"}


def counts(items: list[vb.Claim]) -> dict:
    disc = [c for c in items]
    package = [c for c in items if c.package is not None]
    return {
        "disc_bodies": len(disc), "disc_bytes": sum(c.size for c in disc),
        "package_bodies": len(package), "package_bytes": sum(c.size for c in package),
    }


def _percent(part: int, whole: int) -> float:
    return round(100.0 * part / whole, 6) if whole else 0.0


def measures(functions: list[dict], units: int = 1) -> dict:
    """objdiff's sixteen measures over a list of report functions.  A
    function is matched or not (100 or 0), so the fuzzy match is the matched
    code's share; nothing is linked from source, so nothing is complete; the
    data is not measured.  64-bit counts are strings in the format's JSON."""
    total_code = sum(int(f["size"]) for f in functions)
    matched = [f for f in functions if f["fuzzy_match_percent"] == 100.0]
    matched_code = sum(int(f["size"]) for f in matched)
    return {
        "fuzzy_match_percent": _percent(matched_code, total_code),
        "total_code": str(total_code), "matched_code": str(matched_code),
        "matched_code_percent": _percent(matched_code, total_code),
        "total_data": "0", "matched_data": "0", "matched_data_percent": 0.0,
        "total_functions": len(functions), "matched_functions": len(matched),
        "matched_functions_percent": _percent(len(matched), len(functions)),
        "complete_code": "0", "complete_code_percent": 0.0,
        "complete_data": "0", "complete_data_percent": 0.0,
        "total_units": units, "complete_units": 0,
    }


def _function(name: str, size: int, address: int, matched: bool) -> dict:
    return {"name": name, "size": str(size), "fuzzy_match_percent": 100.0 if matched else 0.0,
            "metadata": {"virtual_address": str(address)}}


def report(items: list[vb.Claim], starts: list[int], end: int,
           aliases: dict[int, str] | None = None) -> dict:
    """The disc's report: every accepted body, and every other start of the
    catalogue sized up to the next start (or to the end of the text)."""
    aliases = aliases or {}
    accepted = {c.disc: c for c in items}
    every = sorted(set(starts) | set(accepted))
    units, blocks = [], {}
    for claim in sorted(items, key=lambda c: c.disc):
        stem = os.path.splitext(claim.file)[0]
        functions = [_function(stem, claim.size, claim.disc, True)]
        units.append({"name": "text/%04Xxxxx/%s" % (claim.disc // BLOCK, stem),
                      "measures": measures(functions), "functions": functions,
                      "metadata": {"source_path": "src/text/" + claim.file, "complete": False}})
    for index, address in enumerate(every):
        if address in accepted:
            continue
        span = (every[index + 1] if index + 1 < len(every) else end) - address
        if span <= 0:
            continue
        name = aliases.get(address, "sub_%X" % address)
        blocks.setdefault(address // BLOCK, []).append(_function(name, span, address, False))
    for block in sorted(blocks):
        functions = blocks[block]
        units.append({"name": "text/%04Xxxxx/unclaimed" % block,
                      "measures": measures(functions), "functions": functions,
                      "metadata": {"complete": False}})
    units.sort(key=lambda u: u["name"])
    every_function = [f for u in units for f in u["functions"]]
    return {"version": 2, "measures": measures(every_function, len(units)),
            "units": units, "categories": []}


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
        json.dump(report(items, catalogue("disc"), text_end(), disc_aliases()), handle,
                  separators=(",", ":"))
        handle.write("\n")
    try:
        shown = os.path.relpath(args.report, ROOT)
    except ValueError:                  # another drive: no relative path
        shown = args.report
    print("wrote %s" % shown.replace(os.sep, "/"))
    return 1 if problems else 0


if __name__ == "__main__":
    raise SystemExit(main())
