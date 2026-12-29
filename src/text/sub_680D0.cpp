/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_69998` and `sub_69D60`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_680D0`
 * Address  : 0x000680D0
 * Extent   : 0x000680D0 .. 0x00068170 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_69998`, at 0x00069998 (disc)
 * Callee   : `sub_69D60`, at 0x00069D60 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0088A98C, 0x0088A9A0 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_101B0038`, at 0x101B0038 (disc)
 * Global   : `g_101B8798`, at 0x101B8798 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x000680D0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_680D0.cpp
 *     disc: match: 160 bytes at 0x680D0, and its TOC entries at 0x88A98C,
 *       0x88A9A0
 *
 * What the code does
 * ------------------
 * It calls `sub_69998`. It tests `r0 != 0`: when it holds, it calls
 * `sub_69D60` and returns `out`. It returns a `struct sub_680D0_s2`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r29,-0x5598(r2)`; they do not follow each other.  The compiler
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
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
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
 * * The returned structure.  The function returns `struct sub_680D0_s2`:
 *   GCC passes the address the caller receives it at as a hidden first
 *   argument, in `r3`, and gives that place to the local every `return`
 *   names.  It extends the address first and copies it back last, as the
 *   disc does; it extends one the function takes and returns last
 *   (docs/COMPILER.md, a structure returned in memory).  Its fields'
 *   types are those the code writes; its name is not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_680D0_s0`, `struct sub_680D0_s1` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_680D0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_680D0_s0;
struct sub_680D0_s1;
struct sub_680D0_s2;
struct sub_680D0_s0 {
    char pad_0[0x2130];
    unsigned long long f_2130;
};
struct sub_680D0_s1 {
    unsigned long long f_0;
};
struct sub_680D0_s2 {
    unsigned long long f_0;
};

extern "C" {
extern struct sub_680D0_s1 g_101B0038[];
extern char g_101B8798[];
extern char *sub_69998(void *);
extern void sub_69D60(void *, void *);
}

extern "C" struct sub_680D0_s2 sub_680D0(void)
{
    struct sub_680D0_s2 out;
    struct sub_680D0_s0 *r0 = (struct sub_680D0_s0 *)(sub_69998(g_101B8798));
    if (r0 != 0) {
        sub_69D60(g_101B8798, r0);
        out.f_0 = r0->f_2130;
        return out;
    }
    out.f_0 = g_101B0038->f_0;
    return out;
}
