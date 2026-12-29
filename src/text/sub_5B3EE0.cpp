/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5B3EE0`
 * Address  : 0x005B3EE0
 * Extent   : 0x005B3EE0 .. 0x005B3F80 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x005B3EE0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5B3EE0.cpp
 *     disc: match: 160 bytes at 0x5B3EE0
 *
 * What the code does
 * ------------------
 * It tests `v0 != 0`: when it holds, it calls a function through a
 * pointer and writes one field. It tests `v3 != 0`: when it holds, it
 * calls a function through a pointer and writes one field.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 *   `struct sub_5B3EE0_s0`, `struct sub_5B3EE0_s1`,
 *   `struct sub_5B3EE0_s2`, `struct sub_5B3EE0_s3`,
 *   `struct sub_5B3EE0_s4` stand for what a pointer points to: only the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_5B3EE0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5B3EE0_s0;
struct sub_5B3EE0_s1;
struct sub_5B3EE0_s2;
struct sub_5B3EE0_s3;
struct sub_5B3EE0_s4;
struct sub_5B3EE0_s0 {
    struct sub_5B3EE0_s2 *f_0;
};
struct sub_5B3EE0_s1 {
    struct sub_5B3EE0_s3 *f_0;
};
struct sub_5B3EE0_s2 {
    char pad_0[0xC];
    char *f_c;
};
struct sub_5B3EE0_s3 {
    char pad_0[0xC];
    char *f_c;
};
struct sub_5B3EE0_s4 {
    struct sub_5B3EE0_s0 *f_0;
    struct sub_5B3EE0_s1 *f_4;
};

extern "C" void sub_5B3EE0(struct sub_5B3EE0_s4 *p0)
{
    struct sub_5B3EE0_s1 *v0 = p0->f_4;
    if (v0 != 0) {
        struct sub_5B3EE0_s3 *v1 = v0->f_0;
        char *v2 = v1->f_c;
        ((void (*)(void *))v2)(v0);
        p0->f_4 = 0;
    }
    struct sub_5B3EE0_s0 *v3 = p0->f_0;
    if (v3 != 0) {
        struct sub_5B3EE0_s2 *v4 = v3->f_0;
        char *v5 = v4->f_c;
        ((void (*)(void *))v5)(v3);
        p0->f_0 = 0;
    }
}
