#!/usr/bin/env python3
"""What to work on next: the functions of the catalogue, sorted by what
they need before they can be claimed.

The step "Pick" of the method.  Every function of the build's catalogue,
and every other function the module descriptor names, that no file of
src/text claims is read from the retail executable up to the next of
them or to the first stub the linker put after it, and put in one
class, by the first thing that stands between it and the body gate as
it is today:

| Class | What it means |
|---|---|
| ``twin`` | its bytes are those of an accepted body and it makes no call: the same source reproduces it |
| ``ready`` | its calls go to functions of the catalogue, and it reads no global: the gate can take it now |
| ``toc`` | it reads or writes through the TOC (r2): it needs the TOC in the link step |
| ``table`` | it jumps through a table (``bctr``): it needs the table's data in the link step |
| ``unbounded`` | it calls an address that neither the catalogue nor a stub starts |
| ``parked`` | an attempt at it is parked in nonmatching/ (role ``parked`` in config/package-to-disc.tsv) |

A function the descriptor names and no method of the catalogue finds
(docs/TARGET.md) still starts a function: without it, the one before
would run over it.  Within a class, the smallest come first.  The list
is generated, so it is not committed: write it in the private workspace.

    python tools/todo.py [--build disc|package] [--class ready] [--limit 40]
        [--disc ELF] [--package ELF] [--tsv FILE]

Exit status: 0, or 2 on a usage error.
"""

from __future__ import annotations

import argparse
import bisect
import collections
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import verify_bodies as vb  # noqa: E402
from ppu_arity import branch_target, resolve  # noqa: E402
from ppu_elf import PpuElf, ElfError  # noqa: E402
from ppu_modules import descriptor  # noqa: E402

CLASSES = ("twin", "ready", "toc", "table", "unbounded", "parked")

NOP = 0x60000000
BLR = 0x4E800020
BCTR = 0x4E800420
# D-form loads, stores and adds, which take a base register in bits 11-15
D_FORM = {14, 15, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47,
          48, 49, 50, 51, 52, 53, 54, 55, 58, 62}
FLOAT = {48, 49, 50, 51, 52, 53, 54, 55, 59, 63}
STDU_R1 = 0xF8210001            # stdu r1, d(r1), with its displacement masked


def body_words(data: bytes) -> list[int]:
    """The words of a span, without the padding after its last instruction."""
    words = [int.from_bytes(data[i:i + 4], "big") for i in range(0, len(data) - len(data) % 4, 4)]
    while words and words[-1] in (NOP, 0):
        words.pop()
    return words


def call_targets(words: list[int], base: int) -> list[int]:
    out = []
    for index, word in enumerate(words):
        if (word & 0xFC000003) == 0x48000001:
            displacement = word & 0x03FFFFFC
            if displacement & 0x02000000:
                displacement -= 0x04000000
            out.append((base + 4 * index + displacement) & 0xFFFFFFFF)
    return out


def uses_toc(words: list[int]) -> bool:
    """True when an instruction takes r2 as its base register."""
    return any((w >> 26) in D_FORM and ((w >> 16) & 0x1F) == 2 for w in words)


def features(words: list[int], base: int) -> dict:
    calls = call_targets(words, base)
    return {
        "calls": calls,
        "toc": uses_toc(words),
        "table": BCTR in words,
        "frame": any((w & 0xFFFF0003) == STDU_R1 for w in words),
        "float": any((w >> 26) in FLOAT for w in words),
        "vector": any((w >> 26) == 4 for w in words),
    }


def classify(feature: dict, words: list[int], starts: set[int], accepted: dict[bytes, str],
             parked: set[int], address: int) -> tuple[str, str]:
    """(class, detail) of one unclaimed function."""
    if address in parked:
        return "parked", ""
    data = b"".join(w.to_bytes(4, "big") for w in words)
    if not feature["calls"] and data in accepted:
        return "twin", accepted[data]
    if feature["table"]:
        return "table", ""
    if feature["toc"]:
        return "toc", ""
    unknown = [t for t in feature["calls"] if t not in starts]
    if unknown:
        return "unbounded", "calls 0x%X" % unknown[0]
    return "ready", ""


def read_catalogue(path: str) -> list[int]:
    with open(path, encoding="utf-8") as handle:
        return sorted(int(line.split("\t", 1)[0], 16) for line in handle if line.startswith("0x"))


def bounded_starts(catalogue: list[int], named: set[int], low: int, high: int) -> list[int]:
    """The starts that size the functions: the catalogue's, and the other
    functions the module descriptor names in the segment [low, high)."""
    return sorted(set(catalogue) | {a for a in named if low <= a < high})


def every_start(elf: PpuElf, build: str) -> tuple[list[int], list[int], frozenset[int]]:
    """(the catalogue's starts, those and the other functions the module
    descriptor names, the linker's stubs) of the build."""
    catalogue = read_catalogue(vb.CATALOGUES[build])
    segment = elf.segment_for(catalogue[0])
    starts = bounded_starts(catalogue, {a for a, _module in descriptor(elf)},
                            segment.vaddr, segment.vaddr + segment.filesz)
    return catalogue, starts, vb.stub_set(elf, catalogue[0])


def every_size(elf: PpuElf, build: str = "disc") -> dict[int, int]:
    """The size of every function of the build, claimed or not."""
    _catalogue, starts, stubs = every_start(elf, build)
    return {r["address"]: r["size"] for r in triage(elf, starts, {}, set(), stubs)}


def reached(elf: PpuElf, sizes: dict[int, int], chosen) -> set[int]:
    """The functions of `sizes` the chosen ones reach through calls and
    branches, at any depth, themselves included."""
    out, work = set(), list(chosen)
    while work:
        a = work.pop()
        if a in out or a not in sizes:
            continue
        out.add(a)
        words = body_words(elf.read_vaddr(a, sizes[a]))
        # a branch of its own that leaves the function calls its tail
        ends = [branch_target(w, a + 4 * i) for i, w in enumerate(words) if w >> 26 == 18]
        work += [resolve(elf, t) for t in ends if not a <= t < a + sizes[a]]
    return out


def claimed(build: str) -> dict[int, tuple[str, int]]:
    """The addresses src/text claims in the build, with the file and the
    size of each."""
    files = {}
    claims, _problems = vb.read_claims(vb.SRC)
    for claim in claims:
        address = claim.address(build)
        if address is not None:
            files[address] = (claim.file, claim.size)
    return files


def parked_addresses(build: str, table: dict) -> set[int]:
    """The functions of the build whose row in the placement table is parked."""
    out = set()
    for package, (disc, _alias, role, _evidence) in table.items():
        if role == "parked":
            address = package if build == "package" else disc
            if address is not None:
                out.add(address)
    return out


def triage(elf: PpuElf, starts: list[int], files: dict[int, tuple[str, int]], parked: set[int],
           stubs: frozenset[int] = frozenset()) -> list[dict]:
    start_set = set(starts) | set(stubs)
    # a function also ends where a stub the linker put after it begins
    bounds = sorted(start_set)
    spans = []
    for address in starts:
        segment = elf.segment_for(address)
        index = bisect.bisect_right(bounds, address)
        end = bounds[index] if index < len(bounds) else segment.vaddr + segment.filesz
        end = min(end, segment.vaddr + segment.filesz)
        spans.append((address, end - address))
    accepted = {}
    for address, (name, size) in files.items():
        data = elf.read_vaddr(address, size)
        if not call_targets(body_words(data), address):
            accepted.setdefault(b"".join(w.to_bytes(4, "big") for w in body_words(data)), name)
    rows = []
    for address, span in spans:
        if address in files or span <= 0:
            continue
        words = body_words(elf.read_vaddr(address, span))
        if not words:
            continue
        feature = features(words, address)
        kind, detail = classify(feature, words, start_set, accepted, parked, address)
        rows.append({"address": address, "size": 4 * len(words), "span": span, "class": kind,
                     "detail": detail, "calls": len(feature["calls"]),
                     "shape": ",".join(name for name in ("frame", "float", "vector") if feature[name])
                     or "leaf"})
    order = {kind: index for index, kind in enumerate(CLASSES)}
    rows.sort(key=lambda r: (order[r["class"]], r["size"], r["address"]))
    return rows


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--build", choices=vb.BUILDS, default="disc")
    parser.add_argument("--class", dest="kind", choices=CLASSES, help="list one class only")
    parser.add_argument("--limit", type=int, default=40, help="rows shown (0: all)")
    parser.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    parser.add_argument("--package", default=os.environ.get("RAC6_PACKAGE_ELF", vb.DEFAULT_ELF["package"]))
    parser.add_argument("--tsv", help="write every row to this file")
    args = parser.parse_args(argv)

    path = args.disc if args.build == "disc" else args.package
    try:
        with open(path, "rb") as handle:
            elf = PpuElf(handle.read(), path)
    except (OSError, ElfError) as exc:
        print("error: %s" % exc, file=sys.stderr)
        return 2
    catalogue, starts, stubs = every_start(elf, args.build)
    files = claimed(args.build)
    rows = triage(elf, starts, files, parked_addresses(args.build, vb.read_table(vb.TABLE)), stubs)

    counts = collections.Counter(r["class"] for r in rows)
    print("%s: %d functions in the catalogue and %d more the module descriptor names, "
          "%d claimed, %d to do" % (args.build, len(catalogue), len(starts) - len(catalogue),
                                    len(files), len(rows)))
    print("   ".join("%s %d" % (kind, counts[kind]) for kind in CLASSES))
    shown = [r for r in rows if not args.kind or r["class"] == args.kind]
    if args.limit:
        shown = shown[:args.limit]
    for row in shown:
        print("0x%08X  %5d bytes  %-6s  %-18s calls %-3d %s" % (
            row["address"], row["size"], row["class"], row["shape"], row["calls"], row["detail"]))
    if args.tsv:
        with open(args.tsv, "w", encoding="utf-8", newline="\n") as out:
            out.write("address\tsize\tspan\tclass\tshape\tcalls\tdetail\n")
            for row in rows:
                out.write("0x%08X\t%d\t%d\t%s\t%s\t%d\t%s\n" % (
                    row["address"], row["size"], row["span"], row["class"], row["shape"],
                    row["calls"], row["detail"]))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
