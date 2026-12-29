/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_150FD0`
 * Address  : 0x00150FD0
 * Extent   : 0x00150FD0 .. 0x001510E8 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_C9A38`, at 0x000C9A38 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x00150FD0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_150FD0.cpp
 *     disc: match: 280 bytes at 0x150FD0
 *
 * What the code does
 * ------------------
 * It tests `p0->f_80 != 2`: when it holds, it returns `0`; otherwise it
 * calls `sub_C9A38` and a function through a pointer and `sub_BEE48`,
 * tests again and returns `(unsigned char)r2`. It returns an `int`.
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
 * * The arguments of `sub_C9A38`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_150FD0_s0`, `struct sub_150FD0_s1`,
 *   `struct sub_150FD0_s2`, `struct sub_150FD0_s3`,
 *   `struct sub_150FD0_s4` stand for what a pointer points to: only the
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_150FD0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_150FD0_s0;
struct sub_150FD0_s1;
struct sub_150FD0_s2;
struct sub_150FD0_s3;
struct sub_150FD0_s4;
struct sub_150FD0_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_150FD0_s1 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_150FD0_s2 {
    struct sub_150FD0_s0 *f_0;
};
struct sub_150FD0_s3 {
    struct sub_150FD0_s1 *f_0;
};
struct sub_150FD0_s4 {
    char pad_0[0x10];
    struct sub_150FD0_s3 *f_10;
    char pad_14[0x6C];
    unsigned int f_80;
};

extern "C" {
extern unsigned char sub_BEE48(unsigned int, int, int);
extern unsigned char sub_C9A38(void *, void *);
}

extern "C" int sub_150FD0(struct sub_150FD0_s4 *p0)
{
    if (p0->f_80 != 2) {
        return 0;
    } else {
        char *v0 = (char *)p0->f_10;
        char *q0 = v0 + 0x540;
        unsigned char r0 = sub_C9A38(q0, v0);
        if (r0 != 0) {
            struct sub_150FD0_s3 *v1 = p0->f_10;
            struct sub_150FD0_s1 *v2 = v1->f_0;
            char *v3 = v2->f_58;
            int r3 = ((int (*)(void *, int))v3)(v1, 8);
            unsigned char r4 = sub_BEE48((unsigned int)p0->f_10, (int)r3, 1);
            if (r4 != 0) {
                return 1;
            }
        }
        struct sub_150FD0_s2 *v4 = (struct sub_150FD0_s2 *)p0->f_10;
        struct sub_150FD0_s0 *v5 = v4->f_0;
        char *v6 = v5->f_58;
        int r1 = ((int (*)(void *, int))v6)(v4, 0x11);
        unsigned char r2 = sub_BEE48((unsigned int)p0->f_10, (int)r1, 1);
        return (unsigned char)r2;
    }
}
