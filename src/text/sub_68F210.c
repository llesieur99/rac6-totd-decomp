/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0068F210
 * Extent   : 0x0068F210 .. 0x0068F2F8 (232 bytes, 58 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E800`, at 0x0059E800 (disc)
 * Callee   : `sub_5CE760`, at 0x005CE760 (disc)
 * Callee   : `sub_63FD20`, at 0x0063FD20 (disc)
 * Callee   : `sub_63FF68`, at 0x0063FF68 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 232 bytes at
 *            0x0068F210 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_68F210.c
 *     disc: match: 232 bytes at 0x68F210
 *
 * What the code does
 * ------------------
 * It tests `p1->f_90 != 0`: when it holds, it calls `sub_63FD20` and
 * `sub_63FF68` and writes one field. It tests `p1->f_94 != 0`: when it
 * holds, it calls `sub_59E800` and writes one field. It calls a function
 * through a pointer and `sub_5CE760`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  `sub_59E800` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_68F210_s0`, `struct sub_68F210_s1`,
 *   `struct sub_68F210_s2`, `struct sub_68F210_s3`,
 *   `struct sub_68F210_s4` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_68F210` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_68F210_s0;
struct sub_68F210_s1;
struct sub_68F210_s2;
struct sub_68F210_s3;
struct sub_68F210_s4;
struct sub_68F210_s0 {
    char pad_0[0x1C];
    char *f_1c;
};
struct sub_68F210_s1 {
    char pad_0[0x30];
    char *f_30;
};
struct sub_68F210_s2 {
    struct sub_68F210_s0 *f_0;
};
struct sub_68F210_s3 {
    struct sub_68F210_s1 *f_0;
};
struct sub_68F210_s4 {
    char pad_0[0x40];
    struct sub_68F210_s2 *f_40;
    char pad_44[0x4C];
    char *f_90;
    char *f_94;
};

extern void sub_59E800(char *);
extern void sub_5CE760(char *);
extern void sub_63FD20(char *);
extern void sub_63FF68(unsigned int);

void sub_68F210(struct sub_68F210_s3 *p0, struct sub_68F210_s4 *p1)
{
    if (p1->f_90 != 0) {
        sub_63FD20(p1->f_90);
        sub_63FF68(p1->f_90);
        p1->f_90 = 0;
    }
    if (p1->f_94 != 0) {
        sub_59E800(p1->f_94);
        p1->f_94 = 0;
    }
    struct sub_68F210_s2 *v0 = p1->f_40;
    struct sub_68F210_s0 *v1 = v0->f_0;
    char *v2 = v1->f_1c;
    ((void (*)(char *))v2)(v0);
    sub_5CE760(p1);
    struct sub_68F210_s1 *v3 = p0->f_0;
    char *v4 = v3->f_30;
    ((void (*)(char *, char *))v4)(p0, p1);
}
