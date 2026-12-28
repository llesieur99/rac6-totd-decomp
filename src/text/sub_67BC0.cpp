/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_67BC0`
 * Address  : 0x00067BC0
 * Extent   : 0x00067BC0 .. 0x00067D08 (328 bytes, 82 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 328 bytes at
 *            0x00067BC0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_67BC0.cpp
 *     disc: match: 328 bytes at 0x67BC0
 *
 * What the code does
 * ------------------
 * It writes two fields. It tests `v3->f_50 != 0xFFFF`: when it holds, it
 * calls `sub_10350` and tests again. It calls `sub_137E0` and `sub_11070`
 * and writes one field.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The frame
 * ---------
 * The local `l1` is in the frame of 304 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_10350`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The arguments of `sub_137E0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8`, `r9`, `r10` is its own.
 * * The result of `sub_11070`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The object returned.  `sub_11070` returns `struct sub_67BC0_handle`,
 *   a class of one word with a destructor of its own.  The caller hands
 *   over the address of a slot of its frame as a hidden first argument,
 *   and the compiler gives the slot of such a class the first place of
 *   the frame, as the disc has it; a plain structure's comes after the
 *   locals, in C and in C++.  The destructor is written empty, for the
 *   callers show nothing it does.  A copy constructor instead gives the
 *   same bytes; which the class has, and its name, are not known
 *   (docs/COMPILER.md, a small object returned in memory).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_67BC0_l1`, `struct sub_67BC0_s0`, `struct sub_67BC0_s1`,
 *   `struct sub_67BC0_s2`, `struct sub_67BC0_s3`, `struct sub_67BC0_s4`,
 *   `struct sub_67BC0_s5`, `struct sub_67BC0_s6`, `struct sub_67BC0_s7`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_67BC0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_67BC0_handle {
    unsigned int f_0;
    ~sub_67BC0_handle() {}
};

struct sub_67BC0_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[16];
    unsigned short f_78;
    char pad_7a[6];
} __attribute__((aligned(16)));

struct sub_67BC0_s0;
struct sub_67BC0_s1;
struct sub_67BC0_s2;
struct sub_67BC0_s3;
struct sub_67BC0_s4;
struct sub_67BC0_s5;
struct sub_67BC0_s6;
struct sub_67BC0_s7;
struct sub_67BC0_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_67BC0_s1 {
    char pad_0[0x54];
    struct sub_67BC0_s0 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_67BC0_s2 {
    char pad_0[0x118];
    unsigned long long f_118;
};
struct sub_67BC0_s3 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_67BC0_s5 *f_80;
    char pad_84[0x4];
    struct sub_67BC0_s6 *f_88;
};
struct sub_67BC0_s4 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_67BC0_s5 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_67BC0_s6 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_67BC0_s7 {
    char pad_0[0x14];
    struct sub_67BC0_s3 *f_14;
    char pad_18[0x124];
    unsigned int f_13c;
};

extern "C" {
extern void sub_10350(void *, void *);
extern struct sub_67BC0_handle sub_11070(void *);
extern void sub_137E0(void *, int);
}

extern "C" void sub_67BC0(struct sub_67BC0_s7 *p0)
{
    struct sub_67BC0_l1 l1;
    struct sub_67BC0_s1 *v0 = (struct sub_67BC0_s1 *)p0->f_14;
    struct sub_67BC0_s0 *v1 = v0->f_54;
    v0->f_118 =
        (v0->f_118
                & (~((unsigned long long)(((unsigned long long)1 << v1->f_68)
                        - 1) << 1)));
    struct sub_67BC0_s2 *v2 = (struct sub_67BC0_s2 *)p0->f_14;
    v2->f_118 = ((unsigned long long)v2->f_118 & 0xFFFFFFFFFFFFFFFEULL);
    struct sub_67BC0_s3 *v3 = p0->f_14;
    if (v3->f_50 != 0xFFFF) {
        struct sub_67BC0_s5 *v5 = v3->f_80;
        struct sub_67BC0_s6 *v4 = v3->f_88;
        sub_10350(v5, v4);
        if (v5 != 0) {
            v5->f_79 = (v5->f_79 & 0xFFFFFFF7);
        }
        if (v4 != 0) {
            v4->f_79 = (v4->f_79 & 0xFFFFFFF7);
        } else {
        }
    }
    struct sub_67BC0_s4 *v6 = (struct sub_67BC0_s4 *)p0->f_14;
    v6->f_68 = (v6->f_68 | 2);
    sub_137E0(&l1, 0x10);
    l1.f_78 = p0->f_13c;
    l1.f_0 = (unsigned int)p0->f_14;
    l1.f_64 = 1;
    sub_11070(&l1);
}
