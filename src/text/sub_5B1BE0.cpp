/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with two tests: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5B1BE0`
 * Address  : 0x005B1BE0
 * Extent   : 0x005B1BE0 .. 0x005B1C50 (112 bytes, 28 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A80E8, 0x008A80F0 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_1064F410`, at 0x1064F410 (disc)
 * Global   : `g_1067BEA0`, at 0x1067BEA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 112 bytes at
 *            0x005B1BE0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5B1BE0.cpp
 *     disc: match: 112 bytes at 0x5B1BE0, and its TOC entries at 0x8A80E8,
 *       0x8A80F0
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it returns `out`. It tests a
 * condition: when it holds, it returns `out`. It returns a
 * `struct sub_5B1BE0_s3`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r9,-0x7D74(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The returned structure.  The function returns `struct sub_5B1BE0_s3`:
 *   GCC passes the address the caller receives it at as a hidden first
 *   argument, in `r3`, and gives that place to the local every `return`
 *   names.  It extends the address first and copies it back last, as the
 *   disc does; it extends one the function takes and returns last
 *   (docs/COMPILER.md, a structure returned in memory).  Its fields'
 *   types are those the code writes; its name is not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5B1BE0_s0`, `struct sub_5B1BE0_s1`,
 *   `struct sub_5B1BE0_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The name.  `sub_5B1BE0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5B1BE0_s0;
struct sub_5B1BE0_s1;
struct sub_5B1BE0_s2;
struct sub_5B1BE0_s3;
struct sub_5B1BE0_s0 {
    unsigned long long f_0;
};
struct sub_5B1BE0_s1 {
    unsigned int f_0;
    char pad_4[0x4];
    unsigned int f_8;
};
struct sub_5B1BE0_s2 {
    char pad_0[0x80];
    unsigned long long f_80;
    char pad_88[0x4];
    unsigned int f_8c;
};
struct sub_5B1BE0_s3 {
    unsigned long long f_0;
};

extern "C" {
extern struct sub_5B1BE0_s0 g_1064F410[];
extern struct sub_5B1BE0_s1 g_1067BEA0[];
}

extern "C" struct sub_5B1BE0_s3 sub_5B1BE0(int p1)
{
    struct sub_5B1BE0_s3 out;
    if ((p1 & 0xFFF) == 0xFFF || g_1067BEA0->f_8 <= (p1 & 0xFFF)
            || *(char *const *)((((p1 & 0xFFF) << 2)
            + g_1067BEA0->f_0)) == 0) {
        out.f_0 = g_1064F410->f_0;
        return out;
    }
    if ((*(struct sub_5B1BE0_s2 *const *)((((p1 & 0xFFF) << 2)
            + g_1067BEA0->f_0)))->f_8c != p1) {
        out.f_0 = g_1064F410->f_0;
        return out;
    }
    out.f_0 =
        (*(struct sub_5B1BE0_s2 *const *)((((p1 & 0xFFF) << 2)
                + g_1067BEA0->f_0)))->f_80;
    return out;
}
