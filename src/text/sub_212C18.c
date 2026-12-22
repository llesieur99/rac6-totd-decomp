/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00212C18
 * Extent   : 0x00212C18 .. 0x00212D34 (284 bytes, 71 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_12030`, at 0x00012030 (disc)
 * Callee   : `sub_12130`, at 0x00012130 (disc)
 * Callee   : `sub_13480`, at 0x00013480 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00896910 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 284 bytes at
 *            0x00212C18 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00896910.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_212C18.c
 *     disc: match: 284 bytes at 0x212C18, and its TOC entries at 0x896910
 *
 * What the code does
 * ------------------
 * It tests `v0 != 0`: when it holds, it calls `sub_13480` and `sub_12130`
 * and `sub_103E0` and `sub_137E0` and `sub_11070` and a function through
 * a pointer, writes one field and tests again.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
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
 * The function reads one entry of the TOC, the first time with
 * `lfs f0,0x69D8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The locals `l0`, `l1` and `l2` are in the frame of 288 bytes, above the
 * 112 bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_11070`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The arguments of `sub_12130`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The arguments of `sub_137E0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_212C18_l2`, `struct sub_212C18_s0`,
 *   `struct sub_212C18_s1`, `struct sub_212C18_s2`,
 *   `struct sub_212C18_s3`, `struct sub_212C18_s4`,
 *   `struct sub_212C18_s5`, `struct sub_212C18_s6`,
 *   `struct sub_212C18_s7`, `struct sub_212C18_s8` stand for what a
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
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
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
 * * The name.  `sub_212C18` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_212C18_l2 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_212C18_s0;
struct sub_212C18_s1;
struct sub_212C18_s2;
struct sub_212C18_s3;
struct sub_212C18_s4;
struct sub_212C18_s5;
struct sub_212C18_s6;
struct sub_212C18_s7;
struct sub_212C18_s8;
struct sub_212C18_s0 {
    char pad_0[0x5C];
    float f_5c;
};
struct sub_212C18_s1 {
    char pad_0[0x18];
    char *f_18;
};
struct sub_212C18_s2 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_212C18_s3 {
    struct sub_212C18_s1 *f_0;
};
struct sub_212C18_s4 {
    char pad_0[0x48];
    unsigned long long f_48;
};
struct sub_212C18_s5 {
    char pad_0[0x40];
    struct sub_212C18_s2 *f_40;
};
struct sub_212C18_s6 {
    char pad_0[0x40];
    struct sub_212C18_s3 *f_40;
};
struct sub_212C18_s7 {
    char pad_0[0x90];
    unsigned int f_90;
};
struct sub_212C18_s8 {
    char pad_0[0x4];
    struct sub_212C18_s7 *f_4;
    char pad_8[0xF8];
    struct sub_212C18_s6 *f_100;
};

extern void sub_103E0(char *, int);
extern void sub_11070(char *, char *);
extern char *sub_12030(char *);
extern void sub_12130(char *, unsigned long long *);
extern char *sub_13480(char *);
extern void sub_137E0(char *, int);

void sub_212C18(struct sub_212C18_s8 *p0)
{
    char l0[8];
    unsigned long long l1;
    struct sub_212C18_l2 l2;
    unsigned int v0 = p0->f_100;
    if (v0 != 0) {
        char *r0 = sub_13480(v0);
        if (r0 != 0) {
            struct sub_212C18_s0 *r1 = sub_12030(r0);
            r1->f_5c = 0.008333334f;
        }
        struct sub_212C18_s7 *v1 = p0->f_4;
        struct sub_212C18_s4 *v2 = p0->f_100;
        unsigned int v3 = v1->f_90;
        unsigned long long v4 = v2->f_48;
        l1 = v4;
        sub_12130(v3, &l1);
        char *q0 = (char *)p0 + 0x168;
        sub_103E0(q0, 0);
        struct sub_212C18_s5 *v5 = p0->f_100;
        struct sub_212C18_s2 *v6 = v5->f_40;
        sub_137E0(&l2, 0x27);
        unsigned int v7 = v6->f_14;
        l2.f_64 = 1;
        l2.f_0 = v7;
        sub_11070(l0, &l2);
        struct sub_212C18_s6 *v8 = p0->f_100;
        struct sub_212C18_s3 *v9 = v8->f_40;
        struct sub_212C18_s1 *v10 = v9->f_0;
        char *v11 = v10->f_18;
        ((void (*)(char *))v11)(v9);
        p0->f_100 = 0;
    }
}
