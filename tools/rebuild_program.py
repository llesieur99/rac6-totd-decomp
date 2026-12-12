#!/usr/bin/env python3
"""Compose the program from the accepted bodies and the retail bytes.

A first step toward the complete-program gate (docs/GATES.md), and only
that.  The executable is rebuilt from a copy of the retail one in which
every byte the accepted sources claim is replaced by the byte the compiler
and the link produced for it - the code of each body, and the TOC entries
of the bodies that read the TOC - and the result is compared with the
retail executable, as a whole and by its hash, and the retail executable
with the hash config/target.json pins for it.

    python tools/verify_bodies.py ... --keep work/gate
    python tools/rebuild_program.py --gate work/gate
        [--disc work/disc/EBOOT.elf] [--package work/eboot/EBOOT.elf]
        [--out work/rebuild]

What it shows: the claims are consistent as a whole - each byte has at
most one owner (rule 1 of AGENTS.md), every body lands at its own extent,
and the composition of all of them is still the retail program, hash for
hash.  What it does not show: that the program can be *built*.  Every
byte no source claims still comes from the retail executable, so this is
the assembly-fallback baseline of the gate, not the gate; the complete
program needs the remaining functions, the data, the SDK's libraries and
the link of the whole, and the gate stays closed.

The linked candidates are those tools/verify_bodies.py keeps with --keep:
<stem>.disc.elf for the disc, <stem>.elf for the package.

Exit status: 0 when the composed executable is the retail one, 1 when it
is not or a claim overlaps another, 2 on a usage error.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import progress  # noqa: E402
import verify_bodies as vb  # noqa: E402
from ppu_elf import PpuElf, ElfError  # noqa: E402

SUFFIX = {"disc": ".disc.elf", "package": ".elf"}


def pinned(build: str, path: str = progress.TARGET) -> str | None:
    """The SHA-256 config/target.json pins for the build's rebuilt ELF."""
    with open(path, encoding="utf-8") as handle:
        target = json.load(handle)
    entry = target.get("ppu_elf") if build == "disc" else target.get("package", {}).get("ppu_elf")
    return (entry or {}).get("sha256")


def owners(claims: list[vb.Claim], build: str) -> tuple[list[tuple[int, int, str]], list[str]]:
    """The extents of the build, sorted, and the overlaps between them."""
    extents = sorted((c.address(build), c.address(build) + c.size, c.file)
                     for c in claims if c.address(build) is not None)
    overlaps = []
    for (start, end, name), (next_start, _next_end, next_name) in zip(extents, extents[1:]):
        if next_start < end:
            overlaps.append("%s (0x%X .. 0x%X) overlaps %s at 0x%X" % (name, start, end, next_name, next_start))
    return extents, overlaps


def file_offset(elf: PpuElf, address: int, size: int) -> int:
    segment = elf.segment_for(address)
    if segment is None or address + size > segment.vaddr + segment.filesz:
        raise ElfError("0x%X .. 0x%X is not in the file" % (address, address + size))
    return segment.offset + (address - segment.vaddr)


def compose(retail: bytes, elf: PpuElf, claims: list[vb.Claim], build: str, gate: str) -> tuple[bytearray, dict]:
    """The retail image with the candidates' bytes written in, and what was
    written."""
    image = bytearray(retail)
    written = {}               # file offset -> (byte, owner), to catch two owners
    stats = {"bodies": 0, "body_bytes": 0, "entries": 0, "entry_bytes": 0, "missing": [], "conflicts": []}

    def put(address: int, data: bytes, owner: str, shared: bool) -> None:
        offset = file_offset(elf, address, len(data))
        for index, value in enumerate(data):
            previous = written.get(offset + index)
            if previous is not None and (not shared or previous[0] != value):
                stats["conflicts"].append("0x%X: %s and %s" % (address + index, previous[1], owner))
            written[offset + index] = (value, owner)
            image[offset + index] = value

    for claim in claims:
        address = claim.address(build)
        if address is None:
            continue
        path = os.path.join(gate, os.path.splitext(claim.file)[0] + SUFFIX[build])
        if not os.path.isfile(path):
            stats["missing"].append(claim.file)
            continue
        with open(path, "rb") as handle:
            linked = handle.read()
        # a function claimed by symbol is the section of its own
        section = b".text" if claim.symbol is None else (".text." + claim.symbol).encode()
        offset, base, _size = vb.text_section(linked, section)
        put(address, linked[offset + address - base:offset + address - base + claim.size], claim.file, False)
        stats["bodies"] += 1
        stats["body_bytes"] += claim.size
        if build in claim.slot:
            # the file's entries from the slot, or each at its own (entries apart)
            for at, entries in vb.toc_runs(path):
                # two functions of one file share an entry: the same bytes
                put(at, entries, claim.file + " (TOC)", True)
                stats["entries"] += 1
                stats["entry_bytes"] += len(entries)
    return image, stats


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--gate", required=True, help="the candidates kept by verify_bodies.py --keep")
    parser.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    parser.add_argument("--package", default=os.environ.get("RAC6_PACKAGE_ELF", vb.DEFAULT_ELF["package"]))
    parser.add_argument("--disc-only", action="store_true")
    parser.add_argument("--out", help="write the composed executables to this directory")
    parser.add_argument("--no-pinned", dest="pinned", action="store_false",
                        help="do not compare the executables with the hashes of config/target.json")
    args = parser.parse_args(argv)

    claims, _kinds, problems = progress.claims()
    for problem in problems:
        print("claim: %s" % problem)
    builds = {"disc": args.disc} if args.disc_only else {"disc": args.disc, "package": args.package}
    ok = not problems
    for build, path in builds.items():
        try:
            with open(path, "rb") as handle:
                retail = handle.read()
            elf = PpuElf(retail, path)
        except (OSError, ElfError) as exc:
            print("error: %s" % exc, file=sys.stderr)
            return 2
        _extents, overlaps = owners(claims, build)
        for overlap in overlaps:
            print("%s: overlap: %s" % (build, overlap))
        try:
            image, stats = compose(retail, elf, claims, build, args.gate)
        except ElfError as exc:
            print("error: %s" % exc, file=sys.stderr)
            return 2
        for name in stats["missing"]:
            print("%s: no candidate for %s in %s" % (build, name, args.gate))
        for conflict in stats["conflicts"][:20]:
            print("%s: two owners at %s" % (build, conflict))
        expected = pinned(build) if args.pinned else None
        retail_hash = hashlib.sha256(retail).hexdigest()
        if expected and retail_hash != expected:
            print("%s: %s is not the pinned executable: SHA-256 %s, config/target.json pins %s"
                  % (build, path, retail_hash, expected))
            ok = False
        image_hash = hashlib.sha256(bytes(image)).hexdigest()
        same = bytes(image) == retail
        print("%s: %d bodies (%d bytes) and %d TOC entries (%d bytes) from the candidates; the other %d bytes "
              "of the %d from the retail executable" % (
                  build, stats["bodies"], stats["body_bytes"], stats["entries"], stats["entry_bytes"],
                  len(retail) - stats["body_bytes"] - stats["entry_bytes"], len(retail)))
        if same:
            print("%s: the retail executable, byte for byte - SHA-256 %s%s" % (
                build, image_hash, ", the pinned one" if expected and image_hash == expected else ""))
        else:
            print("%s: %d bytes differ from the retail executable - SHA-256 %s" % (
                build, sum(1 for a, b in zip(image, retail) if a != b), image_hash))
        if args.out:
            os.makedirs(args.out, exist_ok=True)
            with open(os.path.join(args.out, "%s.EBOOT.elf" % build), "wb") as handle:
                handle.write(bytes(image))
        ok = ok and same and not overlaps and not stats["missing"] and not stats["conflicts"]
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
