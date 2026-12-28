/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_24F2F8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3647C8`
 * Address  : 0x003647C8
 * Extent   : 0x003647C8 .. 0x00364858 (144 bytes, 36 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F2F8`, at 0x0024F2F8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes at
 *            0x003647C8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3647C8.cpp
 *     disc: match: 144 bytes at 0x3647C8
 *
 * What the code does
 * ------------------
 * It writes one field and moves its variable on. It tests
 * `p0->f_68 != 0`: when it holds, it moves its variable on. It calls
 * `sub_24F2F8` and writes four fields.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  `sub_24F2F8` is not a function of the game but a TOC-adjusting
 * stub the linker put between the functions: the call goes through it,
 * and the link step writes the TOC restore after the call, as the disc
 * has it (docs/ABI.md, the stub groups and the import stubs).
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
 * * The record.  `struct sub_3647C8_ivec4` is 16 bytes aligned on 16 that
 *   the code copies whole: the compiler moves such a record in two
 *   registers that follow each other, two `ld` and then two `std`, as the
 *   disc does, where two doublewords copied apart take any two registers
 *   (docs/COMPILER.md, a record copied whole).  Its fields are not known:
 *   four `unsigned int` are written, and fields of four bytes or fewer
 *   give the same bytes.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_3647C8_l0`, `struct sub_3647C8_s0`,
 *   `struct sub_3647C8_vec4` stand for what a pointer points to: only the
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
 * * The truth value handed on.  The code computes `x != 0` without a
 *   branch and keeps it as a doubleword, as the compiler hands on a
 *   `_Bool` argument; for an `int` argument it computes the value as a
 *   word and extends its sign.  The callee's parameter is written
 *   `_Bool`; its declaration is not known.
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
 * * The name.  `sub_3647C8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3647C8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_3647C8_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_3647C8_l0 {
    struct sub_3647C8_vec4 f_0;
};

struct sub_3647C8_s0;
struct sub_3647C8_s0 {
    struct sub_3647C8_vec4 f_0;
    struct sub_3647C8_ivec4 f_10;
    struct sub_3647C8_ivec4 f_20;
    unsigned int f_30;
    char pad_34[0x24];
    unsigned int f_58;
    unsigned int f_5c;
    char pad_60[0x4];
    float f_64;
    unsigned char f_68;
};

extern "C" {
extern void sub_24F2F8(void *, unsigned int, float, bool, void *);
}

extern "C" void sub_3647C8(struct sub_3647C8_s0 *p0, float f0)
{
    struct sub_3647C8_l0 l0;
    bool x0;
    char *q0 = (char *)p0 + 0x20;
    p0->f_64 = f0;
    x0 = 0;
    if (p0->f_68 != 0) {
        x0 = 1;
    }
    sub_24F2F8(&l0, p0->f_30, f0, x0, q0);
    p0->f_0 = l0.f_0;
    p0->f_58 = 0;
    p0->f_5c = 0;
    p0->f_10 = p0->f_20;
}
