/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls ten functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0061BBA0
 * Extent   : 0x0061BBA0 .. 0x0061BD44 (420 bytes, 105 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E2D0`, at 0x0059E2D0 (disc)
 * Callee   : `sub_59E650`, at 0x0059E650 (disc)
 * Callee   : `sub_59E730`, at 0x0059E730 (disc)
 * Callee   : `sub_5BE580`, at 0x005BE580 (disc)
 * Callee   : `sub_5BEBA8`, at 0x005BEBA8 (disc)
 * Callee   : `sub_61B718`, at 0x0061B718 (disc)
 * Callee   : `sub_61B728`, at 0x0061B728 (disc)
 * Callee   : `sub_61B868`, at 0x0061B868 (disc)
 * Callee   : `sub_6AB530`, at 0x006AB530 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 420 bytes at
 *            0x0061BBA0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_61BBA0.c
 *     disc: match: 420 bytes at 0x61BBA0
 *
 * What the code does
 * ------------------
 * It calls `sub_6AB530` and `sub_5BEBA8` and `sub_61B718`. It tests
 * `r2 != -1`: when it holds, it calls a function through a pointer,
 * writes two fields and tests again. It calls `sub_6AB530` and
 * `sub_59E2D0` and `sub_5BE580` and `sub_5BEBA8` and `sub_59E650` and
 * `sub_59E730` and a function through a pointer.
 *
 * The extent
 * ----------
 * A frame and ten calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  `sub_59E2D0` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_59E650` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_59E730` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 176 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_61B728`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The result of `sub_59E650`, which the code ignores.  The routine
 *   returns a value: it calls nothing, works on a copy of its first
 *   argument and leaves the argument itself in `r3` (docs/COMPILER.md, an
 *   ignored result); the type of the value is not known.
 * * The result of `sub_59E730`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The result of `sub_5BE580`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The two halfwords.  The code hands a callee a word it keeps in its
 *   frame first, or puts together there from two halfwords: the compiler
 *   does so for a structure of two halfwords passed by value.
 *   `struct sub_61BBA0_halves` stands for that structure, whose name and
 *   fields are not known (docs/COMPILER.md, a structure of two
 *   halfwords).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_61BBA0_s0`, `struct sub_61BBA0_s1`,
 *   `struct sub_61BBA0_s2`, `struct sub_61BBA0_s3`,
 *   `struct sub_61BBA0_s4` stand for what a pointer points to: only the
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
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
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
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_61BBA0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_61BBA0_halves {
    unsigned short f_0;
    unsigned short f_2;
};

struct sub_61BBA0_aligned {
    struct sub_61BBA0_halves h;
} __attribute__((aligned(4)));

struct sub_61BBA0_s0;
struct sub_61BBA0_s1;
struct sub_61BBA0_s2;
struct sub_61BBA0_s3;
struct sub_61BBA0_s4;
struct sub_61BBA0_s0 {
    struct sub_61BBA0_s2 *f_0;
};
struct sub_61BBA0_s1 {
    struct sub_61BBA0_s3 *f_0;
};
struct sub_61BBA0_s2 {
    char pad_0[0x20];
    char *f_20;
};
struct sub_61BBA0_s3 {
    char pad_0[0x8];
    char *f_8;
};
struct sub_61BBA0_s4 {
    char *f_0;
    struct sub_61BBA0_aligned f_4;
    unsigned int f_8;
    char pad_c[0x4];
    unsigned int f_10;
};

extern char *sub_59E2D0(int);
extern char *sub_59E650(char *, int, char *);
extern int sub_59E730(int, char *);
extern int sub_5BE580(char *, char *, char *);
extern char *sub_5BEBA8(char *, struct sub_61BBA0_halves);
extern int sub_61B718(char *);
extern float sub_61B728(char *);
extern void sub_61B868(char *, int, float);
extern char *sub_6AB530(void);

void sub_61BBA0(struct sub_61BBA0_s4 *p0, unsigned int p1)
{
    struct sub_61BBA0_halves l0;
    struct sub_61BBA0_halves l1;
    unsigned int v0 = p0->f_8;
    char *r0 = sub_6AB530();
    l1 = p0->f_4.h;
    struct sub_61BBA0_s0 *r1 = sub_5BEBA8(r0, l1);
    int r2 = sub_61B718(r1);
    if (r2 != -1) {
        p0->f_10 = p1;
        struct sub_61BBA0_s2 *v1 = r1->f_0;
        char *v2 = v1->f_20;
        ((void (*)(char *))v2)(r1);
        char *v3 = p0->f_0;
        p0->f_10 = -1;
        if (v3 != 0) {
            float r4 = sub_61B728(r1);
            sub_61B868(v3, (int)r2, r4);
        }
    }
    char *r6 = sub_6AB530();
    char *r7 = sub_59E2D0((int)p1);
    char *q0 = (char *)p0 + 0x4;
    sub_5BE580(r6, q0, r7);
    char *r9 = sub_6AB530();
    l0 = p0->f_4.h;
    struct sub_61BBA0_s1 *r10 = sub_5BEBA8(r9, l0);
    sub_59E650(r10, 0, r7);
    sub_59E730((int)p1, r10);
    struct sub_61BBA0_s3 *v4 = r10->f_0;
    char *v5 = v4->f_8;
    ((void (*)(char *, int, char *))v5)(r10, (int)p1, v0);
}
