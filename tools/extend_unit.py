"""Screen new callers in a translation unit that already owns several functions.

    python tools/extend_unit.py unit_276CE8.cpp --listing LISTING --work DIR \
        --disc ELF --cell CELL --max-bytes 200 --forms 52

The listing is the private disasm.json from lift_bodies. The output is
a private set of C candidates, observations, object comparisons and a
combined draft, in the unit's language: a C++ unit is read as the C of the
same statements. Reconcile external types and recheck all sections together
with verify_bodies before replacing the source.
"""
from __future__ import annotations

import argparse
from dataclasses import asdict
import json
import os
from pathlib import Path
import re

import body_text
import lift_bodies
import ppu_branch
import ppu_callers
import ppu_cxx
import ppu_lift
import ppu_refine
import ppu_screen
import unit_bodies
import verify_bodies as vb


def owner(text, claims):
    """An existing unit, read as C, with one common, reproducible compiler
    profile."""
    if (len(claims) < 2 or any(c.symbol != "sub_%X" % c.disc or c.package is not None
                               or c.flags != claims[0].flags or c.file_toc or c.bss
                               for c in claims)):
        raise ValueError("expected a disc-only C unit with named sections and a common profile")
    code = text.partition("*/")[2]
    pointers = set()
    for c in claims:
        prototype = unit_bodies.definition(c.symbol, code)
        if prototype.partition(c.symbol)[0].rstrip().endswith("*"):
            pointers.add(c.disc)
    flags = unit_bodies.flag_text(claims[0].flags)
    if flags not in ppu_lift.ALL_FLAG_SETS:
        raise ValueError("unsupported compiler profile")
    return code, pointers, flags


def bind(code, addresses):
    """Remove only declarations backed by definitions in this unit."""
    for a in sorted(addresses):
        token = "{callee:%X}" % a
        if token not in code:
            continue
        decl = r"^extern [^;\n]*" + re.escape(token) + r"\([^;\n]*;\n"
        code, count = re.subn(decl, "", code, flags=re.M)
        if count != 1:
            return None
        code = code.replace(token, "sub_%X" % a)
    return code


def local_targets(a, rows):
    for i, (word, _) in enumerate(rows[:-1]):
        if word & 0xfc000003 == 0x48000001 and rows[i+1][0] not in (
                ppu_lift.NOP_WORD, ppu_lift.TOC_RESTORE_WORD):
            yield ppu_lift.branch_target(word, a + 4*i)


def draft(prefix, members, winners, occupied, paired):
    """Combine compatible callers without editing a single old definition.

    A caller needing a new TOC entry or a conflicting prototype remains
    in the report for review. Do not extend a package claim by accident.
    """
    first = members[0]
    declarations = {}
    pattern = re.compile(r"^extern [^;]*?\b(sub_[0-9A-F]+)\([^;]*;", re.M)
    for match in pattern.finditer(prefix):
        declarations[match[1]] = " ".join(match[0].split())
    ranges = [(c.disc, c.disc + c.size) for c in occupied]
    symbols = [(c.symbol, c.disc, c.size) for c in members]
    callees = {name: addresses[0] for name, addresses in first.callees.items()}
    bodies, refused = [], {}
    for key, m in sorted(winners.items(), key=lambda kv: int(kv[0], 16)):
        addr = int(key, 16)
        size = m["size"] + m["padding"]
        if addr in paired or any(addr < end and addr + size > start for start, end in ranges):
            refused[key] = "overlap or package placement"
            continue
        if m["slots"] or ppu_lift.HIDDEN in m["code"] or re.search(r"\bg_[0-9A-F]{8}\b", m["code"]):
            refused[key] = "new data or unresolved local calls"
            continue
        symbol = "sub_%X" % addr
        text = re.sub(r"\{callee:([0-9A-F]+)\}", r"sub_\1", m["code"]).replace("{fn}", symbol)
        external = {x[1]: " ".join(x[0].split()) for x in pattern.finditer(text)}
        if (symbol in callees or any(declarations.get(k, proto) != proto
                                      for k, proto in external.items())):
            refused[key] = "prototype needs review"
            continue
        for alias in external:
            callees[alias] = int(alias[4:], 16)
        declarations.update(external)
        ranges.append((addr, addr + size))
        symbols.append((symbol, addr, size))
        bodies.append(text.strip())
    if not bodies:
        return None, refused
    lines = ["/*", " * Draft. Verify the complete unit before accepting any additions."]
    for name, at, size in symbols:
        lines += [f" * Symbol   : `{name}`", " * Address  : 0x%08X" % at,
                  " * Extent   : 0x%08X .. 0x%08X (%d bytes)" % (at, at + size, size)]
    if first.toc:
        lines.append(" * TOC      : 0x%08X (disc)" % first.toc["disc"])
        if first.slots:
            listed = body_text.slot_list(first.slots["disc"], len(" * Slots    : "))
            lines += [" * Slots    : " + listed[0]] + listed[1:]
            lines[-1] += " (disc)"
        else:
            lines.append(" * Slot     : 0x%08X (disc)" % first.slot["disc"])
    if first.strings:
        lines.append(" * Strings  : 0x%08X (disc)" % first.strings["disc"])
    for name, at in sorted(callees.items()):
        role = "Global" if name.startswith("g_") else "Callee"
        lines.append(f" * {role:<9}: `{name}`, at 0x{at:08X} (disc)")
    for name, (location, descriptor) in first.descriptors.items():
        lines.append(f" * Function : `{name}`, at 0x{location:08X} (disc), "
                     f"its descriptor at 0x{descriptor:08X}")
    lines += [" * Flags    : " + " ".join(first.flags), " */", prefix, *bodies, ""]
    return "\n".join(lines), refused


def in_cplusplus(text):
    """The draft of a C++ unit in its language; None when a statement of it
    is not read."""
    head, sep, code = text.partition("*/")
    code = ppu_cxx.cplusplus(ppu_cxx.unfolded(code))
    return code and head + sep + ppu_cxx.conditions(code)


def screen(forms, sizes, flags, prefix, elf, args):
    candidates = [(a, key, flags, z) for (a, key), z in forms.items()]
    if not candidates:
        return {}
    pads = {}
    results = ppu_screen.screen(candidates, elf, sizes, str(args.work), args.cell,
                                args.docker, batch=150, detail=True, pads=pads, prefix=prefix)
    best = {}
    for (a, key), result in results.items():
        if result is None:
            continue
        matched, body, relocs = result
        delta = ppu_refine.measure(a, elf.read_vaddr(a, sizes[a]), body, relocs)
        if a not in best or delta.rank() < best[a][0].rank():
            best[a] = delta, key, forms[a, key], matched, pads[a, key]
    return best


def main(argv=None):
    p = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    p.add_argument("unit", help="an accepted file of several functions under --src")
    p.add_argument("--src", type=Path, default=Path(vb.SRC))
    p.add_argument("--disc", default=os.environ.get("RAC6_DISC_ELF", vb.DEFAULT_ELF["disc"]))
    p.add_argument("--cell", default=os.environ.get("RAC6_CELL"))
    p.add_argument("--docker", default=os.environ.get("RAC6_DOCKER_IMAGE"))
    p.add_argument("--listing", required=True, type=Path)
    p.add_argument("--work", required=True, type=Path)
    p.add_argument("--max-bytes", type=int, help="select functions up to this size")
    p.add_argument("--forms", type=int, help="maximum initial distinct C forms per caller")
    args = p.parse_args(argv)
    if not args.cell or args.work.exists() or not args.unit.endswith((".c", ".cpp")):
        p.error("supply a source file, a compiler root and a fresh work directory")
    if any(n is not None and n < 1 for n in (args.forms, args.max_bytes)):
        p.error("--forms and --max-bytes must be positive")
    claims, errors = vb.read_claims(str(args.src))
    if errors:
        p.error(errors[0])
    members = [c for c in claims if c.file == args.unit]
    if not members:
        p.error("the requested unit has no claims under --src")
    text = lift_bodies.read_as_c(str(args.src / args.unit))
    if text is None:
        p.error("the unit holds what C does not have")
    try:
        prefix, pointers, flags = owner(text, members)
    except ValueError as exc:
        p.error(str(exc))
    taken = {c.disc for c in claims}
    known = {c.disc for c in members}
    elf = lift_bodies.load_elf(args.disc)
    target = ppu_lift.Target(elf)
    listing = json.loads(args.listing.read_text(encoding="utf-8"))
    listing = {"%X" % int(k, 16): v for k, v in listing.items()}
    target.measure(listing)
    facts = ppu_callers.Callers()
    functions, sizes, rejected = {}, {}, {}
    args.work.mkdir(parents=True)
    for k, rows in listing.items():
        a = int(k, 16)
        size = 4 * len(rows)
        if a in taken or (args.max_bytes and size > args.max_bytes):
            continue
        local = set(local_targets(a, rows))
        if not local.intersection(known):
            continue
        if not local <= known:
            rejected[k] = "another local callee"
            continue
        if elf.read_vaddr(a, size) != b"".join(w.to_bytes(4, "big") for w, _ in rows):
            raise ValueError("listing differs from the executable at " + k)
        try:
            fn = ppu_branch.Function(rows, a, target)
        except (ppu_lift.Unknown, ValueError, IndexError, KeyError) as exc:
            rejected[k] = str(exc)
            continue
        if fn.file_toc is not None:
            rejected[k] = "private file TOC"
            continue
        facts.observe(fn)
        functions[a], sizes[a] = fn, size

    parameters = facts.pointer_parameters(pointers)
    views = "\n".join(facts.view(a) for a in sorted(pointers) if a in facts.fields)
    (args.work / "views.h").write_text(views, encoding="utf-8", newline="\n")
    evidence = {"fields": {"%X" % a: facts.layout(a) for a in sorted(known) if a in facts.fields},
                "parameters": {"%X/%d" % k: v for k, v in sorted(parameters.items())}}
    winners, diagnostics = {}, {}
    ordered = sorted(functions, key=lambda a: (sizes[a], a))
    for start in range(0, len(ordered), 16):
        forms = {}
        for a in ordered[start:start+16]:
            _fn, variants = ppu_branch.lift_variants(listing["%X" % a], a, target)
            seen = set()
            for i, (key, _flags, code) in enumerate(variants):
                if code in seen:
                    continue
                seen.add(code)
                if args.forms and len(seen) > args.forms:
                    break
                bound = bind(code, known)
                if bound:
                    forms[a, "%d|%s" % (i, key)] = bound
        best = screen(forms, sizes, flags, prefix, elf, args)
        for a in ordered[start:start+16]:
            if a not in best:
                rejected["%X" % a] = "no compilable form"
        retries = {}
        for a, (delta, key, code, match, pad) in best.items():
            diagnostics["%X" % a] = {"initial": asdict(delta), "key": key}
            if not match:
                revised = ppu_refine.forward_pointer(code, a, functions[a], delta, pointers, parameters)
                if revised:
                    retries[a, key + "|pointer"] = revised
        for a, value in screen(retries, sizes, flags, prefix, elf, args).items():
            diagnostics["%X" % a]["retry"] = asdict(value[0])
            if value[0].rank() < best[a][0].rank():
                best[a] = value
        for a, (delta, key, code, match, pad) in best.items():
            if match and (not pad or elf.read_vaddr(a + sizes[a], pad) ==
                          lift_bodies.NOP_BYTES * (pad // 4)):
                winners["%X" % a] = dict(key=key, code=code, flags=flags, padding=pad,
                                          size=sizes[a], slots=functions[a].slots)
            elif match:
                rejected["%X" % a] = "section alignment differs"
        print("%d callers screened, %d candidates" %
              (min(start + 16, len(ordered)), len(winners)), flush=True)
    combined, review = draft(prefix, members, winners, claims, lift_bodies.read_table())
    if combined:
        folder = args.work / "drafts"
        folder.mkdir()
        name = args.unit
        if name.endswith(".cpp"):
            code = in_cplusplus(combined)
            combined = code or combined
            name = name if code else name[:-2]
        (folder / name).write_text(combined, encoding="utf-8", newline="\n")
    for name, data in (("candidates", winners), ("evidence", evidence), ("review", review),
                       ("deltas", diagnostics), ("rejected", rejected)):
        (args.work / (name + ".json")).write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
