#!/usr/bin/env python3
"""Propose and screen small loop, library and AltiVec forms.

    python tools/lift_idioms.py --listing work/lift/disasm.json --work work/forms

With --address, replay selected functions including accepted ones.
Outputs are private. A candidate needs independent section, call, TOC
and complete-program checks before it can enter src/text.
"""
from __future__ import annotations

import argparse
from collections import Counter
import json
import os
from pathlib import Path

import lift_bodies
import ppu_idioms
import ppu_lift
import ppu_refine
import ppu_screen
import verify_bodies as vb
from ppu_elf import ElfError


def select(listing, chosen, target):
    forms, sizes = {}, {}
    for k, rows in listing.items():
        a = int(k, 16)
        if a not in chosen or not rows:
            continue
        try:
            form = ppu_idioms.propose(rows, a, target)
        except (ppu_lift.Unknown, ElfError, KeyError, IndexError, ValueError):
            continue
        if form is None:
            continue
        data = b"".join(word.to_bytes(4, "big") for word, _ in rows)
        if target.elf.read_vaddr(a, len(data)) != data:
            raise ValueError("listing differs from executable at " + k)
        forms[a], sizes[a] = form, len(data)
    return forms, sizes


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    p.add_argument("--listing", type=Path, required=True)
    p.add_argument("--address", type=lambda x: int(x, 16), action="append")
    p.add_argument("--work", type=Path, required=True)
    p.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    p.add_argument("--cell", default=os.environ.get("RAC6_CELL"))
    p.add_argument("--docker", default=os.environ.get("RAC6_DOCKER_IMAGE"))
    args = p.parse_args(argv)
    if args.work.exists() or not args.cell:
        p.error("supply a fresh work directory and compiler root")
    elf = lift_bodies.load_elf(args.disc)
    target = ppu_lift.Target(elf)
    listing = json.loads(args.listing.read_text(encoding="utf-8"))
    chosen = {int(k, 16) for k in listing}
    if args.address:
        if not set(args.address) <= chosen:
            p.error("address absent from the listing")
        chosen = set(args.address)
    else:
        claims, errors = vb.read_claims(vb.SRC)
        if errors:
            p.error(errors[0])
        chosen -= {c.disc for c in claims}
    forms, sizes = select(listing, chosen, target)
    args.work.mkdir(parents=True)
    counts = Counter(f.kind for f in forms.values())
    candidates = [(a, f, f, form.code) for a, form in forms.items() for f in ppu_lift.FLAG_SETS]
    pads = {}
    initial = ppu_screen.screen(candidates, elf, sizes, str(args.work), args.cell, args.docker,
                                detail=True, pads=pads) if candidates else {}
    got = {k: result[0] for k, result in initial.items() if result is not None}
    matched_addresses = {a for (a, _), ok in got.items() if ok}
    retry, feedback = {}, {}
    for a, form in forms.items():
        if a not in matched_addresses and form.kind.startswith("vector-keys-"):
            for flags in ppu_lift.SECOND_FLAG_SETS:
                retry[a, flags] = form.code
    for (a, flags), result in initial.items():
        if result is None or a in matched_addresses or forms[a].kind != "quotient-remainder":
            continue
        _, body, relocs = result
        retail = elf.read_vaddr(a, sizes[a])
        delta = ppu_refine.measure(a, retail, body, relocs)
        revised = ppu_refine.quotient_remainder(forms[a].code, delta, body, retail)
        if revised:
            retry[a, flags] = revised
            feedback["%X/%s" % (a, flags)] = list(delta.differences)
    if retry:
        got.update(ppu_screen.screen([(a, f, f, code) for (a, f), code in retry.items()],
                                     elf, sizes, str(args.work), args.cell, args.docker, pads=pads))
    (args.work / "retries.json").write_text(json.dumps(feedback, indent=2) + "\n", encoding="utf-8")
    hits = {}
    for (a, flags), matched in got.items():
        key = "%X" % a
        if not matched or key in hits:
            continue
        pad = pads[a, flags]
        if pad and elf.read_vaddr(a + sizes[a], pad) != lift_bodies.NOP_BYTES * (pad // 4):
            continue
        form = forms[a]
        hits[key] = dict(key=form.kind, code=retry.get((a, flags), form.code), flags=flags, size=sizes[a],
                         padding=pad, slots=form.slots, toc=target.bases.get(a))
    (args.work / "candidates.json").write_text(json.dumps(hits, indent=2) + "\n", encoding="utf-8")
    print("Proposed:", dict(counts))
    print("Screened candidates:", dict(Counter(t["key"] for t in hits.values())))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
