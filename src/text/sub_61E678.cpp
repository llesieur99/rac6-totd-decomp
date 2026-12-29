/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_61E678`
 * Address  : 0x0061E678
 * Extent   : 0x0061E678 .. 0x0061E700 (136 bytes, 34 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 136 bytes at
 *            0x0061E678 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_61E678.cpp
 *     disc: match: 136 bytes at 0x61E678
 *
 * What the code does
 * ------------------
 * It writes 0 into the 32-bit field at 0x0 of the member 0x114 bytes into
 * its first argument; it writes 1 into the 32-bit field at 0x4 of the
 * member 0x114 bytes into its first argument; it writes a value computed
 * from its first argument and the 32-bit field at 0x104 of its first
 * argument into the 32-bit field at 0x110 of the object its first
 * argument points to. It calls the function whose pointer is the 32-bit
 * field at 0xC of the object pointed to by the pointer at 0x0 of an
 * object, and passes it a value computed from its first argument and the
 * 32-bit field at 0x104 of its first argument. It writes a value computed
 * from the 32-bit field at 0x104 of its first argument into the 32-bit
 * field at 0x104 of the object its first argument points to.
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
 *   `struct sub_61E678_s0`, `struct sub_61E678_s1`,
 *   `struct sub_61E678_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_61E678` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_61E678_s0;
struct sub_61E678_s1;
struct sub_61E678_s2;
struct sub_61E678_s0 {
    unsigned int f_0;
    int f_4;
};
struct sub_61E678_s1 {
    char pad_0[0xC];
    char *f_c;
};
struct sub_61E678_s2 {
    char pad_0[0x104];
    unsigned int f_104;
    char pad_108[0x8];
    unsigned int f_110;
};

extern "C" void sub_61E678(struct sub_61E678_s2 *p0)
{
    unsigned int t0 = p0->f_104;
    struct sub_61E678_s0 *q0 = (struct sub_61E678_s0 *)((char *)p0 + 0x114);
    q0->f_0 = 0;
    q0->f_4 = 1;
    p0->f_110 = (unsigned int)(((char *)p0 + (t0 << 7)) + 4);
    struct sub_61E678_s1 *v0 =
        *(struct sub_61E678_s1 *const *)((((char *)p0 + (t0 << 7)) + 4));
    ((void (*)(void *))v0->f_c)((4 + ((char *)p0 + (t0 << 7))));
    p0->f_104 = (1 - p0->f_104);
}
