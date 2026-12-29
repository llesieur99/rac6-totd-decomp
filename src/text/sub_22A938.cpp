/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls nine functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_22A938`
 * Address  : 0x0022A938
 * Extent   : 0x0022A938 .. 0x0022AAD0 (408 bytes, 102 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10750`, at 0x00010750 (disc)
 * Callee   : `sub_11500`, at 0x00011500 (disc)
 * Callee   : `sub_11600`, at 0x00011600 (disc)
 * Callee   : `sub_11EA0`, at 0x00011EA0 (disc)
 * Callee   : `sub_12870`, at 0x00012870 (disc)
 * Callee   : `sub_12DF0`, at 0x00012DF0 (disc)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_13D50`, at 0x00013D50 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008970B4, 0x008970B8, 0x008970BC, 0x008970C0,
 *            0x008970C4, 0x008970C8 (disc),
 *            the slots of the six TOC entries it reads
 * Global   : `g_10060AB8`, at 0x10060AB8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 408 bytes at
 *            0x0022A938 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_22A938.cpp
 *     disc: match: 408 bytes at 0x22A938, and its TOC entries at 0x8970B4,
 *       0x8970B8, 0x8970BC, 0x8970C0, 0x8970C4, 0x8970C8
 *
 * What the code does
 * ------------------
 * It calls `sub_11500` and `sub_12870` and `sub_10750` and a function
 * through a pointer and `sub_134C0` and `sub_13D50` and `sub_11EA0` and
 * `sub_12DF0` and `sub_11600` and writes eleven fields.
 *
 * The extent
 * ----------
 * A frame and nine calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads six entries of the TOC, the first time with
 * `lwz r11,0x717C(r2)`; they follow each other, but the code first reads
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
 * * The arguments of `sub_11600`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5` is its own.
 * * The arguments of `sub_12DF0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_22A938_s0`, `struct sub_22A938_s1`,
 *   `struct sub_22A938_s10`, `struct sub_22A938_s11`,
 *   `struct sub_22A938_s12`, `struct sub_22A938_s2`,
 *   `struct sub_22A938_s3`, `struct sub_22A938_s4`,
 *   `struct sub_22A938_s5`, `struct sub_22A938_s6`,
 *   `struct sub_22A938_s7`, `struct sub_22A938_s8`,
 *   `struct sub_22A938_s9` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_22A938` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_22A938_s0;
struct sub_22A938_s1;
struct sub_22A938_s10;
struct sub_22A938_s11;
struct sub_22A938_s12;
struct sub_22A938_s2;
struct sub_22A938_s3;
struct sub_22A938_s4;
struct sub_22A938_s5;
struct sub_22A938_s6;
struct sub_22A938_s7;
struct sub_22A938_s8;
struct sub_22A938_s9;
struct sub_22A938_s0 {
    char pad_0[0x158];
    unsigned int f_158;
};
struct sub_22A938_s1 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_22A938_s10 {
    char pad_0[0x1DF1];
    unsigned char f_1df1;
};
struct sub_22A938_s11 {
    char pad_0[0x54];
    struct sub_22A938_s8 *f_54;
};
struct sub_22A938_s12 {
    char pad_0[0x4];
    struct sub_22A938_s11 *f_4;
    char pad_8[0xC];
    char *f_14;
    char pad_18[0x58];
    unsigned int f_70;
    float f_74;
};
struct sub_22A938_s2 {
    unsigned int f_0;
    unsigned int f_4;
    char pad_8[0x3C];
    unsigned int f_44;
    float f_48;
};
struct sub_22A938_s3 {
    char pad_0[0x40];
    struct sub_22A938_s5 *f_40;
    char pad_44[0x20];
    unsigned int f_64;
};
struct sub_22A938_s4 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_22A938_s5 {
    struct sub_22A938_s6 *f_0;
};
struct sub_22A938_s6 {
    char pad_0[0x48];
    char *f_48;
};
struct sub_22A938_s7 {
    char pad_0[0x60];
    char *f_60;
};
struct sub_22A938_s8 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_22A938_s9 {
    struct sub_22A938_s7 *f_0;
};

extern "C" {
extern char g_10060AB8[];
extern struct sub_22A938_s4 g_10731D00[];
extern void sub_10750(void *, unsigned int, float, float);
extern char *sub_11500(void *);
extern void sub_11600(void *);
extern void sub_11EA0(void *);
extern char *sub_12870(void *);
extern unsigned int sub_12DF0(unsigned int);
extern char *sub_134C0(unsigned int);
extern void sub_13D50(void *, int, int, float, int);
}

extern "C" void sub_22A938(struct sub_22A938_s12 *p0)
{
    char *v0 = p0->f_14;
    struct sub_22A938_s0 *q0 = (struct sub_22A938_s0 *)(v0 + 0x1E00);
    struct sub_22A938_s2 *q1 = (struct sub_22A938_s2 *)((char *)p0 + 0x18);
    char *r0 = sub_11500(q0);
    struct sub_22A938_s3 *r1 = (struct sub_22A938_s3 *)(sub_12870(r0));
    struct sub_22A938_s1 *q2 = (struct sub_22A938_s1 *)((char *)p0 + 0x64);
    struct sub_22A938_s5 *v1 = r1->f_40;
    q2->f_8 = 1;
    q2->f_0 = 0;
    float v2 = g_10731D00->f_b4;
    q2->f_4 = v2;
    struct sub_22A938_s11 *v3 = p0->f_4;
    unsigned int v4 = r1->f_64;
    p0->f_74 = 0.0f;
    p0->f_70 = v4;
    struct sub_22A938_s8 *v5 = v3->f_54;
    unsigned int v6 = v5->f_40;
    sub_10750(v3, v6, 0.0f, 1.0f);
    struct sub_22A938_s9 *v7 = (struct sub_22A938_s9 *)p0->f_14;
    struct sub_22A938_s7 *v8 = v7->f_0;
    char *v9 = v8->f_60;
    ((void (*)(void *))v9)(v7);
    unsigned int v10 = (unsigned int)p0->f_14;
    char *r4 = sub_134C0(v10);
    sub_13D50(r4, 5, 0, 2.0f, 0);
    struct sub_22A938_s6 *v11 = v1->f_0;
    unsigned int v12 = (unsigned int)p0->f_4;
    char *v13 = v11->f_48;
    ((void (*)(void *, unsigned int))v13)(v1, v12);
    sub_11EA0(q0);
    unsigned int v14 = q0->f_158;
    q0->f_158 = (v14 | 1);
    unsigned int v15 = (unsigned int)p0->f_14;
    unsigned int r8 = sub_12DF0(v15);
    q1->f_48 = 20.0f;
    q1->f_4 = r8;
    q1->f_0 = (unsigned int)g_10060AB8;
    q1->f_44 = -1;
    sub_11600(q1);
    struct sub_22A938_s10 *v16 = (struct sub_22A938_s10 *)p0->f_14;
    v16->f_1df1 = 0;
}
