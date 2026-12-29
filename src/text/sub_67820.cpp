/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_67820`
 * Address  : 0x00067820
 * Extent   : 0x00067820 .. 0x0006789C (124 bytes, 31 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 124 bytes at
 *            0x00067820 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_67820.cpp
 *     disc: match: 124 bytes at 0x67820
 *
 * What the code does
 * ------------------
 * It writes a value computed from the 64-bit field at 0x118 of the object
 * pointed to by the pointer at 0x14 of its first argument and the 32-bit
 * field at 0x68 of the object pointed to by the pointer at 0x54 of the
 * object pointed to by the pointer at 0x14 of its first argument into the
 * 64-bit field at 0x118 of the object pointed to by the pointer at 0x14
 * of its first argument; it sets the bits 0x1 of the 64-bit field at
 * 0x118 of the object pointed to by the pointer at 0x14 of its first
 * argument. It calls the function whose pointer is the 32-bit field at
 * 0x50 of the object pointed to by the pointer at 0x0 of its first
 * argument, and passes it its first argument.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  A call
 * through a pointer owes nothing to the link step: the pointer is the
 * address of the function's descriptor, `bctrl` jumps to the address in
 * its first word with its second in `r2`, the callee's TOC, and the
 * caller's TOC waits in its save slot at `0x28(r1)`, where the compiler
 * stores it before the call and loads it back after (docs/ABI.md).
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
 *   `struct sub_67820_s0`, `struct sub_67820_s1`, `struct sub_67820_s2`,
 *   `struct sub_67820_s3`, `struct sub_67820_s4` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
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
 * * The name.  `sub_67820` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_67820_s0;
struct sub_67820_s1;
struct sub_67820_s2;
struct sub_67820_s3;
struct sub_67820_s4;
struct sub_67820_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_67820_s1 {
    char pad_0[0x50];
    char *f_50;
};
struct sub_67820_s2 {
    char pad_0[0x54];
    struct sub_67820_s0 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_67820_s3 {
    char pad_0[0x118];
    unsigned long long f_118;
};
struct sub_67820_s4 {
    struct sub_67820_s1 *f_0;
    char pad_4[0x10];
    struct sub_67820_s3 *f_14;
};

extern "C" void sub_67820(struct sub_67820_s4 *p0)
{
    struct sub_67820_s2 *v0 = (struct sub_67820_s2 *)p0->f_14;
    struct sub_67820_s0 *v1 = v0->f_54;
    v0->f_118 =
        (v0->f_118
                & (~((unsigned long long)(((unsigned long long)1 << v1->f_68)
                        - 1) << 1)));
    struct sub_67820_s3 *v2 = p0->f_14;
    v2->f_118 = (v2->f_118 | 1);
    struct sub_67820_s1 *v3 = p0->f_0;
    char *v4 = v3->f_50;
    ((void (*)(void *))v4)(p0);
}
