/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls `sub_24F208` and `sub_252C28`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_302808`
 * Address  : 0x00302808
 * Extent   : 0x00302808 .. 0x00302890 (136 bytes, 34 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F208`, at 0x0024F208 (disc)
 * Callee   : `sub_252C28`, at 0x00252C28 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0089FFAC, 0x0089FFD4, 0x0089FFD8 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_101E8D70`, at 0x101E8D70 (disc)
 * Global   : `g_101EF910`, at 0x101EF910 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 136 bytes at
 *            0x00302808 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_302808.cpp
 *     disc: match: 136 bytes at 0x302808, and its TOC entries at 0x89FFAC,
 *       0x89FFD4, 0x89FFD8
 *
 * What the code does
 * ------------------
 * It tests `p1->f_40 != 0`: when it holds, it calls `sub_24F208` and
 * tests again.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F208` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_252C28` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lwz r9,0x8C(r2)`; they do not follow each other.  The compiler writes
 * a file's entries in the order of their first use, so other functions of
 * the game's file read the entries between them first.  The base is the
 * module descriptor's for this function - one of the disc's three - and
 * the gate checks it; each slot is the base plus a displacement of the
 * code, the `Slots` line.  The gate compiles the file to the compiler's
 * assembly, gives each entry (`.tc32`) a section of its own, and links
 * each at the slot of the `Slots` line that holds its value on the disc,
 * one slot each; the SDK's linker computes the displacements from the
 * base, which it takes 0x8000 past the start of the output's `.got`.  The
 * bytes of the entries are compared too: an entry that holds the address
 * of a global is relocated to the global, which the link places at its
 * disc address; an entry that holds a constant is the constant itself, so
 * the literal of the source is checked bit for bit.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_302808_s0`, `struct sub_302808_s1`,
 *   `struct sub_302808_s2` stand for what a pointer points to: only the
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_302808` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_302808_s0;
struct sub_302808_s1;
struct sub_302808_s2;
struct sub_302808_s0 {
    char pad_0[0x10];
    float f_10;
};
struct sub_302808_s1 {
    unsigned int f_0;
};
struct sub_302808_s2 {
    char pad_0[0x40];
    char *f_40;
};

extern "C" {
extern struct sub_302808_s0 g_101E8D70[];
extern struct sub_302808_s1 g_101EF910[];
extern unsigned char sub_24F208(void *, int);
extern void sub_252C28(void *, float);
}

extern "C" void sub_302808(int p0, struct sub_302808_s2 *p1)
{
    if (p1->f_40 != 0) {
        unsigned char r0 = sub_24F208(p1->f_40, 0x211);
        if (r0 != 0) {
            g_101EF910->f_0 = (g_101EF910->f_0 - 5);
            if (p1->f_40 != 0) {
                sub_252C28(p1->f_40, (g_101E8D70->f_10 * 5.0f));
            }
        }
    }
}
