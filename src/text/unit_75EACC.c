/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Seven functions of one source file: `sub_75EC74` calls `sub_75EACC`;
 * `sub_75ECC8` calls `sub_75EACC`; `sub_75ED1C` calls `sub_75EACC`;
 * `sub_75ED90` calls `sub_75EACC`; `sub_75EDDC` calls `sub_75EACC`;
 * `sub_75EE3C` calls `sub_75EACC`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_75EACC`
 * Address  : 0x0075EACC
 * Extent   : 0x0075EACC .. 0x0075EAE8 (28 bytes, 7 instructions)
 * Symbol   : `sub_75EC74`
 * Address  : 0x0075EC74
 * Extent   : 0x0075EC74 .. 0x0075ECC8 (84 bytes, 21 instructions)
 * Symbol   : `sub_75ECC8`
 * Address  : 0x0075ECC8
 * Extent   : 0x0075ECC8 .. 0x0075ED1C (84 bytes, 21 instructions)
 * Symbol   : `sub_75ED1C`
 * Address  : 0x0075ED1C
 * Extent   : 0x0075ED1C .. 0x0075ED68 (76 bytes, 19 instructions)
 * Symbol   : `sub_75ED90`
 * Address  : 0x0075ED90
 * Extent   : 0x0075ED90 .. 0x0075EDDC (76 bytes, 19 instructions)
 * Symbol   : `sub_75EDDC`
 * Address  : 0x0075EDDC
 * Extent   : 0x0075EDDC .. 0x0075EE3C (96 bytes, 24 instructions)
 * Symbol   : `sub_75EE3C`
 * Address  : 0x0075EE3C
 * Extent   : 0x0075EE3C .. 0x0075EE84 (72 bytes, 18 instructions)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 516 bytes of
 *            the seven functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_75EACC.c
 *     disc: match: 28 bytes at 0x75EACC
 *     disc: match: 84 bytes at 0x75EC74
 *     disc: match: 84 bytes at 0x75ECC8
 *     disc: match: 76 bytes at 0x75ED1C
 *     disc: match: 76 bytes at 0x75ED90
 *     disc: match: 96 bytes at 0x75EDDC
 *     disc: match: 72 bytes at 0x75EE3C
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_75EACC`.  It writes five fields.
 * * `sub_75EC74`.  It calls `sub_75EACC` and returns `p0`. It returns a
 *   `struct sub_75EACC_s0 *`.
 * * `sub_75ECC8`.  It calls `sub_75EACC` and returns `p0`. It returns a
 *   `struct sub_75EACC_s0 *`.
 * * `sub_75ED1C`.  It calls `sub_75EACC` and returns `p0`. It returns a
 *   `struct sub_75EACC_s0 *`.
 * * `sub_75ED90`.  It calls `sub_75EACC` and returns `p0`. It returns a
 *   `struct sub_75EACC_s0 *`.
 * * `sub_75EDDC`.  It calls `sub_75EACC` and returns `p0`. It returns a
 *   `struct sub_75EACC_s0 *`.
 * * `sub_75EE3C`.  It calls `sub_75EACC` and returns `p0`. It returns a
 *   `struct sub_75EACC_s0 *`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; six of its seven functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_75EACC_s0;
struct sub_75EC74_s0;
struct sub_75EC74_s1;
struct sub_75ECC8_s0;
struct sub_75ECC8_s1;
struct sub_75ED1C_s0;
struct sub_75ED90_s0;
struct sub_75EDDC_s0;
struct sub_75EDDC_s1;
struct sub_75EE3C_s0;
void sub_75EACC(struct sub_75EACC_s0 *p0, float f0, float f1, float f2);
struct sub_75EACC_s0 *sub_75EC74(struct sub_75EACC_s0 *p0,
                                 struct sub_75EC74_s0 *p1,
                                 struct sub_75EC74_s1 *p2);
struct sub_75EACC_s0 *sub_75ECC8(struct sub_75EACC_s0 *p0,
                                 struct sub_75ECC8_s0 *p1,
                                 struct sub_75ECC8_s1 *p2);
struct sub_75EACC_s0 *sub_75ED1C(struct sub_75EACC_s0 *p0,
                                 struct sub_75ED1C_s0 *p1,
                                 float f0);
struct sub_75EACC_s0 *sub_75ED90(struct sub_75EACC_s0 *p0,
                                 struct sub_75ED90_s0 *p1,
                                 float f0);
struct sub_75EACC_s0 *sub_75EDDC(struct sub_75EACC_s0 *p0,
                                 struct sub_75EDDC_s0 *p1,
                                 struct sub_75EDDC_s1 *p2);
struct sub_75EACC_s0 *sub_75EE3C(struct sub_75EACC_s0 *p0,
                                 struct sub_75EE3C_s0 *p1);

struct sub_75EACC_s0 {
    float f_0;
    float f_4;
    float f_8;
    unsigned int f_c;
    unsigned int f_10;
};

void sub_75EACC(struct sub_75EACC_s0 *p0, float f0, float f1, float f2)
{
    p0->f_0 = f0;
    p0->f_4 = f1;
    p0->f_8 = f2;
    p0->f_c = 0;
    p0->f_10 = 0;
}

struct sub_75EC74_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_75EC74_s1 {
    float f_0;
    float f_4;
    float f_8;
};


struct sub_75EACC_s0 *sub_75EC74(struct sub_75EACC_s0 *p0,
                                 struct sub_75EC74_s0 *p1,
                                 struct sub_75EC74_s1 *p2)
{
    sub_75EACC(p0,
               (p1->f_0 + p2->f_0),
               (p1->f_4 + p2->f_4),
               (p1->f_8 + p2->f_8));
    return p0;
}

struct sub_75ECC8_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_75ECC8_s1 {
    float f_0;
    float f_4;
    float f_8;
};


struct sub_75EACC_s0 *sub_75ECC8(struct sub_75EACC_s0 *p0,
                                 struct sub_75ECC8_s0 *p1,
                                 struct sub_75ECC8_s1 *p2)
{
    sub_75EACC(p0,
               (p1->f_0 - p2->f_0),
               (p1->f_4 - p2->f_4),
               (p1->f_8 - p2->f_8));
    return p0;
}

struct sub_75ED1C_s0 {
    float f_0;
    float f_4;
    float f_8;
};


struct sub_75EACC_s0 *sub_75ED1C(struct sub_75EACC_s0 *p0,
                                 struct sub_75ED1C_s0 *p1,
                                 float f0)
{
    sub_75EACC(p0, (p1->f_0 * f0), (f0 * p1->f_4), (f0 * p1->f_8));
    return p0;
}

struct sub_75ED90_s0 {
    float f_0;
    float f_4;
    float f_8;
};


struct sub_75EACC_s0 *sub_75ED90(struct sub_75EACC_s0 *p0,
                                 struct sub_75ED90_s0 *p1,
                                 float f0)
{
    sub_75EACC(p0, (p1->f_0 / f0), (p1->f_4 / f0), (p1->f_8 / f0));
    return p0;
}

struct sub_75EDDC_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_75EDDC_s1 {
    float f_0;
    float f_4;
    float f_8;
};


struct sub_75EACC_s0 *sub_75EDDC(struct sub_75EACC_s0 *p0,
                                 struct sub_75EDDC_s0 *p1,
                                 struct sub_75EDDC_s1 *p2)
{
    sub_75EACC(p0,
               ((p1->f_4 * p2->f_8) - (p1->f_8 * p2->f_4)),
               ((p1->f_8 * p2->f_0) - (p2->f_8 * p1->f_0)),
               ((p2->f_4 * p1->f_0) - (p1->f_4 * p2->f_0)));
    return p0;
}

struct sub_75EE3C_s0 {
    float f_0;
    float f_4;
    float f_8;
};


struct sub_75EACC_s0 *sub_75EE3C(struct sub_75EACC_s0 *p0,
                                 struct sub_75EE3C_s0 *p1)
{
    sub_75EACC(p0, -p1->f_0, -p1->f_4, -p1->f_8);
    return p0;
}
