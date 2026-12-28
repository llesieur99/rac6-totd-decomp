/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_124AA8`
 * Address  : 0x00124AA8
 * Extent   : 0x00124AA8 .. 0x00124BD8 (304 bytes, 76 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00891C10 (disc), the first of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes at
 *            0x00124AA8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00891C10.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_124AA8.cpp
 *     disc: match: 304 bytes at 0x124AA8, and its TOC entries at 0x891C10
 *
 * What the code does
 * ------------------
 * It calls a function through a pointer and writes two fields. It tests
 * `v3 != 0`: when it holds, it calls `sub_11190`. It tests `t0`: when it
 * holds, it calls `sub_13310` and writes four fields; otherwise it writes
 * two fields.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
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
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f0,0x1CD8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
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
 * * The arguments of `sub_13310`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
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
 *   `struct sub_124AA8_l0`, `struct sub_124AA8_s0`,
 *   `struct sub_124AA8_s1`, `struct sub_124AA8_s2`,
 *   `struct sub_124AA8_s3`, `struct sub_124AA8_s4`,
 *   `struct sub_124AA8_s5`, `struct sub_124AA8_vec4` stand for what a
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
 * * The condition held first.  `t0` holds the tests an `if` joins as one
 *   `_Bool` before the `if` reads it; the compiler then lays out the code
 *   the tests reach as the disc does, and `a && b` written in the `if`
 *   gives other bytes, in C as in C++ (docs/COMPILER.md, a condition held
 *   in a variable).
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
 * * The name.  `sub_124AA8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_124AA8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_124AA8_l0 {
    struct sub_124AA8_vec4 f_0;
};

struct sub_124AA8_s0;
struct sub_124AA8_s1;
struct sub_124AA8_s2;
struct sub_124AA8_s3;
struct sub_124AA8_s4;
struct sub_124AA8_s5;
struct sub_124AA8_s0 {
    char pad_0[0x84];
    char *f_84;
};
struct sub_124AA8_s1 {
    struct sub_124AA8_s0 *f_0;
};
struct sub_124AA8_s2 {
    char pad_0[0x14];
    struct sub_124AA8_s4 *f_14;
    char pad_18[0xE04];
    float f_e1c;
    float f_e20;
};
struct sub_124AA8_s3 {
    char pad_0[0x30];
    struct sub_124AA8_vec4 f_30;
};
struct sub_124AA8_s4 {
    char pad_0[0x34];
    float f_34;
};
struct sub_124AA8_s5 {
    char pad_0[0x10];
    struct sub_124AA8_s2 *f_10;
    char pad_14[0xC];
    struct sub_124AA8_vec4 f_20;
    float f_30;
    float f_34;
    unsigned char f_38;
};

extern "C" {
extern unsigned char sub_11190(void *);
extern void sub_13310(struct sub_124AA8_l0 *, void *);
}

extern "C" void sub_124AA8(struct sub_124AA8_s5 *p0)
{
    struct sub_124AA8_l0 l0;
    p0->f_38 = 0;
    struct sub_124AA8_s1 *v0 = (struct sub_124AA8_s1 *)p0->f_10;
    struct sub_124AA8_s0 *v1 = v0->f_0;
    char *v2 = v1->f_84;
    ((void (*)(void *))v2)(v0);
    struct sub_124AA8_s2 *v3 = p0->f_10;
    p0->f_30 = 5.0f;
    char *q0 = (char *)v3 + 0x258;
    bool t0 = 0;
    if (v3 != 0) {
        t0 = sub_11190(q0) != 0;
    }
    if (t0) {
        struct sub_124AA8_s4 *v5 = v3->f_14;
        p0->f_34 = v5->f_34;
        v3->f_e1c = 20.0f;
        sub_13310(&l0, q0);
        p0->f_20 = l0.f_0;
        v3->f_e20 = 200.0f;
    } else {
        p0->f_34 = 0;
        struct sub_124AA8_s3 *v6 = (struct sub_124AA8_s3 *)v3->f_14;
        p0->f_20 = v6->f_30;
    }
}
