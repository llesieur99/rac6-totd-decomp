/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls `sub_250D48` and `sub_250E18`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_435308`
 * Address  : 0x00435308
 * Extent   : 0x00435308 .. 0x00435470 (360 bytes, 90 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_250D48`, at 0x00250D48 (disc)
 * Callee   : `sub_250E18`, at 0x00250E18 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A51CC, 0x008A51D0, 0x008A51D4, 0x008A51D8,
 *            0x008A51E0, 0x008A51E4 (disc),
 *            the slots of the six TOC entries it reads
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 360 bytes at
 *            0x00435308 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_435308.cpp
 *     disc: match: 360 bytes at 0x435308, and its TOC entries at 0x8A51CC,
 *       0x8A51D0, 0x8A51D4, 0x8A51D8, 0x8A51E0, 0x8A51E4
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it moves its variable on;
 * otherwise it moves its variable on. It calls `sub_250D48` and
 * `sub_250E18` and writes one field. It tests `p0->f_2c > r1`: when it
 * holds, it calls `sub_250D48`, writes one field and tests again;
 * otherwise it calls `sub_250D48`, writes one field and tests again. It
 * tests `p0->f_24 >= (p0->f_8 - 0.0002f)`: when it holds, it writes one
 * field.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_250D48` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_250E18` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads six entries of the TOC, the first time with
 * `lwz r9,0x52AC(r2)`; they do not follow each other.  The compiler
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
 * which the link places at its disc address; an entry that holds a
 * constant is the constant itself, so the literal of the source is
 * checked bit for bit.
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
 *   `struct sub_435308_s0`, `struct sub_435308_s1`,
 *   `struct sub_435308_s2` stand for what a pointer points to: only the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_435308` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_435308_s0;
struct sub_435308_s1;
struct sub_435308_s2;
struct sub_435308_s0 {
    unsigned int f_0;
};
struct sub_435308_s1 {
    unsigned int f_0;
};
struct sub_435308_s2 {
    unsigned int f_0;
    char pad_4[0x4];
    float f_8;
    char pad_c[0x4];
    float f_10;
    float f_14;
    unsigned char f_18;
    char pad_19[0x3];
    float f_1c;
    char pad_20[0x4];
    float f_24;
    float f_28;
    float f_2c;
};

extern "C" {
extern struct sub_435308_s0 g_10723AC4[];
extern struct sub_435308_s1 g_10723AC8[];
extern char g_10731DA0[];
extern float sub_250D48(void *, float, float);
extern float sub_250E18(void *, float, float, int, int);
}

extern "C" void sub_435308(struct sub_435308_s2 *p0)
{
    int x0;
    if ((int)p0->f_0 >= 0 && (int)g_10723AC4->f_0 > (int)p0->f_0) {
        x0 = ((p0->f_0 << 4) + g_10723AC8->f_0);
    } else {
        x0 = 0;
    }
    float v0 = p0->f_24;
    float r0 = sub_250D48(g_10731DA0, p0->f_28, 1.0f);
    float r1 = sub_250E18((void *)x0, v0, r0, 0, 0);
    p0->f_24 = r1;
    if (p0->f_2c > r1) {
        float v1 = p0->f_28;
        float r2 = sub_250D48(g_10731DA0, p0->f_1c, 1.0f);
        p0->f_28 = (v1 - r2);
        if ((v1 - r2) < p0->f_10) {
            p0->f_28 = p0->f_10;
        }
    } else {
        float v2 = p0->f_28;
        float r3 = sub_250D48(g_10731DA0, p0->f_1c, 1.0f);
        p0->f_28 = (v2 + r3);
        if (p0->f_14 > 0.0f && (v2 + r3) > p0->f_14) {
            p0->f_28 = p0->f_14;
        }
    }
    if (p0->f_24 >= (p0->f_8 - 0.0002f)) {
        p0->f_18 = 1;
    }
}
