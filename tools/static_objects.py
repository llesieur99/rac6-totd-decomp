#!/usr/bin/env python3
"""Write the empty construction of a C++ file's static objects: the
routine GCC writes for them returns at once, and the function that runs
it at start-up still calls it.

For a C++ file that defines objects with a constructor, GCC writes two
functions: a routine that constructs them when its arguments are 1 and
0xFFFF - initialise, at the default priority - and a function that runs
it at start-up, which hands it those two values and jumps to it:

    li r4,-1 ; li r3,1 ; clrldi r4,r4,48 ; b <routine>

When the routine is a lone return, the C form of the pair does not give
these bytes: the compiler finds the routine without effect, drops the
call, and the caller is a lone return too.  An array of objects whose
constructor is empty does give them: the routine holds a loop over the
array when the compiler decides on the call, the loop is emptied and
removed after, and the call stays.  With a single object instead of the
array, the call is dropped.

The steps, in the order they are run (every path below is the default):

    python tools/static_objects.py drafts
    python tools/verify_bodies.py --disc-only --src work/static/drafts \\
        --tsv work/static/drafts.tsv
    python tools/verify_bodies.py --disc-only --src work/static/controls/single \\
        --tsv work/static/controls/single.tsv
    python tools/static_objects.py write

* `drafts` finds the pairs on the disc: a 16-byte function of those four
  instructions whose jump reaches a lone return.  A pair is drafted when
  the caller is not claimed and the routine is either not claimed or
  claimed alone by a C file of src/text, which the new file then
  replaces.  It writes one C++ file per pair in `drafts/`, and the same
  file with one object instead of the array in `controls/single/`.
* `write` checks that the gate matched both functions of each draft and
  refused its control, and writes the files of src/text, the rows of
  src/README.md in `rows.md`, and in `replaced.json` the files of
  src/text whose function a new file now claims: those are to be removed,
  with their rows, by whoever runs the tool.

Everything but the files of src/text stays in the work directory, which
git ignores: the drafts name addresses of the game's executable.
"""

from __future__ import annotations

import argparse
import csv
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import body_text  # noqa: E402
import lift_bodies as lb  # noqa: E402
import ppu_lift  # noqa: E402
import verify_bodies as vb  # noqa: E402

DEFAULT_WORK = os.path.join(vb.ROOT, "work", "static")
# li r4,-1 ; li r3,1 ; clrldi r4,r4,48: the arguments 1 and 0xFFFF
RUN = bytes.fromhex("3880ffff" "38600001" "78840420")
BLR = 0x4E800020
ROUTINE = "_Z41__static_initialization_and_destruction_0ii"
ROUTINE_SIZE, CALLER_SIZE = 4, 16
PF_X = 1


def pairs(elf) -> list[tuple[int, int]]:
    """(routine, caller) for each caller on the disc whose jump reaches a
    lone return, in the order of their addresses."""
    out = []
    for ph in elf.program_headers():
        if not ph.is_load or not ph.flags & PF_X:
            continue
        data = elf.read_vaddr(ph.vaddr, ph.filesz)
        i = data.find(RUN)
        while i >= 0:
            if i % 4 == 0 and i + CALLER_SIZE <= len(data):
                caller = ph.vaddr + i
                word = struct.unpack_from(">I", data, i + 12)[0]
                target = ppu_lift.branch_target(word, caller + 12)
                if word >> 26 == 18 and word & 3 == 0 and \
                        ph.vaddr <= target < ph.vaddr + ph.filesz and \
                        struct.unpack_from(">I", data, target - ph.vaddr)[0] == BLR:
                    out.append((target, caller))
            i = data.find(RUN, i + 1)
    return sorted(out)


def names(routine: int) -> tuple[str, str, str]:
    """The type, the array and the caller's symbol of one file."""
    array = "objects_%X" % routine
    return "object_%X" % routine, array, "_GLOBAL__I_" + array


def code(routine: int, single: bool = False) -> str:
    kind, array, _caller = names(routine)
    return ("struct %s {\n    %s() {}\n};\n\n%s %s%s;\n"
            % (kind, kind, kind, array, "" if single else "[1]"))


def header(routine: int, caller: int, flags: str, replaces: str | None) -> str:
    W = body_text.wrap
    _kind, array, symbol = names(routine)
    flag_line = "%s %s" % (flags, vb.FUNCTION_SECTIONS)
    lines = ["/*", " * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)", " *",
             " * " + W("The construction of a C++ file's static objects, which is empty: the "
                       "routine GCC writes for them returns at once, and the function that "
                       "runs it at start-up still calls it.", 3), " *",
             " * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,",
             " *            rebuilt PPU ELF",
             " * Package  : not claimed.  " + W(
                 "The package is not run for these sources, and a match there is not claimed",
                 len(" * Package  : not claimed.  "), rest=" *            "),
             " * Symbol   : `%s`," % ROUTINE,
             " *            the routine that constructs the file's static objects",
             " * Address  : 0x%08X" % routine,
             " * Extent   : 0x%08X .. 0x%08X (%d bytes, 1 instruction)"
             % (routine, routine + ROUTINE_SIZE, ROUTINE_SIZE),
             " * Symbol   : `%s`, the function that runs it" % symbol,
             " * Address  : 0x%08X" % caller,
             " * Extent   : 0x%08X .. 0x%08X (%d bytes, 4 instructions)"
             % (caller, caller + CALLER_SIZE, CALLER_SIZE),
             " * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),",
             " *            target ppu-lv2 - the published sources of the SDK 1.9.0",
             " *            generation",
             " * Flags    : " + W(flag_line, len(" * Flags    : "), rest=" *            "),
             " * Result   : " + W("**byte-exact on the disc**, the target.  The %d bytes of "
                                  "the two functions are reproduced at their addresses."
                                  % (ROUTINE_SIZE + CALLER_SIZE),
                                  len(" * Result   : "), rest=" *            ")]
    lines += [" *", " * The proof", " * ---------", " * " + body_text.para(
        "The file is compiled once, each function in a section of its own, and linked once "
        "with each claimed function's section at its address; each function is compared "
        "with the disc's bytes:"), " *",
        " *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_%X.cpp" % routine,
        " *     disc: match: %d bytes at 0x%X" % (ROUTINE_SIZE, routine),
        " *     disc: match: %d bytes at 0x%X" % (CALLER_SIZE, caller), " *",
        " * " + body_text.para(
            "The control: the same file with a single object instead of the array.  The "
            "compiler drops the call, `%s` is a lone return, and the gate refuses it (the "
            "linked body is 4 bytes, the claim says 16)." % symbol)]
    lines += [" *", " * What the code does", " * ------------------", body_text.bullets([
        "`%s`.  It returns at once." % ROUTINE,
        "`%s`.  It hands the routine two arguments, 1 and `0xFFFF` - initialise, at the "
        "default priority - and jumps to it: the routine is the file's own, so the jump "
        "needs no `nop` after it." % symbol])]
    lines += [" *", " * The file", " * --------", " * " + body_text.para(
        "GCC writes the two functions for a C++ file that defines objects with a "
        "constructor.  Written in C, as an empty routine and a function that calls it, the "
        "pair does not give these bytes: the compiler finds the routine without effect and "
        "drops the call, and the caller is a lone return.  An array of objects whose "
        "constructor is empty gives them: the routine loops over the array when the "
        "compiler decides on the call, so the call stays; the loop, which does nothing, is "
        "removed after.  With a single object the call is dropped, as the control shows.")]
    hyp = ["The objects.  The bytes show an array of objects whose constructor is empty, "
           "and nothing more: `%s`, its type and its length are aliases, one element gives "
           "the same bytes as more, and a field changes none of them.  The array is in "
           "zeroed data, which the gate does not compare." % array,
           "The names.  `%s` is GCC's; GCC names the function that runs it after the first "
           "object the file defines, here the array, so `%s` is an alias too." % (ROUTINE, symbol),
           "The flags.  `%s` are those of the routine, matched alone before; "
           "`-ffunction-sections` places each function and changes no instruction." % flags,
           "The file.  The game's file held other code too, which these two functions do not "
           "show."]
    if replaces:
        hyp.append("The routine was claimed alone, as an empty C function, in `%s`; this "
                   "file claims it with its caller." % replaces)
    lines += [" *", " * What is still a hypothesis", " * --------------------------",
              body_text.bullets(hyp)]
    lines += [" *", " * Reopening condition", " * -------------------",
              " * The source is a match; it is promoted.  If the build's compiler or its",
              " * flags ever change, the comparison has to be run again before the bodies",
              " * are counted.", " */", ""]
    return "\n".join(lines)


def file_text(routine: int, caller: int, flags: str, replaces: str | None,
              single: bool = False) -> str:
    return header(routine, caller, flags, replaces) + "\n" + code(routine, single)


def cmd_drafts(args: argparse.Namespace) -> int:
    elf = lb.load_elf(args.disc)
    claims, _problems = vb.read_claims(args.src)
    claimed = {c.disc: c for c in claims}
    per_file = {}
    for c in claims:
        per_file[c.file] = per_file.get(c.file, 0) + 1
    sizes = {int(r["address"], 16): int(r["size"]) for r in lb.read_todo(args.todo)}
    drafts = os.path.join(args.work, "drafts")
    single = os.path.join(args.work, "controls", "single")
    lb.clear(drafts)
    lb.clear(single)
    index, why = {}, {}
    for routine, caller in pairs(elf):
        reason = None
        c = claimed.get(routine)
        if caller in claimed:
            reason = "the caller is claimed"
        elif sizes.get(caller) != CALLER_SIZE:
            reason = "the caller's extent is not 16 bytes"
        elif c is not None and (not c.file.startswith("sub_") or per_file[c.file] > 1):
            reason = "the routine is claimed by symbol or with others"
        elif c is not None and c.package is not None:
            reason = "the routine is claimed in the package"
        elif c is None and sizes.get(routine) != ROUTINE_SIZE:
            reason = "the routine's extent is not 4 bytes"
        if reason:
            why[reason] = why.get(reason, 0) + 1
            continue
        flags = (" ".join(f for f in c.flags if f not in (vb.FUNCTION_SECTIONS, "-fno-exceptions"))
                 if c is not None else ppu_lift.ALL_FLAG_SETS[0])
        replaces = c.file if c is not None else None
        name = "unit_%X" % routine
        for folder, one in ((drafts, False), (single, True)):
            with open(os.path.join(folder, name + ".cpp"), "w", encoding="utf-8",
                      newline="\n") as handle:
                handle.write(file_text(routine, caller, flags, replaces, one))
        index[name] = {"routine": routine, "caller": caller, "flags": flags,
                       "replaces": replaces}
        why["drafted"] = why.get("drafted", 0) + 1
    with open(os.path.join(args.work, "index.json"), "w", encoding="utf-8") as handle:
        json.dump(index, handle, indent=1)
    print("%d pairs drafted; %s" % (len(index), why))
    for folder in (drafts, single):
        print("next: python tools/verify_bodies.py --disc-only --src %s --tsv %s.tsv"
              % (folder, folder))
    return 0 if index else 1


def read_gate(path: str) -> dict[str, list[dict]]:
    out = {}
    if os.path.exists(path):
        with open(path, encoding="utf-8") as handle:
            for row in csv.DictReader(handle, delimiter="\t"):
                out.setdefault(row["file"], []).append(row)
    return out


def cmd_write(args: argparse.Namespace) -> int:
    with open(os.path.join(args.work, "index.json"), encoding="utf-8") as handle:
        index = json.load(handle)
    gate = read_gate(os.path.join(args.work, "drafts.tsv"))
    control = read_gate(os.path.join(args.work, "controls", "single.tsv"))
    rows, replaced, problems = [], [], []
    for name, u in sorted(index.items()):
        got = gate.get(name + ".cpp", [])
        if len(got) != 2 or not all(r["disc_result"].startswith("match") for r in got):
            problems.append("%s: the gate does not match both functions" % name)
            continue
        refused = [r for r in control.get(name + ".cpp", [])
                   if not r["disc_result"].startswith("match")]
        if not refused:
            problems.append("%s: the control is not refused" % name)
            continue
        target = os.path.join(args.src, name + ".cpp")
        if os.path.exists(target):
            problems.append("%s: the file exists in src/text" % name)
            continue
        text = file_text(u["routine"], u["caller"], u["flags"], u["replaces"])
        if any(len(line) > 79 for line in text.splitlines()):
            problems.append("%s: a line over 79 columns" % name)
            continue
        with open(target, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(text)
        rows.append("| [`text/%s.cpp`](text/%s.cpp) | the construction of a file's static "
                    "objects, empty (C++) | `0x%X`, `0x%X` | - | %d | **byte-exact on the "
                    "disc** |" % (name, name, u["routine"], u["caller"],
                                  ROUTINE_SIZE + CALLER_SIZE))
        if u["replaces"]:
            replaced.append(u["replaces"])
    for p in problems:
        print("set aside: " + p)
    with open(os.path.join(args.work, "rows.md"), "w", encoding="utf-8", newline="\n") as handle:
        handle.write("\n".join(rows) + "\n")
    with open(os.path.join(args.work, "replaced.json"), "w", encoding="utf-8") as handle:
        json.dump(sorted(replaced), handle, indent=0)
    print("%d written, %d of their functions new; %d files of src/text are replaced "
          "(replaced.json)" % (len(rows), 2 * len(rows) - len(replaced), len(replaced)))
    return 0


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("step", choices=("drafts", "write"))
    parser.add_argument("--work", default=DEFAULT_WORK, help="the work directory")
    parser.add_argument("--todo", default=lb.DEFAULT_TODO, help="the list tools/todo.py writes")
    parser.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    parser.add_argument("--src", default=vb.SRC, help="the directory of the accepted sources")
    args = parser.parse_args(argv)
    os.makedirs(args.work, exist_ok=True)
    return {"drafts": cmd_drafts, "write": cmd_write}[args.step](args)


if __name__ == "__main__":
    raise SystemExit(main())
