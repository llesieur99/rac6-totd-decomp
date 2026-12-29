/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3B480`
 * Address  : 0x0003B480
 * Extent   : 0x0003B480 .. 0x0003B534 (180 bytes, 45 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10A20`, at 0x00010A20 (disc)
 * Callee   : `sub_134D0`, at 0x000134D0 (disc)
 * Callee   : `sub_BBD40`, at 0x000BBD40 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 180 bytes at
 *            0x0003B480 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3B480.cpp
 *     disc: match: 180 bytes at 0x3B480
 *
 * What the code does
 * ------------------
 * It writes its second argument into the 32-bit field at 0x320 of the
 * object its first argument points to. It calls `sub_134D0` and passes it
 * 5. It writes a value computed from the result of the first call and the
 * 32-bit field at 0x28 of its second argument into the 32-bit field at
 * 0x0 of an object. It then calls `sub_BBD40` and passes it three
 * arguments: the address 0x330 bytes into its first argument; a value
 * computed from the result of the first call and the float field at 0x0
 * of its second argument; and a local of its frame. It then calls
 * `sub_10A20` and passes it two arguments: the address 0x3F0 bytes into
 * its first argument and its second argument. It copies the float field
 * at 0x2C of its second argument to the float field at 0xD0 of the object
 * pointed to by the pointer at 0x14 of its first argument; it sets the
 * bits 0x8 of the 32-bit field at 0x3F0 of the object its first argument
 * points to.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 176 bytes, above the 112 bytes it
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
 * * The arguments of `sub_BBD40`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_3B480_s0`, `struct sub_3B480_s1`, `struct sub_3B480_s2`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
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
 * * The name.  `sub_3B480` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3B480_s0;
struct sub_3B480_s1;
struct sub_3B480_s2;
struct sub_3B480_s0 {
    char pad_0[0xD0];
    float f_d0;
};
struct sub_3B480_s1 {
    char pad_0[0x14];
    struct sub_3B480_s0 *f_14;
    char pad_18[0x308];
    unsigned int f_320;
    char pad_324[0xCC];
    unsigned int f_3f0;
};
struct sub_3B480_s2 {
    float f_0;
    char pad_4[0x24];
    unsigned int f_28;
    float f_2c;
};

extern "C" {
extern void sub_10A20(void *, void *);
extern float sub_134D0(int);
extern void sub_BBD40(void *, float, int);
}

extern "C" void sub_3B480(struct sub_3B480_s1 *p0, struct sub_3B480_s2 *p1)
{
    int l0;
    p0->f_320 = (unsigned int)p1;
    float r0 = sub_134D0(5);
    char *q0 = (char *)p0 + 0x330;
    *(int *)(&l0) = (int)(r0 * (float)p1->f_28);
    sub_BBD40(q0, (r0 * p1->f_0), (int)l0);
    char *q1 = (char *)p0 + 0x3F0;
    sub_10A20(q1, p1);
    struct sub_3B480_s0 *v0 = p0->f_14;
    p0->f_3f0 = (p0->f_3f0 | 8);
    v0->f_d0 = p1->f_2c;
}
