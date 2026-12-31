# Instructions for contributors and AI agents

Read `README.md`, `PROMPT.md`, `docs/METHOD.md`, `docs/EVIDENCE.md` and
`docs/STATE.md` before changing this project.

This repository adopts the **evidence standard and source layout** of the
sibling Ratchet & Clank decompilation projects (rac1-decomp, rac2-gc-decomp,
rac5-sm-decomp, rac-sac-decomp). It does **not** adopt their compilers, their
formats or their boundaries: the PlayStation 3 executable is a PPU program,
not a MIPS one, and the retail build is stripped.

## Ten working rules

1. **Bounds and ownership.** Each replacement range has one owner, no overlaps
   or duplicate names. A compiled prefix or a next-label interval is not proof
   of a complete function. Unknown extents remain provisional and uncounted.
2. **Explicit promotion.** Count C only when the claimed body is actually
   linked at every reviewed placement and the complete-program gates pass.
   An assembly fallback preserves the baseline but earns no C credit. One
   proven zero word of linker alignment may follow a complete body, but count
   only compiled body bytes after boundary and semantic review; promote
   separately.
3. **Evidence-based profiles.** Compiler routes, options and patches require a
   measured cause, known provenance and regression controls. Do not select a
   compiler just because one sample matches. Requalify affected accepted
   bodies.
4. **Proven names and types.** Keep reference symbols stable. Descriptive
   aliases, prototypes, field sizes, offsets and signedness need evidence from
   symbols, code, callers or data. Share definitions rather than inventing
   layouts.
5. **Bounded experiments.** Change one hypothesis at a time. After three
   attempts with the same mismatch class, recover context, change approach or
   park the best source with its first difference and a concrete reopening
   condition.
6. **Original behavior.** Preserve original behavior, including bugs, in
   matching work. Do not add purposeless C tricks to steer code generation.
   Bug fixes and PC platform adaptations belong in explicitly separate work
   and earn no matching credit. This does not relax the strict
   no-instruction-assembly rule.
7. **Public hygiene.** Keep scratch directories, probes, generated lists and
   raw reports private. Index useful alternatives by function in
   `nonmatching/`. Reusable tools belong in `tools/` with tests; public text is
   English.
8. **Pure C evidence.** C/C++ evidence must come from compiler-generated
   instructions: no inline or global assembly, no fixed-register bindings, no
   raw instruction words, no artificial assembly barriers, and no edits to
   compiler output. A file-scope assembler-name label on a declaration is
   allowed solely to name a reference symbol; it must emit no instructions.
   A function that calls a routine of its own file stands in the same
   source file as that routine: a `visibility("hidden")` declaration
   does not stand in for it.
9. **Authored form, not steered codegen.** When the compiled bytes do not
   match, the answer is the *source*, not the compiler's mood. Recover the
   authentic form of the routine: where the values live, how many are live at
   once, in which order they are produced. A construct whose only purpose is
   to move a value into a different register is not accepted.  The language
   is part of the form: C++ where the disc shows the studio's file was C++,
   C where it was C (docs/COMPILER.md, the language of the game's files).
   On the disc the game's code, `0x14BF0` to `0x692C60`, is C++; Lua
   (`0x667290` to `0x690440`) and the libraries (`0x6D8F50` to
   `0x7DE27C`) are C.  A game function stays in C only when no known C++
   form gives the disc's bytes, and its file says so.
   `tools/ppu_language.py` gives the language of an address.
10. **One writer in the clone.** Only the root integrates. Agents write in
    their own directory under `work/drafts/`.

## The public text: the result, not the history of the work

Everything the repository publishes - the sources and their headers, the
documents, the tools' help, the commit messages and the pull requests -
describes the code, the measurements, the method and the tools.  It does
not tell the history of the work: no batch of the work is named,
numbered or counted, and no count is split by the batch that produced
it.  A body is described by what it is and how it is proven; a result is
dated where the date matters.  `tools/check_repository.py` refuses, in
the tracked text, the words that name such batches.

## The PS3 specifics that replace the PS2 ones

* The executable is **stripped**. There is no symbol table and no section
  name. Every function name in this project starts as a *hypothesis* and must
  be justified by the code, its callers, or a string it references.
* The PPU is a big-endian PowerPC. The compiler is Sony's PPC GCC 4.1.1
  of the **SDK 1.9.0 generation** (`CELL 4.1.2.7, RTTI`), and it is
  **buildable from published sources** - the project's first byte-exact
  body was produced with it, and `tools/compiler/` is the recipe.  One
  range of the code comes from the generation before, GCC 4.0.2, rebuilt
  by the same recipe (`docs/COMPILER.md`, "The second compiler"): a file
  names the compiler that writes it, and one GCC 4.1.1 writes too stays
  4.1.1's.  A
  patched compiler is built apart and is not the one the accepted bodies
  are proved with (rule 3).
* The target is the retail **disc** (`BCUS98127` v02.00); the package
  (`NPUA80965` v01.00) is the second build, and an accepted body is
  verified in both (see `docs/TARGET.md`).  An alias keeps the address it
  was coined on; a new alias takes the disc address, after a look in
  `config/package-to-disc.tsv`.
* The package's executable is **NPDRM-encrypted** and its decryption needs
  console key material. The decryption helper is private; the repository
  documents the scheme and points at RPCS3.
* The `nop` in the delay slot of a call is a **patch point for the
  linker**, not the compiler's decision: a call that goes through a
  TOC-adjusting stub carries `ld r2, 0x28(r1)` there. The link step is
  part of the proof, and it is measured (see `docs/ABI.md`).

## What counts as a match

After the applicable program layout, assembly baseline, function boundary and
compiler profile have been qualified, keep one authored C/C++ definition per
function in `src/`. A useful but nonmatching attempt belongs in
`nonmatching/`. Only a qualified toolchain reproducing the **complete retail
program bytes at every applicable placement** can establish a match.
Compiling successfully, matching a few instructions, or comparing masked bytes
cannot.

## Never commit

Disc images, packages, retail executables, extracted modules, instruction
listings, disassembly, assets, proprietary tools, build output, console keys
or licence files, SDK sources or headers, leaked or NDA source, and personal
paths. The `.gitignore` covers the common local locations, but review your own
diff: the guard is structural, not a substitute for reading the diff.

## Checks

Run the repository's own checks before a commit, and describe in the pull
request what was verified and what remains provisional. Checks enforce
structural invariants, not semantic truth: names, types, patch justification,
intent and original behavior still require evidence and review.

```
python3 tools/check_repository.py
python3 -m unittest discover -s tests -v
python3 tools/progress.py --check
```

The first and the third need nothing but the repository; the second
needs only the standard library.  The third checks that the counts the
documents state, and the rows of `src/README.md`, agree with the files of
`src/text`: a new body needs its row and the new counts. The first also refuses a path of one machine (a drive
letter, a home directory): paths in the repository are relative to it.
The body gate of the accepted sources runs again with
`tools/verify_bodies.py`; it needs the retail executables and the
compiler, which stay out of the repository and are given on its command
line (see `docs/GATES.md`).
