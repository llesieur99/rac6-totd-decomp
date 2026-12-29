/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_454A30`
 * Address  : 0x00454A30
 * Extent   : 0x00454A30 .. 0x00454B20 (240 bytes, 60 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F1E8`, at 0x0024F1E8 (disc)
 * Callee   : `sub_24F3D8`, at 0x0024F3D8 (disc)
 * Callee   : `sub_250E88`, at 0x00250E88 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 240 bytes at
 *            0x00454A30 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_454A30.cpp
 *     disc: match: 240 bytes at 0x454A30
 *
 * What the code does
 * ------------------
 * It tests `p0->f_2c == 0`: when it holds, it calls `sub_24F1E8` and
 * `sub_250E88`, writes three fields and tests again.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F1E8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_24F3D8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_250E88` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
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
 *   `struct sub_454A30_s0`, `struct sub_454A30_s1`,
 *   `struct sub_454A30_s2`, `struct sub_454A30_s3` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_454A30` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_454A30_s0;
struct sub_454A30_s1;
struct sub_454A30_s2;
struct sub_454A30_s3;
struct sub_454A30_s0 {
    unsigned char f_0;
};
struct sub_454A30_s1 {
    char pad_0[0x6C];
    struct sub_454A30_s0 *f_6c;
};
struct sub_454A30_s2 {
    char pad_0[0x54];
    struct sub_454A30_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_454A30_s3 {
    char pad_0[0x14];
    struct sub_454A30_s2 *f_14;
    char pad_18[0x8];
    unsigned int f_20;
    char pad_24[0x8];
    unsigned int f_2c;
    unsigned int f_30;
};

extern "C" {
extern char *sub_24F1E8(int);
extern void sub_24F3D8(void *);
extern unsigned int sub_250E88(void *,
                               int,
                               unsigned int,
                               int,
                               int,
                               int,
                               int,
                               int,
                               int,
                               int);
}

extern "C" void sub_454A30(struct sub_454A30_s3 *p0, int p1, int p2)
{
    if (p0->f_2c == 0) {
        char *r0 = sub_24F1E8(2);
        unsigned int r1 =
            sub_250E88(r0, (int)p1, p0->f_20, 0, 0, 0, 0, 0, 0, 0xFF);
        p0->f_30 = r1;
        if (p2 != 0) {
            sub_24F3D8((void *)r1);
        }
        struct sub_454A30_s2 *v0 = p0->f_14;
        struct sub_454A30_s1 *v1 = v0->f_54;
        struct sub_454A30_s0 *v2 = v1->f_6c;
        v0->f_118 = (v0->f_118 & (~((unsigned long long)1 << v2->f_0)));
        p0->f_2c = 1;
    }
}
