/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_22BAA0`
 * Address  : 0x0022BAA0
 * Extent   : 0x0022BAA0 .. 0x0022BBA8 (264 bytes, 66 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11500`, at 0x00011500 (disc)
 * Callee   : `sub_12870`, at 0x00012870 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00897124, 0x00897128, 0x0089712C, 0x00897130,
 *            0x00897134 (disc),
 *            the slots of the five TOC entries it reads
 * Global   : `g_10063B30`, at 0x10063B30 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes at
 *            0x0022BAA0 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_22BAA0.cpp
 *     disc: match: 264 bytes at 0x22BAA0, and its TOC entries at 0x897124,
 *       0x897128, 0x89712C, 0x897130, 0x897134
 *
 * What the code does
 * ------------------
 * It calls `sub_11500` and passes it the pointer at 0x14 of its first
 * argument, advanced by 0x1E00. It writes 0 into the byte at 0x0 of the
 * global `g_10063B30`. It then calls `sub_12870` and passes it the result
 * of the first call. It writes seven fields, at offsets from 0x0 to 0x1B4
 * of three objects. It then calls `sub_11230` and passes it five
 * arguments: the 32-bit field at 0x4 of its first argument; the pointer
 * at 0x40 of the object pointed to by the pointer at 0x54 of the object
 * pointed to by the pointer at 0x4 of its first argument, advanced by
 * 0x9E0; the float constant 0.0; the float constant 1.0; and the float
 * constant 0.05. It then calls the function whose pointer is the 32-bit
 * field at 0x4C of the object pointed to by the pointer at 0x0 of the
 * object pointed to by the pointer at 0x40 of the object the second call
 * returns, and passes it two arguments: the 32-bit field at 0x40 of the
 * object the second call returns and the 32-bit field at 0x4 of its first
 * argument.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads five entries of the TOC, the first time with
 * `lwz r9,0x71EC(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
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
 * * The arguments of `sub_11500`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The arguments of `sub_12870`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_22BAA0_s0`, `struct sub_22BAA0_s1`,
 *   `struct sub_22BAA0_s2`, `struct sub_22BAA0_s3`,
 *   `struct sub_22BAA0_s4`, `struct sub_22BAA0_s5`,
 *   `struct sub_22BAA0_s6`, `struct sub_22BAA0_s7`,
 *   `struct sub_22BAA0_s8`, `struct sub_22BAA0_s9` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_22BAA0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_22BAA0_s0;
struct sub_22BAA0_s1;
struct sub_22BAA0_s2;
struct sub_22BAA0_s3;
struct sub_22BAA0_s4;
struct sub_22BAA0_s5;
struct sub_22BAA0_s6;
struct sub_22BAA0_s7;
struct sub_22BAA0_s8;
struct sub_22BAA0_s9;
struct sub_22BAA0_s0 {
    char pad_0[0x158];
    unsigned int f_158;
    char pad_15c[0x9];
    unsigned char f_165;
    char pad_166[0x4E];
    unsigned char f_1b4;
};
struct sub_22BAA0_s1 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_22BAA0_s2 {
    char pad_0[0x40];
    struct sub_22BAA0_s5 *f_40;
    char pad_44[0x4];
    unsigned long long f_48;
};
struct sub_22BAA0_s3 {
    unsigned char f_0;
};
struct sub_22BAA0_s4 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_22BAA0_s5 {
    struct sub_22BAA0_s6 *f_0;
};
struct sub_22BAA0_s6 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_22BAA0_s7 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_22BAA0_s8 {
    char pad_0[0x54];
    struct sub_22BAA0_s7 *f_54;
};
struct sub_22BAA0_s9 {
    char pad_0[0x4];
    struct sub_22BAA0_s8 *f_4;
    char pad_8[0xC];
    char *f_14;
    char pad_18[0x10];
    unsigned long long f_28;
};

extern "C" {
extern struct sub_22BAA0_s3 g_10063B30[];
extern struct sub_22BAA0_s4 g_10731D00[];
extern void sub_11230(void *, void *, float, float, float);
extern char *sub_11500(void *);
extern char *sub_12870(void *);
}

extern "C" void sub_22BAA0(struct sub_22BAA0_s9 *p0)
{
    char *v0 = p0->f_14;
    struct sub_22BAA0_s0 *q0 = (struct sub_22BAA0_s0 *)(v0 + 0x1E00);
    char *r0 = sub_11500(q0);
    g_10063B30->f_0 = 0;
    struct sub_22BAA0_s2 *r1 = (struct sub_22BAA0_s2 *)(sub_12870(r0));
    struct sub_22BAA0_s5 *v1 = r1->f_40;
    struct sub_22BAA0_s1 *q1 = (struct sub_22BAA0_s1 *)((char *)p0 + 0x18);
    q0->f_158 = (q0->f_158 | 1);
    q0->f_1b4 = 0;
    q0->f_165 = 0;
    p0->f_28 = r1->f_48;
    q1->f_0 = 0;
    q1->f_8 = 1;
    q1->f_4 = g_10731D00->f_b4;
    struct sub_22BAA0_s8 *v2 = p0->f_4;
    struct sub_22BAA0_s7 *v3 = v2->f_54;
    char *v4 = v3->f_40;
    char *q2 = v4 + 0x9E0;
    sub_11230(v2, q2, 0.0f, 1.0f, 0.05f);
    struct sub_22BAA0_s6 *v5 = v1->f_0;
    char *v6 = v5->f_4c;
    ((void (*)(void *, unsigned int))v6)(v1, (unsigned int)p0->f_4);
}
