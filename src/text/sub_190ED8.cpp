/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_190ED8`
 * Address  : 0x00190ED8
 * Extent   : 0x00190ED8 .. 0x00191058 (384 bytes, 96 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 384 bytes at
 *            0x00190ED8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_190ED8.cpp
 *     disc: match: 384 bytes at 0x190ED8
 *
 * What the code does
 * ------------------
 * It tests `p1 != 0`: when it holds, it tests again; otherwise it tests
 * again.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The frame
 * ---------
 * The local `l2` is in the frame of 288 bytes, above the 112 bytes it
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
 * * The arguments of `sub_103E0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r9`, `r10` is its own.
 * * The object returned.  `sub_11070` returns `struct sub_190ED8_handle`,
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
 *   `struct sub_190ED8_l2`, `struct sub_190ED8_s0` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_190ED8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_190ED8_handle {
    unsigned int f_0;
    ~sub_190ED8_handle() {}
};

struct sub_190ED8_l2 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[16];
    unsigned short f_78;
    char pad_7a[4];
    unsigned char f_7e;
    char pad_7f[1];
} __attribute__((aligned(16)));

struct sub_190ED8_s0;
struct sub_190ED8_s0 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x62C];
    unsigned int f_644;
    unsigned int f_648;
    char pad_64c[0x264];
    unsigned int f_8b0;
    char pad_8b4[0x1C];
    float f_8d0;
};

extern "C" {
extern void sub_103E0(void *, int);
extern struct sub_190ED8_handle sub_11070(void *);
extern void sub_137E0(void *, int);
}

extern "C" void sub_190ED8(struct sub_190ED8_s0 *p0, int p1)
{
    struct sub_190ED8_l2 l2;
    if (p1 != 0) {
        char *q0 = (char *)p0 + 0x644;
        if ((p0->f_8b0 & 0x40) == 0) {
            p0->f_8b0 = (p0->f_8b0 | 0x40);
            p0->f_8d0 = 0.0f;
            sub_103E0(q0, 0);
            sub_137E0(&l2, 0x83);
            l2.f_78 = 1;
            l2.f_7e = 1;
            l2.f_0 = p0->f_14;
            l2.f_64 = 1;
            p0->f_648 = sub_11070(&l2).f_0;
        }
    } else {
        char *q1 = (char *)p0 + 0x648;
        if ((p0->f_8b0 & 0x40) != 0) {
            p0->f_8b0 = (p0->f_8b0 & 0xFFFFFFBF);
            sub_103E0(q1, 0);
            sub_137E0(&l2, 0x83);
            l2.f_78 = p1;
            l2.f_7e = 1;
            l2.f_0 = p0->f_14;
            l2.f_64 = 1;
            p0->f_644 = sub_11070(&l2).f_0;
        }
    }
}
