/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and two tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0068F3A8
 * Extent   : 0x0068F3A8 .. 0x0068F4D8 (304 bytes, 76 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59DF80`, at 0x0059DF80 (disc)
 * Callee   : `sub_59E190`, at 0x0059E190 (disc)
 * Callee   : `sub_59E580`, at 0x0059E580 (disc)
 * Callee   : `sub_68D9F0`, at 0x0068D9F0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA334 (disc), the first of the two TOC entries it reads
 * Global   : `g_10725028`, at 0x10725028 (disc)
 * Global   : `g_10727028`, at 0x10727028 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes at
 *            0x0068F3A8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008AA334.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_68F3A8.c
 *     disc: match: 304 bytes at 0x68F3A8, and its TOC entries at 0x8AA334
 *
 * What the code does
 * ------------------
 * It calls `sub_68D9F0` and writes two fields. It tests `r0 != 0`: when
 * it holds, it loops.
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
 * (docs/ABI.md).  `sub_59DF80` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_59E190` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_59E580` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  Its last 4 bytes are a `nop`
 * the assembler writes, and the disc has it before the next function: the
 * compiler aligns on eight bytes the head of a loop and a label only a
 * branch reaches (`.p2align 3`), the function's section takes that
 * alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r31,-0x5B28(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_59DF80`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_68F3A8_s0`, `struct sub_68F3A8_s1`,
 *   `struct sub_68F3A8_s2`, `struct sub_68F3A8_s3`,
 *   `struct sub_68F3A8_s4`, `struct sub_68F3A8_s5` stand for what a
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
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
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
 * * The name.  `sub_68F3A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_68F3A8_s0;
struct sub_68F3A8_s1;
struct sub_68F3A8_s2;
struct sub_68F3A8_s3;
struct sub_68F3A8_s4;
struct sub_68F3A8_s5;
struct sub_68F3A8_s0 {
    unsigned int f_0;
};
struct sub_68F3A8_s1 {
    char pad_0[0x8];
    char *f_8;
};
struct sub_68F3A8_s2 {
    struct sub_68F3A8_s1 *f_0;
};
struct sub_68F3A8_s3 {
    char pad_0[0x48];
    unsigned int f_48;
    unsigned int f_4c;
};
struct sub_68F3A8_s4 {
    char pad_0[0x40];
    struct sub_68F3A8_s2 *f_40;
    char pad_44[0xC];
    unsigned short f_50;
    char pad_52[0x2];
    struct sub_68F3A8_s3 *f_54;
    char pad_58[0x28];
    unsigned int f_80;
    unsigned int f_84;
    unsigned int f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float f_d0;
};
struct sub_68F3A8_s5 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern char g_10725028[];
extern struct sub_68F3A8_s0 g_10727028[];
extern void sub_59DF80(unsigned int, unsigned int, unsigned int);
extern void sub_59E190(unsigned int,
                       unsigned int,
                       unsigned int,
                       unsigned int,
                       char *,
                       char *,
                       float,
                       unsigned int);
extern void sub_59E580(char *);
extern unsigned int sub_68D9F0(char *, int);

void sub_68F3A8(struct sub_68F3A8_s5 *p0)
{
    p0->f_c = 1;
    unsigned int r0 = sub_68D9F0(g_10725028, 0x800);
    g_10727028->f_0 = r0;
    if (r0 != 0) {
        char *x27 = g_10725028;
        unsigned int x28 = 0;
        do {
            struct sub_68F3A8_s4 *v0 = *(struct sub_68F3A8_s4 *const *)x27;
            if (v0->f_50 != 0xFFFF) {
                sub_59DF80(v0->f_80, v0->f_84, v0->f_88);
                struct sub_68F3A8_s3 *v1 = v0->f_54;
                char *q0 = (char *)v0 + 0x30;
                sub_59E190(v0->f_80,
                           v1->f_48,
                           v0->f_88,
                           v1->f_4c,
                           v0,
                           q0,
                           v0->f_d0,
                           v0->f_98);
            }
            struct sub_68F3A8_s2 *v2 = v0->f_40;
            struct sub_68F3A8_s1 *v3 = v2->f_0;
            char *v4 = v3->f_8;
            ((void (*)(char *))v4)(v2);
            sub_59E580(v0);
            x27 += 4;
            x28++;
        } while (g_10727028->f_0 > x28);
    }
}
