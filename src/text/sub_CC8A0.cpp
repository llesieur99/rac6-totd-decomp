/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_11230` and a function through a
 * pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_CC8A0`
 * Address  : 0x000CC8A0
 * Extent   : 0x000CC8A0 .. 0x000CC940 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x000CC8A0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_CC8A0.cpp
 *     disc: match: 160 bytes at 0xCC8A0
 *
 * What the code does
 * ------------------
 * It calls `sub_11230`. It tests `v2 != 0`: when it holds, it calls a
 * function through a pointer.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The frame
 * ---------
 * The code takes the address of its second argument: the compiler stores
 * it in its home, the doubleword of the caller's parameter area at 48
 * bytes plus eight for each argument before it, above the stack pointer
 * the function finds, and hands over that address.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_CC8A0_s0`, `struct sub_CC8A0_s1`, `struct sub_CC8A0_s2`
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
 * * The name.  `sub_CC8A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_CC8A0_s0;
struct sub_CC8A0_s1;
struct sub_CC8A0_s2;
struct sub_CC8A0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_CC8A0_s1 {
    char pad_0[0x54];
    struct sub_CC8A0_s0 *f_54;
};
struct sub_CC8A0_s2 {
    char pad_0[0x4];
    struct sub_CC8A0_s1 *f_4;
    char *f_8;
    char pad_c[0x4];
    float f_10;
    float f_14;
    float f_18;
};

extern "C" {
extern void sub_11230(void *, void *, float, float, float);
}

extern "C" void sub_CC8A0(struct sub_CC8A0_s2 *p0, int p1)
{
    struct sub_CC8A0_s1 *v0 = p0->f_4;
    struct sub_CC8A0_s0 *v1 = v0->f_54;
    sub_11230(v0,
              (void *)((p1 << 5) + v1->f_40),
              p0->f_10,
              p0->f_14,
              p0->f_18);
    char *v2 = p0->f_8;
    char *q0 = (char *)p0 + 0x10;
    char *q1 = (char *)p0 + 0x14;
    char *q2 = (char *)p0 + 0x18;
    if (v2 != 0) {
        ((void (*)(int *, void *, void *, void *))v2)(&p1, q0, q1, q2);
    }
}
