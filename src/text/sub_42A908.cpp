/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_42A908`
 * Address  : 0x0042A908
 * Extent   : 0x0042A908 .. 0x0042AA48 (320 bytes, 80 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * Callee   : `sub_49E428`, at 0x0049E428 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A4DD8 (disc), the first of the four TOC entries it reads
 * Global   : `g_00843040`, at 0x00843040 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 320 bytes at
 *            0x0042A908 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A4DD8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_42A908.cpp
 *     disc: match: 320 bytes at 0x42A908, and its TOC entries at 0x8A4DD8
 *
 * What the code does
 * ------------------
 * It calls `sub_2513F8` and `sub_24F4F8`. It tests `v0->f_50 != 0xFFFF`:
 * when it holds, it calls `sub_49E428` and tests again. It writes nine
 * fields.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F4F8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_2513F8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r7,0x4EB8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes four four-byte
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
 * * The arguments of `sub_49E428`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_42A908_s0`, `struct sub_42A908_s1`,
 *   `struct sub_42A908_s2`, `struct sub_42A908_s3`,
 *   `struct sub_42A908_s4`, `struct sub_42A908_s5`,
 *   `struct sub_42A908_s6`, `struct sub_42A908_s7`,
 *   `struct sub_42A908_s8`, `struct sub_42A908_s9`,
 *   `struct sub_42A908_vec4` stand for what a pointer points to: only the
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
 * * The name.  `sub_42A908` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_42A908_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_42A908_s0;
struct sub_42A908_s1;
struct sub_42A908_s2;
struct sub_42A908_s3;
struct sub_42A908_s4;
struct sub_42A908_s5;
struct sub_42A908_s6;
struct sub_42A908_s7;
struct sub_42A908_s8;
struct sub_42A908_s9;
struct sub_42A908_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_42A908_s1 {
    unsigned int f_0;
    char pad_4[0x30];
    unsigned int f_34;
};
struct sub_42A908_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_42A908_s3 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_42A908_s4 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_42A908_s5 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_42A908_s3 *f_80;
    char pad_84[0x4];
    struct sub_42A908_s4 *f_88;
};
struct sub_42A908_s6 {
    char pad_0[0x60];
    float f_60;
};
struct sub_42A908_s7 {
    char pad_0[0x110];
    float f_110;
};
struct sub_42A908_s8 {
    char pad_0[0x30];
    struct sub_42A908_vec4 f_30;
};
struct sub_42A908_s9 {
    char pad_0[0x14];
    struct sub_42A908_s5 *f_14;
    char pad_18[0x4];
    unsigned char f_1c;
    char pad_1d[0x73];
    struct sub_42A908_vec4 f_90;
};

extern "C" {
extern char g_00843040[];
extern struct sub_42A908_s2 g_10731D00[];
extern void sub_24F4F8(unsigned int, int);
extern void sub_2513F8(void *);
extern void sub_49E428(void *, void *);
}

extern "C" void sub_42A908(struct sub_42A908_s9 *p0)
{
    sub_2513F8(p0);
    sub_24F4F8((unsigned int)p0->f_14, 0);
    struct sub_42A908_s5 *v0 = p0->f_14;
    if (v0->f_50 != 0xFFFF) {
        struct sub_42A908_s3 *v2 = v0->f_80;
        struct sub_42A908_s4 *v1 = v0->f_88;
        sub_49E428(v2, v1);
        if (v2 != 0) {
            v2->f_79 = (v2->f_79 & 0xFFFFFFF7);
        }
        if (v1 != 0) {
            v1->f_79 = (v1->f_79 & 0xFFFFFFF7);
        }
    }
    struct sub_42A908_s1 *q0 = (struct sub_42A908_s1 *)((char *)p0 + 0x20);
    struct sub_42A908_s0 *q1 = (struct sub_42A908_s0 *)((char *)p0 + 0x70);
    q0->f_34 = 0;
    q0->f_0 = (unsigned int)g_00843040;
    struct sub_42A908_s6 *v3 = (struct sub_42A908_s6 *)p0->f_14;
    v3->f_60 = 1024.0f;
    struct sub_42A908_s7 *v4 = (struct sub_42A908_s7 *)p0->f_14;
    v4->f_110 = 256.0f;
    struct sub_42A908_s8 *v5 = (struct sub_42A908_s8 *)p0->f_14;
    p0->f_90 = v5->f_30;
    p0->f_1c = 0;
    q1->f_0 = 0;
    q1->f_8 = 1;
    q1->f_4 = g_10731D00->f_b4;
}
