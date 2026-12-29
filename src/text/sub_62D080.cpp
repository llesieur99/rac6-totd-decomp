/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_62D080`
 * Address  : 0x0062D080
 * Extent   : 0x0062D080 .. 0x0062D14C (204 bytes, 51 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6361F8`, at 0x006361F8 (disc)
 * Callee   : `sub_6BF210`, at 0x006BF210 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9514 (disc), the first of the two TOC entries it reads
 * Global   : `g_008564C8`, at 0x008564C8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 204 bytes at
 *            0x0062D080 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A9514.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_62D080.cpp
 *     disc: match: 204 bytes at 0x62D080, and its TOC entries at 0x8A9514
 *
 * What the code does
 * ------------------
 * It writes the address of the global `g_008564C8` into the 32-bit field
 * at 0x0 of the object its first argument points to; it writes 0 into the
 * 32-bit field at 0x4 of the object its first argument points to. It
 * calls `sub_6BF210` and passes it the address 0xC bytes into its first
 * argument. It writes 13 fields, at offsets from 0x4 to 0x10AC of two
 * objects. It then calls `sub_6361F8` and passes it the address 0x1498
 * bytes into its first argument. It writes eight fields, at offsets from
 * 0x1090 to 0x10AB of the object its first argument points to.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r8,-0x6948(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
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
 * * The arguments of `sub_6361F8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5` is its own.
 * * The arguments of `sub_6BF210`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_62D080_s0`, `struct sub_62D080_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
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
 * * The name.  `sub_62D080` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_62D080_s0;
struct sub_62D080_s1;
struct sub_62D080_s0 {
    char pad_0[0x4];
    unsigned char f_4;
    char pad_5[0xF];
    unsigned int f_14;
    unsigned int f_18;
};
struct sub_62D080_s1 {
    unsigned int f_0;
    unsigned int f_4;
    char pad_8[0x1048];
    unsigned int f_1050;
    unsigned int f_1054;
    unsigned int f_1058;
    unsigned int f_105c;
    unsigned int f_1060;
    unsigned int f_1064;
    unsigned int f_1068;
    unsigned int f_106c;
    char pad_1070[0x20];
    unsigned int f_1090;
    unsigned int f_1094;
    float f_1098;
    char pad_109c[0x4];
    unsigned char f_10a0;
    char pad_10a1[0x3];
    unsigned int f_10a4;
    unsigned char f_10a8;
    unsigned char f_10a9;
    char pad_10aa[0x1];
    unsigned char f_10ab;
    unsigned int f_10ac;
};

extern "C" {
extern char g_008564C8[];
extern void sub_6361F8(void *);
extern void sub_6BF210(void *);
}

extern "C" void sub_62D080(struct sub_62D080_s1 *p0)
{
    char *q0 = (char *)p0 + 0xC;
    p0->f_0 = (unsigned int)g_008564C8;
    p0->f_4 = 0;
    sub_6BF210(q0);
    struct sub_62D080_s0 *q1 = (struct sub_62D080_s0 *)((char *)p0 + 0x1074);
    char *q2 = (char *)p0 + 0x1498;
    p0->f_1050 = 0;
    p0->f_1054 = 0;
    p0->f_1058 = 0;
    p0->f_105c = 0;
    p0->f_1060 = 0;
    p0->f_1064 = 0;
    p0->f_1068 = 0;
    p0->f_106c = 0;
    q1->f_4 = 0;
    q1->f_14 = 0;
    q1->f_18 = 0xF;
    p0->f_1090 = 0;
    p0->f_10ac = 0;
    sub_6361F8(q2);
    p0->f_1094 = 0x500;
    p0->f_1098 = 1.7777778f;
    p0->f_10a0 = 0;
    p0->f_1090 = 0;
    p0->f_10a4 = 0;
    p0->f_10a8 = 1;
    p0->f_10a9 = 1;
    p0->f_10ab = 0;
}
