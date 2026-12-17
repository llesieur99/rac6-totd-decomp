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

import body_text
import lift_bodies
import ppu_arity
import ppu_branch as branch
import ppu_disasm
import ppu_lift as lift
import static_objects as objects
import verify_bodies as vb
from ppu_elf import ElfError, PpuElf


@dataclass(frozen=True)
class Setup:
    callee: int
    first: int
    buffer: int
    capacity: int
    # A fourth zero, or a name and a flag, after the three storage arguments.
    arity: int
    label: bytes = b""
    label_address: int | None = None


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
    preceding: tuple[Setup, ...] = ()
    entries: int = 0
    padding: int = 4

    @property
    def member_handle(self) -> bool:
        first, buffer, handle = self.offsets
        return (not self.preceding and not self.entries and handle > 0
                and handle + 8 == first and buffer >= first + 20
                and handle % 4 == 0 and (buffer + self.capacity) % 4 == 0)

    @property
    def storage_size(self) -> int:
        if self.member_handle:
            return self.offsets[1] + self.capacity
        if self.entries:
            return self.offsets[2] + 8
        return 0


def span(target, address: int) -> int:
    """Find the end at the destructor and constructor thunks, in that order."""
    base = target.bases[address]
    starts = sorted(a for a in target.bases if a > address)
    if len(starts) < 2:
        raise ValueError("missing static callers")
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
    previous, last = struct.unpack(">II", tail)
    if last == objects.BLR:
        return destroy - address
    if previous == objects.BLR and last == lift.NOP_WORD:
        return destroy - address - 4
    raise ValueError("expected a return with at most one alignment word")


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
                if e[0] == "loop":
                    calls.append(None)
                    continue
                if e[0] == "call":
                    calls.append(e[1])
                    continue
                if (e[0] != "cond" or e[2] != "eq" or e[1].kind != "CMP"
                        or block not in path["ways"]):
                    raise ValueError("another effect or test")
                width, arg, value = e[1].args
                # The word test (priority ^ 0xffff0000) == -1.
                if (arg.kind == "OP" and arg.args[0] == "^" and arg.args[2].kind == "K"
                        and arg.args[2].args == (0xffff0000,) and value.kind == "K"
                        and value.args == (-1,)):
                    arg, value = arg.args[1], lift.Node("K", 0xffff)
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
    init, fini = actions[1, 0xffff], actions[0, 0xffff]
    if getattr(fn, "loops", []):
        if init[:1] != [None]:
            raise ValueError("the entry array must precede the construction calls")
        init = init[1:]
    order = init + fini
    if (len(init) < 2 or len(fini) != 1 or len(order) != len(fn.calls)
            or set(order) != set(fn.calls)):
        raise ValueError("expected storage, registration and release in separate calls")
    return [fn.calls[i] for i in order]


def entry_count(fn, state: int) -> int:
    """A counted loop clears a halfword and a word per eight-byte entry."""
    if not getattr(fn, "loops", []):
        return 0
    loop, = fn.loops
    if (loop.kind != "ctr" or loop.body != {loop.header} or loop.early or loop.region
            or not loop.count or loop.count[0].kind != "K"):
        raise ValueError("expected one counted entry loop")
    count = loop.count[0].args[0]
    var, = loop.carried.values()
    step = loop.update[var]
    if (count < 2 or loop.init[var].kind != "G" or loop.init[var].args != (state,)
            or step.kind != "OP" or step.args[0] != "+"
            or step.args[1].kind != "V" or step.args[1].args != (var,)
            or step.args[2].kind != "K" or step.args[2].args != (8,)):
        raise ValueError("wrong entry base, count or stride")
    stores = fn.events[loop.header]
    if len(stores) != 2 or any(e[0] != "store" for e in stores):
        raise ValueError("expected two entry stores")
    if {(e[1], e[3]) for e in stores} != {("unsigned int", 4), ("unsigned short", 0)}:
        raise ValueError("unexpected entry fields")
    for _, _, pointer, _, value in stores:
        if (pointer.kind != "Z" or pointer.args[0].kind != "V" or pointer.args[0].args != (var,)
                or value.kind != "K" or value.args != (0,)):
            raise ValueError("expected both fields cleared through the entry pointer")
    return count


def offset(node) -> tuple[int, int]:
    if node is not None and node.kind == "G":
        return node.args[0], 0
    if lift.global_offset(node):
        return node.args[0].args[0], node.args[1]
    if (node is not None and node.kind == "OP" and node.args[0] == "+"
            and lift.global_offset(node.args[1]) and node.args[2].kind == "K"):
        # addis forms a shared base. The low addi displacement is signed.
        base, high = offset(node.args[1])
        low = node.args[2].args[0]
        if high % 65536 == 0 and -32768 <= low < 32768:
            return base, high + low
    raise ValueError("expected an address in the static object")


def storage_call(call, state: int, elf) -> Setup:
    args = call["snap"]
    owner, first = offset(args[0])
    other, buffer = offset(args[1])
    capacity = args[2]
    if (state != owner or state != other or first == buffer or min(first, buffer) < 0
            or capacity is None or capacity.kind != "K" or not 0 < capacity.args[0] <= 0x7fffffff):
        raise ValueError("invalid storage arguments")
    fields = call["target"], first, buffer, capacity.args[0]
    extra, flag = args.get(3), args.get(4)
    if extra is None:
        return Setup(*fields, 3)
    if extra.kind == "K" and extra.args == (0,):
        return Setup(*fields, 4)
    if extra.kind == "G" and flag and flag.kind == "K" and flag.args == (1,):
        address = extra.args[0]
        label = lift_bodies.literal(elf, address)
        if label and label.isalnum() and len(label) <= 32:
            return Setup(*fields, 5, label, address)
    raise ValueError("unrecognised extra arguments to a storage call")


def registration(fn, paths, target, destroy: int, padding: int = 4) -> Registration:
    calls = guarded_calls(fn, paths)
    if any(c["tail"] or c["target"] is None for c in calls):
        raise ValueError("expected direct calls")
    *earlier, setup, register, release = calls
    state, handle = offset(register["snap"][0])
    if handle < 0 or offset(release["snap"][0]) != (state, handle):
        raise ValueError("inconsistent registration handle")
    final = storage_call(setup, state, target.elf)
    preceding = tuple(storage_call(c, state, target.elf) for c in earlier)
    storage = preceding + (final,)
    prototypes = {(s.callee, s.arity) for s in storage}
    if final.arity != 3 or len(prototypes) != len({s.callee for s in storage}):
        raise ValueError("inconsistent storage prototypes")
    image, size, zero = (register["snap"][i] for i in (1, 2, 3))
    if (any(n is None for n in (image, size, zero))
            or image.kind != "G" or size.kind != "G" or zero.kind != "K" or zero.args != (0,)):
        raise ValueError("unexpected registration arguments")
    image, size = image.args[0], size.args[0]
    if not valid_image(target.elf, image, size):
        raise ValueError("invalid job header or byte count")
    if target.elf.segment_for(size) is not None:
        # A large count can also be a valid PPU address. Require independent
        # size evidence in the header and at the next aligned job.
        following = (image + size + 127) & ~127
        if (target.entry(image + 20) != size + 32
                or target.entry(following + 32) != 0xc0dec0de):
            raise ValueError("ambiguous size symbol")
    entries = entry_count(fn, state)
    if entries and (not preceding or entries * 8 != storage[0].first or handle % 4
                    or any(s.buffer + s.capacity > handle or s.first >= handle
                           or min(s.buffer, s.first) < entries * 8 for s in storage)):
        raise ValueError("entry array and storage bounds disagree")
    ph = target.elf.segment_for(state)
    if (ph is None or not (ph.flags & 2) or state + handle + 8 > ph.vaddr + ph.memsz
            or any(state + max(s.first + 20, s.buffer + s.capacity) > ph.vaddr + ph.memsz
                   or handle in (s.first, s.buffer) for s in storage)):
        raise ValueError("state outside writable data or overlapping the handle")
    values = {state, image, size} | {s.label_address for s in preceding if s.label}
    if (len({state, image, size}) != 3 or len(fn.slots) != len(values)
            or {target.entry(s) for s in fn.slots} != values):
        raise ValueError("inconsistent TOC entries")
    return Registration(fn.address, destroy, fn.base, tuple(sorted(fn.slots)),
                        (final.callee, register["target"], release["target"]), state,
                        (final.first, final.buffer, handle), final.capacity, image, size,
                        preceding, entries, padding)


def source(job: Registration, resolved: tuple[int, ...]) -> str:
    """Write the storage, registration and release in their observed order."""
    a, d = job.routine, job.destroy
    init = d + objects.CALLER_SIZE
    name = f"g_{job.state:08X}" if job.storage_size else f"registration_{a:X}"
    kind = f"JobRegistration_{a:X}"
    state = f"g_{job.state:08X}"
    image = f"job_{job.image:08X}"
    size = image + "_size"
    setup, register, release = [f"sub_{x:X}" for x in job.callees]
    first, buffer, handle = [f"base + {x:#x}" if x else "base" for x in job.offsets]
    slots = body_text.slot_list(job.slots, len(" * Slots    : "))
    slots[-1] += " (disc)"
    location = (f" * BSS      : `{state}`, at 0x{job.state:08X} (disc), {job.storage_size} bytes"
                if job.storage_size else f" * Global   : `{state}`, at 0x{job.state:08X} (disc)")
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
        " * Slots    : " + slots[0], *slots[1:], location,
        f" * Global   : `{image}`, at 0x{job.image:08X} (disc)",
        f" * Global   : `{size}`, at 0x{job.size:08X} (disc)",
    ]
    other = tuple(s.callee for s in job.preceding)
    for callee, dest in dict(zip(job.callees + other, resolved)).items():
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
        " * Its value is passed as a count and never dereferenced.",
    ]
    if job.padding:
        lines.append(" * The first section includes four bytes of alignment after the return.")
    if job.member_handle:
        lines += [
            " * The handle receives two words. The queue begins eight bytes later.",
            " * A single-element array with an empty constructor reproduces the",
            " * order of the priority test and the capacity load. A scalar changes",
            " * that order. The array form is a hypothesis about the source.",
        ]
    if job.entries:
        lines += [
            f" * The loop clears {job.entries} entries at a stride of eight bytes,",
            " * a halfword at offset zero and a word at offset four.",
        ]
    if job.storage_size:
        lines.append(" * Only the observed prefix of the zero-filled state is modelled.")
    lines += [
        " *",
        " * Verify the three linked sections together with their TOC entries.",
        f" *     python tools/verify_bodies.py --disc-only unit_{a:X}.cpp",
        " * Move the size symbol or the registration call as negative controls.",
        " */",
    ]

    def address(value):
        return f"base + {value:#x}" if value else "base"

    declarations, calls = [], []
    for s in job.preceding:
        args = [address(s.first), address(s.buffer), f"{s.capacity:#x}"]
        signature = "Address, Address, int"
        if s.arity == 4:
            signature += ", int"
            args.append("0")
        elif s.arity == 5:
            signature += ", const char *, int"
            args += [lift_bodies.c_string(s.label), "1"]
        declarations.append(f"    void sub_{s.callee:X}({signature});")
        calls.append(f"        sub_{s.callee:X}(" + ", ".join(args) + ");")
    declarations += [f"    void {setup}(Address, Address, int);",
                     f"    void {register}(Address, char *, unsigned int, int);",
                     f"    void {release}(Address);"]
    lines += ["", "typedef unsigned long long Address;", "", 'extern "C" {']
    if not job.storage_size:
        lines.append(f"    extern char {state}[];")
    lines += [f"    extern char {image}[];", f"    extern char {size}[];",
              *dict.fromkeys(declarations), "}", ""]

    fields = []
    base = ["        const Address base = (unsigned int)%s;" % ("this" if job.entries else state)]
    if job.member_handle:
        queue, storage, at = job.offsets
        lines += ["struct JobHandle {", "    unsigned int image;", "    unsigned int size;",
                  "", "    JobHandle() {}", "};", ""]
        fields = [f"    char prefix[{at}];", "    JobHandle handle[1];", "    char queue[20];"]
        if storage > queue + 20:
            fields.append(f"    char padding[{storage - queue - 20}];")
        fields += [f"    char buffer[{job.capacity}];", ""]
        first, buffer, handle = "(Address)queue", "(Address)buffer", "(Address)&handle[0]"
        base = []
    elif job.entries:
        lines += ["struct Entry {", "    unsigned short half;", "    unsigned int word;",
                  "", "    Entry() : half(0), word(0) {}", "};", ""]
        fields = [f"    Entry entries[{job.entries}];",
                  f"    char storage[{job.storage_size - 8 * job.entries}];", ""]
    lines += [f"struct {kind} {{", *fields, f"    {kind}()", "    {", *base, *calls,
              f"        {setup}({first}, {buffer}, {job.capacity:#x});",
              f"        {register}({handle}, {image},",
              f"                   (unsigned int){size}, 0);", "    }", "",
              f"    ~{kind}()", "    {", *base, f"        {release}({handle});",
              "    }", "};", "", f"{kind} {name};", ""]
    return "\n".join(lines)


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
    if job.storage_size:
        text = source(job, resolved)
        files["extent"] = text.replace(f"(disc), {job.storage_size} bytes",
                                       f"(disc), {job.storage_size + 4} bytes")
    if job.member_handle:
        files["scalar"] = source(job, resolved).replace("handle[1];", "handle;").replace(
            "&handle[0]", "&handle")
    if job.entries:
        # Keep the first field immediately after the array. A gap here
        # changes the extent and the linker can fail before comparison.
        first = replace(job.preceding[0], first=(job.entries - 1) * 8)
        shorter = replace(job, entries=job.entries - 1,
                          preceding=(first,) + job.preceding[1:])
        files["count"] = source(shorter, resolved)
        files["field"] = source(job, resolved).replace("half(0)", "half(1)")
    if job.preceding:
        before = job.preceding[0]
        changed = replace(before, capacity=before.capacity + 1)
        files["capacity"] = source(replace(job, preceding=(changed,) + job.preceding[1:]), resolved)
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
    spans, ends = [], {}
    for a in sorted(set(args.address)):
        try:
            spans.append((a, span(target, a)))
            ends[a] = min(x for x in target.bases if x > a)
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
            # Function collapses each loop to one synthetic row.
            outer = rows + [(0, t) for t in fn.row_text[len(rows):]]
            paths = branch.paths(fn.blocks, outer, a)
            job = registration(fn, paths, target, ends[a], ends[a] - a - length)
        except (branch.Unknown, IndexError, KeyError, ValueError, ElfError) as exc:
            print(f"0x{a:X}: set aside ({exc})")
            continue
        targets = job.callees + tuple(s.callee for s in job.preceding)
        resolved = tuple(ppu_arity.resolve(elf, x) for x in targets)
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
