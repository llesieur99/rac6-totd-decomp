/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_250E48`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5549A8`
 * Address  : 0x005549A8
 * Extent   : 0x005549A8 .. 0x00554A18 (112 bytes, 28 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_250E48`, at 0x00250E48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 112 bytes at
 *            0x005549A8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5549A8.cpp
 *     disc: match: 112 bytes at 0x5549A8
 *
 * What the code does
 * ------------------
 * It writes seven fields, at offsets from 0x-20 to 0x-4 of an object. It
 * calls `sub_250E48` and passes it six arguments: the 32-bit field at 0x8
 * of the object pointed to by the pointer at 0x188 of its first argument;
 * the address of a local of its frame; the 32-bit field at 0x188 of its
 * first argument; its second argument; its third argument; and its fourth
 * argument. It returns the result of the first call.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_250E48` is not a function of
 * the game but a TOC-adjusting stub the linker put between the functions:
 * the call goes through it, and the link step writes the TOC restore
 * after the call, as the disc has it (docs/ABI.md, the stub groups and
 * the import stubs).
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 144 bytes, above the 112 bytes it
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
 * * The arguments of `sub_250E48`.  The code hands it six, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5549A8_l0`, `struct sub_5549A8_s0`,
 *   `struct sub_5549A8_s1` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_5549A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5549A8_l0 {
    unsigned long long f_0;
    unsigned char f_8;
    char pad_9[3];
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
};

struct sub_5549A8_s0;
struct sub_5549A8_s1;
struct sub_5549A8_s0 {
    char pad_0[0x8];
    unsigned int f_8;
};
struct sub_5549A8_s1 {
    char pad_0[0x188];
    struct sub_5549A8_s0 *f_188;
};

extern "C" {
extern char *sub_250E48(unsigned int,
                        struct sub_5549A8_l0 *,
                        void *,
                        int,
                        int,
                        int);
}

extern "C" char *sub_5549A8(struct sub_5549A8_s1 *p0, int p1, int p2, int p3)
{
    struct sub_5549A8_l0 l0;
    l0.f_0 = 2;
    l0.f_14 = 0xC;
    l0.f_8 = -0x80;
    l0.f_c = 0;
    l0.f_10 = 0;
    l0.f_1c = 0;
    l0.f_18 = 0;
    struct sub_5549A8_s0 *v0 = p0->f_188;
    char *r0 = sub_250E48(v0->f_8, &l0, v0, p1, p2, p3);
    return r0;
}
