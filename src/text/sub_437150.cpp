/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_437150`
 * Address  : 0x00437150
 * Extent   : 0x00437150 .. 0x0043725C (268 bytes, 67 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_437710`, at 0x00437710 (disc)
 * Callee   : `sub_4919F0`, at 0x004919F0 (disc)
 * Callee   : `sub_4930C0`, at 0x004930C0 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A5288, 0x008A528C, 0x008A5290 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 268 bytes at
 *            0x00437150 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_437150.cpp
 *     disc: match: 268 bytes at 0x437150, and its TOC entries at 0x8A5288,
 *       0x8A528C, 0x8A5290
 *
 * What the code does
 * ------------------
 * It calls `sub_437710` and passes it its first argument. It then calls
 * `sub_4930C0` and passes it three arguments: the 32-bit field at 0x14 of
 * its first argument; 40; and 0. It writes the result of the second call
 * into the 32-bit field at 0x5C of the object its first argument points
 * to. It then calls `sub_4919F0` and passes it a value computed from the
 * result of the second call and the 32-bit field at 0x40 of the object
 * pointed to by the pointer at 0x54 of the object pointed to by the
 * pointer at 0x14 of its first argument. It writes a value computed from
 * the pointer at 0x6 of the object the third call returns, advanced by
 * 0x-1 into the float field at 0x58 of the object its first argument
 * points to. It then calls `sub_494348` and passes it five arguments: the
 * 32-bit field at 0x14 of its first argument; a value computed from the
 * result of the second call and the 32-bit field at 0x40 of the object
 * pointed to by the pointer at 0x54 of the object pointed to by the
 * pointer at 0x14 of its first argument; the float constant 0.0; the
 * float constant 0.0; and the float constant 0.05. It writes 0 into the
 * 32-bit field at 0x0 of the member 0x44 bytes into its first argument;
 * it copies the float field at 0xB4 of the global `g_10731D00` to the
 * float field at 0x4 of the member 0x44 bytes into its first argument; it
 * writes 1 into the byte at 0x8 of the member 0x44 bytes into its first
 * argument; it writes the float constant 0.0 into the float field at 0x54
 * of the object its first argument points to.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f31,0x5370(r2)`; they follow each other, but the code first reads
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
 * * The arguments of `sub_4919F0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r8`, `r10` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_437150_s0`, `struct sub_437150_s1`,
 *   `struct sub_437150_s2`, `struct sub_437150_s3`,
 *   `struct sub_437150_s4`, `struct sub_437150_s5` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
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
 * * The name.  `sub_437150` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_437150_s0;
struct sub_437150_s1;
struct sub_437150_s2;
struct sub_437150_s3;
struct sub_437150_s4;
struct sub_437150_s5;
struct sub_437150_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_437150_s1 {
    char pad_0[0x6];
    unsigned short f_6;
};
struct sub_437150_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_437150_s3 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_437150_s4 {
    char pad_0[0x54];
    struct sub_437150_s3 *f_54;
};
struct sub_437150_s5 {
    char pad_0[0x14];
    struct sub_437150_s4 *f_14;
    char pad_18[0x3C];
    float f_54;
    float f_58;
    unsigned int f_5c;
};

extern "C" {
extern struct sub_437150_s2 g_10731D00[];
extern void sub_437710(void *);
extern char *sub_4919F0(void *);
extern unsigned int sub_4930C0(unsigned int, int, int);
extern void sub_494348(unsigned int, void *, float, float, float);
}

extern "C" void sub_437150(struct sub_437150_s5 *p0)
{
    sub_437710(p0);
    unsigned int r1 = sub_4930C0((unsigned int)p0->f_14, 0x28, 0);
    struct sub_437150_s4 *v0 = p0->f_14;
    p0->f_5c = r1;
    struct sub_437150_s3 *v1 = v0->f_54;
    unsigned int v2 = v1->f_40;
    struct sub_437150_s1 *r2 =
        (struct sub_437150_s1 *)(sub_4919F0((void *)((r1 << 5) + v2)));
    p0->f_58 = (float)(int)(r2->f_6 - 0x1);
    sub_494348((unsigned int)p0->f_14,
               (void *)((r1 << 5) + v2),
               0.0f,
               0.0f,
               0.05f);
    struct sub_437150_s0 *q0 = (struct sub_437150_s0 *)((char *)p0 + 0x44);
    p0->f_54 = 0.0f;
    q0->f_0 = 0;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
}
