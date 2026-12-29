/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_63EE28`
 * Address  : 0x0063EE28
 * Extent   : 0x0063EE28 .. 0x0063EF40 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E510`, at 0x0059E510 (disc)
 * Callee   : `sub_59E5F0`, at 0x0059E5F0 (disc)
 * Callee   : `sub_640DE8`, at 0x00640DE8 (disc)
 * Callee   : `sub_640FC0`, at 0x00640FC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x0063EE28 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_63EE28.cpp
 *     disc: match: 280 bytes at 0x63EE28
 *
 * What the code does
 * ------------------
 * It tests `v0 != 0`: when it holds, it calls `sub_59E510`. It tests
 * `p5->f_14 != 0`: when it holds, it calls `sub_640FC0`. It calls
 * `sub_59E5F0`. It tests `v2 != 0`: when it holds, it writes one field.
 * It tests `p5->f_14 != 0`: when it holds, it calls `sub_640DE8`. It
 * returns a `struct sub_63EE28_s3`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_59E510` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_59E5F0` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 192 bytes, above the 112 bytes it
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
 * * The arguments of `sub_59E510`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r9` is its own.
 * * The arguments of `sub_640DE8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6` is its own.
 * * The returned structure.  The function returns `struct sub_63EE28_s3`:
 *   GCC passes the address the caller receives it at as a hidden first
 *   argument, in `r3`, and gives that place to the local every `return`
 *   names.  It extends the address first and copies it back last, as the
 *   disc does; it extends one the function takes and returns last
 *   (docs/COMPILER.md, a structure returned in memory).  Its fields'
 *   types are those the code writes; its name is not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_63EE28_s0`, `struct sub_63EE28_s1`,
 *   `struct sub_63EE28_s2`, `struct sub_63EE28_s4` stand for what a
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_63EE28` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_63EE28_s0;
struct sub_63EE28_s1;
struct sub_63EE28_s2;
struct sub_63EE28_s3;
struct sub_63EE28_s4;
struct sub_63EE28_s0 {
    char pad_0[0x80];
    unsigned int f_80;
};
struct sub_63EE28_s1 {
    char pad_0[0x88];
    unsigned int f_88;
};
struct sub_63EE28_s2 {
    unsigned int f_0;
};
struct sub_63EE28_s3 {
    unsigned int f_0;
};
struct sub_63EE28_s4 {
    char pad_0[0x4];
    struct sub_63EE28_s2 *f_4;
    char pad_8[0x8];
    struct sub_63EE28_s1 *f_10;
    char *f_14;
    unsigned int f_18;
    char pad_1c[0x4];
    unsigned int f_20;
    char pad_24[0x1];
    unsigned char f_25;
};

extern "C" {
extern void sub_59E510(unsigned int);
extern void sub_59E5F0(unsigned int *,
                       unsigned char,
                       void *,
                       void *,
                       void *,
                       void *,
                       unsigned int,
                       unsigned int,
                       int);
extern void sub_640DE8(void *);
extern void sub_640FC0(void *);
}

extern "C" struct sub_63EE28_s3 sub_63EE28(char *p1,
                                           char *p2,
                                           char *p3,
                                           char *p4,
                                           struct sub_63EE28_s4 *p5)
{
    struct sub_63EE28_s3 out;
    unsigned int l0;
    struct sub_63EE28_s0 *v0 = (struct sub_63EE28_s0 *)p5->f_10;
    if (v0 != 0) {
        sub_59E510(v0->f_80);
        struct sub_63EE28_s1 *v1 = p5->f_10;
        sub_59E510(v1->f_88);
    }
    if (p5->f_14 != 0) {
        sub_640FC0(p5->f_14);
    }
    sub_59E5F0(&l0, p5->f_25, p1, p2, p3, p4, p5->f_18, p5->f_20, 0);
    struct sub_63EE28_s2 *v2 = p5->f_4;
    unsigned int v3 = l0;
    if (v2 != 0) {
        v2->f_0 = ((v3 & 0xFFF80000) | 1);
    }
    if (p5->f_14 != 0) {
        sub_640DE8(p5->f_14);
    }
    out.f_0 = v3;
    return out;
}
