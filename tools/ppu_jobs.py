"""Lift C++ static objects that register an embedded SPU job.

The ordinary branch lift can reproduce the instructions yet mistake the
linker's absolute byte count for an address. Recover its meaning from
the call, the SPU header and the two callers of the static routine. Keep
the direct call destinations for linking, even on a different TOC.

    python tools/ppu_jobs.py --address HEX --work DIR --disc ELF --cell CELL

Repeat --address to decode several routines at once. The directory is new.
Only drafts are written. Check all three sections together with
verify_bodies.py and check the controls separately (docs/GATES.md).
"""
from __future__ import annotations

import argparse
from dataclasses import dataclass, replace
from pathlib import Path
import os
import struct

import ppu_arity
import ppu_branch as branch
import ppu_disasm
import ppu_lift as lift
import static_objects as objects
import verify_bodies as vb
from ppu_elf import ElfError, PpuElf


@dataclass(frozen=True)
class Registration:
    routine: int
    destroy: int
    toc: int
    slots: tuple[int, ...]
    callees: tuple[int, int, int]
    state: int
    offsets: tuple[int, int, int]
    capacity: int
    image: int
    size: int


def span(target, address: int) -> int:
    """Find the end at the destructor and constructor thunks, in that order."""
    base = target.bases[address]
    starts = sorted(a for a in target.bases if a > address)
    destroy, init = starts[:2]
    if address % 4 or destroy % 4 or (len(starts) > 2 and starts[2] < init + objects.CALLER_SIZE):
        raise ValueError("misaligned or overlapping thunks")
    if init != destroy + objects.CALLER_SIZE or destroy - address < 8:
        raise ValueError("no adjoining thunks")
    for caller, mode in ((destroy, 0), (init, 1)):
        prefix = objects.RUN[:7] + bytes([mode]) + objects.RUN[8:]
        data = target.elf.read_vaddr(caller, objects.CALLER_SIZE)
        jump = int.from_bytes(data[12:], "big")
        if (target.bases[caller] != base or data[:12] != prefix
                or jump & 0xfc000003 != 0x48000000
                or lift.branch_target(jump, caller + 12) != address):
            raise ValueError("expected static destruction and construction callers")
    # Only a single, measured alignment word can follow the last return.
    tail = target.elf.read_vaddr(destroy - 8, 8)
    if struct.unpack(">II", tail) != (objects.BLR, lift.NOP_WORD):
        raise ValueError("expected return followed by alignment")
    return destroy - address - 4


def valid_image(elf, image: int, size: int) -> bool:
    """An embedded job's stored size can be smaller than its LS footprint."""
    ph = elf.segment_for(image)
    if (ph is None or image % 128 or size < 48 or size % 16
            or size > 0x3c000 or image + size > ph.vaddr + ph.filesz
            or len(elf.read_vaddr(image, size)) != size):
        return False
    header = elf.read_vaddr(image + 16, 32)
    if len(header) != 32:
        return False
    entry, footprint, _, _, marker, _, base, flags = struct.unpack(">8I", header)
    return (marker == 0xc0dec0de and base == 0x4000 and flags == 4
            and entry % 4 == 0 and 48 <= entry < size <= footprint <= 0x40000 - base)


def guarded_calls(fn, paths):
    """Only equality tests on mode and priority are accepted. Enumerating
    their equivalence classes covers even the paths that do nothing."""
    cases = {(m, p) for m in (0, 1, 2) for p in (0xffff, 0)}
    actions = {}
    for path in paths:
        active, calls = cases.copy(), []
        for block in path["blocks"]:
            for e in fn.events[block]:
                if e[0] == "call":
                    calls.append(e[1])
                    continue
                if (e[0] != "cond" or e[2] != "eq" or e[1].kind != "CMP"
                        or block not in path["ways"]):
                    raise ValueError("another effect or test")
                width, arg, value = e[1].args
                if (width != "w" or arg.kind != "P" or value.kind != "K"
                        or (arg.args[0], value.args[0]) not in ((0, 1), (0, 0), (1, 0xffff))):
                    raise ValueError("unexpected guard")
                equal = path["ways"][block] == e[3]
                active = {c for c in active if (c[arg.args[0]] == value.args[0]) == equal}
        for case in active:
            if case in actions:
                raise ValueError("ambiguous path")
            actions[case] = calls
    if actions.keys() != cases or any(v for (m, p), v in actions.items() if m == 2 or not p):
        raise ValueError("incomplete or unguarded static routine")
    if len(actions[1, 0xffff]) != 2 or len(actions[0, 0xffff]) != 1:
        raise ValueError("expected two construction calls and one destruction call")
    setup, register = actions[1, 0xffff]
    release, = actions[0, 0xffff]
    if len({setup, register, release}) != 3 or len(fn.calls) != 3:
        raise ValueError("expected exactly three calls")
    return [fn.calls[i] for i in (setup, register, release)]


def offset(node) -> tuple[int, int]:
    if node is not None and node.kind == "G":
        return node.args[0], 0
    if lift.global_offset(node):
        return node.args[0].args[0], node.args[1]
    raise ValueError("expected an address in the static object")


def registration(fn, paths, target, destroy: int) -> Registration:
    setup, register, release = guarded_calls(fn, paths)
    calls = (setup, register, release)
    if any(c["tail"] or c["target"] is None for c in calls):
        raise ValueError("expected direct calls")
    state, first = offset(setup["snap"][0])
    other, buffer = offset(setup["snap"][1])
    owner, handle = offset(register["snap"][0])
    if (state != owner or state != other or offset(release["snap"][0]) != (state, handle)
            or min(first, buffer, handle) < 0 or len({first, buffer, handle}) != 3):
        raise ValueError("inconsistent object or registration handle")
    capacity = setup["snap"][2]
    image, size, zero = (register["snap"][i] for i in (1, 2, 3))
    if (any(n is None for n in (capacity, image, size, zero))
            or capacity.kind != "K" or not 0 < capacity.args[0] <= 0x7fffffff
            or image.kind != "G" or size.kind != "G" or zero.kind != "K" or zero.args != (0,)):
        raise ValueError("unexpected registration arguments")
    image, size = image.args[0], size.args[0]
    if target.elf.segment_for(size) is not None or not valid_image(target.elf, image, size):
        raise ValueError("invalid job header or byte count")
    ph = target.elf.segment_for(state)
    if (ph is None or not (ph.flags & 2)
            or state + max(first, buffer, handle) >= ph.vaddr + ph.memsz):
        raise ValueError("state outside writable data")
    if (len(fn.slots) != 3 or len({state, image, size}) != 3
            or {target.entry(s) for s in fn.slots} != {state, image, size}):
        raise ValueError("expected three distinct TOC entries")
    return Registration(fn.address, destroy, fn.base, tuple(sorted(fn.slots)),
                        tuple(c["target"] for c in calls), state, (first, buffer, handle),
                        capacity.args[0], image, size)

def source(job: Registration, resolved: tuple[int, ...]) -> str:
    """The static object manages the lifetime of separately placed storage."""
    a, d = job.routine, job.destroy
    init = d + objects.CALLER_SIZE
    name = f"registration_{a:X}"
    kind = f"JobRegistration_{a:X}"
    state = f"g_{job.state:08X}"
    image = f"job_{job.image:08X}"
    size = image + "_size"
    setup, register, release = [f"sub_{x:X}" for x in job.callees]
    first, buffer, handle = [f"base + {x:#x}" if x else "base" for x in job.offsets]
    slots = ", ".join(f"0x{x:08X}" for x in job.slots)
    lines = [
        "/*",
        " * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)",
        " *",
        " * Static registration of an embedded SPU job. The two callers pass",
        " * priority 0xffff and select destruction (0) or construction (1).",
        " * The constructor sets up storage and registers the image. The",
        " * destructor releases the same handle. The names and the original",
        " * types are hypotheses. Offsets are in bytes.",
        " *",
        " * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF",
        " * Package  : not claimed",
        " * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)",
        " * Flags    : -O2 -falign-functions=4 -frename-registers",
        " *            -fno-exceptions -ffunction-sections",
        f" * TOC      : 0x{job.toc:08X} (disc)",
        f" * Slots    : {slots} (disc)",
        f" * Global   : `{state}`, at 0x{job.state:08X} (disc)",
        f" * Global   : `{image}`, at 0x{job.image:08X} (disc)",
        f" * Global   : `{size}`, at 0x{job.size:08X} (disc)",
    ]
    for callee, dest in zip(job.callees, resolved):
        via = f", to 0x{dest:X}" if dest != callee else ""
        lines.append(f" * Callee   : `sub_{callee:X}`, at 0x{callee:08X} (disc){via}")
    for sym, lo, hi in ((objects.ROUTINE, a, d), ("_GLOBAL__D_" + name, d, init),
                        ("_GLOBAL__I_" + name, init, init + objects.CALLER_SIZE)):
        lines += [f" * Symbol   : `{sym}`", f" * Address  : 0x{lo:08X}",
                  f" * Extent   : 0x{lo:08X} .. 0x{hi:08X} ({hi - lo} bytes)"]
    lines += [
        " *",
        " * The image header places the SPU entry within the stored bytes.",
        f" * A linker symbol models the third argument, a size of {job.size} bytes.",
        " * Its value is passed as a count and never dereferenced. The first",
        " * section includes four bytes of assembler alignment after the return.",
        " *",
        " * Verify all three linked sections and the three TOC entries together.",
        f" *     python tools/verify_bodies.py --disc-only unit_{a:X}.cpp",
        " * Move the size symbol or the registration call as negative controls.",
        " */",
    ]
    return "\n".join(lines) + f"""

typedef unsigned long long Address;

extern "C" {{
    extern char {state}[];
    extern char {image}[];
    extern char {size}[];
    void {setup}(Address, Address, int);
    void {register}(Address, char *, unsigned int, int);
    void {release}(Address);
}}

struct {kind} {{
    {kind}()
    {{
        const Address base = (unsigned int){state};
        {setup}({first}, {buffer}, {job.capacity:#x});
        {register}({handle}, {image},
                   (unsigned int){size}, 0);
    }}

    ~{kind}()
    {{
        const Address base = (unsigned int){state};
        {release}({handle});
    }}
}};

{kind} {name};
"""


def controls(job: Registration, resolved: tuple[int, ...]) -> dict[str, str]:
    """Change one input per file, keeping the TOC slot list valid."""
    setup, register, release = job.callees
    slots = list(job.slots)
    for i, slot in enumerate(slots):
        moved = slot - 4
        if moved >= job.toc - vb.TOC_REACH and moved not in slots:
            slots[i] = moved
            break
    else:
        slots[-1] += 4
    variants = {
        "size": replace(job, size=job.size + 4),
        "callee": replace(job, callees=(setup, register + 4, release)),
        "slot": replace(job, slots=tuple(slots)),
        "image": replace(job, image=job.image + 4),
        "state": replace(job, state=job.state + 4),
    }
    files = {key: source(value, resolved) for key, value in variants.items()}
    files["rename"] = source(job, resolved).replace(" -frename-registers", "")
    return files


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    parser.add_argument("--cell", default=os.environ.get("RAC6_CELL"))
    parser.add_argument("--docker", default=os.environ.get("RAC6_DOCKER_IMAGE"))
    parser.add_argument("--work", required=True, type=Path)
    parser.add_argument("--address", type=lambda s: int(s, 16), action="append", required=True)
    args = parser.parse_args(argv)
    if not args.cell or args.work.exists():
        parser.error("give the compiler root (--cell) and a new work directory")
    elf = PpuElf(Path(args.disc).read_bytes())
    target = lift.Target(elf)
    spans = []
    for a in sorted(set(args.address)):
        try:
            spans.append((a, span(target, a)))
        except (KeyError, ValueError, ElfError) as exc:
            print(f"0x{a:X}: no static pair ({exc})")
    if not spans:
        return 1
    args.work.mkdir(parents=True)
    decoded = ppu_disasm.decode(elf, spans, str(args.work), args.cell, args.docker)
    count = 0
    for a, length in spans:
        try:
            rows = decoded[a]
            if len(rows) * 4 != length:
                raise ValueError("incomplete listing")
            fn = branch.Function(rows, a, target)
            if fn.loops:
                raise ValueError("unexpected loop")
            paths = branch.paths(fn.blocks, rows, a)
            job = registration(fn, paths, target, a + length + 4)
        except (branch.Unknown, IndexError, KeyError, ValueError, ElfError) as exc:
            print(f"0x{a:X}: set aside ({exc})")
            continue
        resolved = tuple(ppu_arity.resolve(elf, x) for x in job.callees)
        text = source(job, resolved)
        files = {"drafts": text}
        for label, control in controls(job, resolved).items():
            files["controls/" + label] = control
        for folder, contents in files.items():
            path = args.work / folder / f"unit_{a:X}.cpp"
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(contents, encoding="utf-8", newline="\n")
        print(f"0x{a:X}: {job.size} bytes at 0x{job.image:X}, register via 0x{resolved[1]:X}")
        count += 1
    return 0 if count == len(set(args.address)) else 1


if __name__ == "__main__":
    raise SystemExit(main())
