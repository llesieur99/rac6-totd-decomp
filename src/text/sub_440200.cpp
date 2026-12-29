/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_440200`
 * Address  : 0x00440200
 * Extent   : 0x00440200 .. 0x00440360 (352 bytes, 88 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * Callee   : `sub_251C48`, at 0x00251C48 (disc)
 * Callee   : `sub_252748`, at 0x00252748 (disc)
 * Callee   : `sub_4930C0`, at 0x004930C0 (disc)
 * Callee   : `sub_493768`, at 0x00493768 (disc)
 * Callee   : `sub_4944D8`, at 0x004944D8 (disc)
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A5520, 0x008A5524, 0x008A5528, 0x008A552C (disc),
 *            the slots of the four TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 352 bytes at
 *            0x00440200 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_440200.cpp
 *     disc: match: 352 bytes at 0x440200, and its TOC entries at 0x8A5520,
 *       0x8A5524, 0x8A5528, 0x8A552C
 *
 * What the code does
 * ------------------
 * It calls `sub_2513F8` and `sub_251C48` and `sub_252748` and
 * `sub_4930C0` and writes ten fields. It tests `r3 != -1`: when it holds,
 * it calls `sub_4944D8`. It calls `sub_4930C0`. It tests `r5 != -1`: when
 * it holds, it calls `sub_493768`. It calls `sub_51F9E0`.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_2513F8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_251C48` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_252748` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lfs f31,0x560C(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_4930C0`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_440200_s0`, `struct sub_440200_s1`,
 *   `struct sub_440200_s2`, `struct sub_440200_s3`,
 *   `struct sub_440200_s4`, `struct sub_440200_s5`,
 *   `struct sub_440200_s6`, `struct sub_440200_vec4` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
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
 * * The name.  `sub_440200` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_440200_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_440200_s0;
struct sub_440200_s1;
struct sub_440200_s2;
struct sub_440200_s3;
struct sub_440200_s4;
struct sub_440200_s5;
struct sub_440200_s6;
struct sub_440200_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_440200_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_440200_s2 {
    char pad_0[0x20];
    unsigned long long f_20;
    unsigned long long f_28;
};
struct sub_440200_s3 {
    char pad_0[0x34];
    float f_34;
};
struct sub_440200_s4 {
    char pad_0[0x54];
    struct sub_440200_s0 *f_54;
};
struct sub_440200_s5 {
    char pad_0[0x54];
    struct sub_440200_s1 *f_54;
};
struct sub_440200_s6 {
    char pad_0[0x14];
    struct sub_440200_s5 *f_14;
    char pad_18[0x178];
    float f_190;
    float f_194;
    float f_198;
    float f_19c;
    unsigned int f_1a0;
    float f_1a4;
    unsigned int f_1a8;
    char pad_1ac[0x5];
    unsigned char f_1b1;
    unsigned char f_1b2;
};

extern "C" {
extern void sub_2513F8(void *);
extern float sub_251C48(float, float);
extern void sub_252748(void *, float, int);
extern int sub_4930C0(unsigned int, int, int);
extern void sub_493768(void *, void *, float, float);
extern void sub_4944D8(void *, void *, float, float);
extern void sub_51F9E0(unsigned int);
}

extern "C" void sub_440200(struct sub_440200_s6 *p0)
{
    sub_2513F8(p0);
    struct sub_440200_s2 *v0 = (struct sub_440200_s2 *)p0->f_14;
    struct sub_440200_vec4 s0 =
        *(struct sub_440200_vec4 const *)((char *)v0 + 0x20);
    float r1 = sub_251C48(s0.x, s0.z);
    p0->f_190 = r1;
    char *q0 = (char *)p0 + 0xD0;
    p0->f_198 = 0.0f;
    p0->f_1b2 = 0;
    p0->f_1a4 = 0.0f;
    p0->f_194 = r1;
    p0->f_1b1 = 0;
    p0->f_1a0 = 0;
    p0->f_1a8 = 0;
    p0->f_19c = 0.0f;
    sub_252748(q0, 10000.0f, 0xA);
    struct sub_440200_s3 *v1 = (struct sub_440200_s3 *)p0->f_14;
    v1->f_34 = (v1->f_34 + 0.2f);
    int r3 = sub_4930C0((unsigned int)p0->f_14, 0x29, 0);
    if (r3 != -1) {
        struct sub_440200_s4 *v2 = (struct sub_440200_s4 *)p0->f_14;
        struct sub_440200_s0 *v3 = v2->f_54;
        sub_4944D8(v2, (void *)((r3 << 5) + v3->f_40), 0.0f, 1.0f);
    }
    int r5 = sub_4930C0((unsigned int)p0->f_14, 0x37, 0);
    if (r5 != -1) {
        struct sub_440200_s5 *v4 = p0->f_14;
        struct sub_440200_s1 *v5 = v4->f_54;
        sub_493768(v4, (void *)((r5 << 5) + v5->f_40), 0.0f, 1.0f);
    }
    sub_51F9E0((unsigned int)p0->f_14);
}
