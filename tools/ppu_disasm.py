"""Decode functions of a PPU executable with the toolchain's own objdump.

The lifter (`ppu_lift.py`) reads instructions as objdump writes them.  The
spans of the functions are read from the executable the contributor
supplies, joined into one blob and decoded in one run of
`ppu-lv2-objdump`, from the compiler of `tools/compiler/` - in its
container, or from a local copy.  The result is a mapping from each
function's address to its (word, text) pairs.

The decoded text is derived from the game's executable: it is written in
the private workspace (`work/lift/`, which git ignores) and never
committed.

The blob is decoded from offset zero, so the target a branch's text names
is an offset in the blob; the lifter computes branch targets from the
words, not from the text.
"""
from __future__ import annotations

import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import verify_bodies as vb  # noqa: E402
from ppu_elf import PpuElf  # noqa: E402

LINE = re.compile(r"^\s*([0-9a-f]+):\s+((?:[0-9a-f]{2} ){3}[0-9a-f]{2})\s*(.*)$")
BLOB = "functions.bin"


def objdump_command(work: str, cell: str, image: str | None) -> list[str]:
    """The command that decodes `work`/functions.bin to its standard output."""
    # -z: a word of zeros is decoded too, not skipped, so that no word of a
    # function goes missing
    flags = ["-D", "-z", "-b", "binary", "-m", "powerpc:common64", "-EB"]
    if image:
        return ["docker", "run", "--rm",
                "-v", "%s:/w" % os.path.abspath(work),
                "-v", "%s:%s:ro" % (os.path.abspath(cell), vb.CELL_IN_IMAGE),
                image, "%s/%s/ppu-lv2-objdump" % (vb.CELL_IN_IMAGE, vb.BIN)] + flags + ["/w/" + BLOB]
    tool = os.path.join(cell, *vb.BIN.split("/"), "ppu-lv2-objdump")
    return [tool] + flags + [os.path.join(work, BLOB)]


def blob_of(elf: PpuElf, spans: list[tuple[int, int]]) -> tuple[bytes, dict[int, int]]:
    """The spans' bytes, joined, and the offset at which each one starts."""
    blob, where = bytearray(), {}
    for address, size in spans:
        where[len(blob)] = address
        blob += elf.read_vaddr(address, size)
    return bytes(blob), where


def parse_listing(text: str, where: dict[int, int]) -> dict[int, list[tuple[int, str]]]:
    """{address: [(word, text)]} from objdump's listing of the blob; `where`
    maps the offset of each function in the blob to its address."""
    out, current = {}, None
    for line in text.splitlines():
        match = LINE.match(line)
        if not match:
            continue
        offset = int(match.group(1), 16)
        if offset in where:
            current = where[offset]
            out[current] = []
        if current is None:
            continue
        out[current].append((int(match.group(2).replace(" ", ""), 16),
                             " ".join(match.group(3).split())))
    return out


def decode(elf: PpuElf, spans: list[tuple[int, int]], work: str, cell: str,
           image: str | None) -> dict[int, list[tuple[int, str]]]:
    """Decode the functions of `spans` ((address, size) pairs)."""
    blob, where = blob_of(elf, spans)
    os.makedirs(work, exist_ok=True)
    with open(os.path.join(work, BLOB), "wb") as handle:
        handle.write(blob)
    result = subprocess.run(objdump_command(work, cell, image), capture_output=True, text=True)
    if result.returncode != 0:
        raise RuntimeError("objdump failed: %s" % result.stderr[-2000:])
    return parse_listing(result.stdout, where)
