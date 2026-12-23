/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0068F6B8
 * Extent   : 0x0068F6B8 .. 0x0068F7E8 (304 bytes, 76 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E650`, at 0x0059E650 (disc)
 * Callee   : `sub_5BE9F8`, at 0x005BE9F8 (disc)
 * Callee   : `sub_5BEA70`, at 0x005BEA70 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA348 (disc), the TOC entry it reads
 * Strings  : 0x1002AA50 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes at
 *            0x0068F6B8 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AA348 and the linked strings are
 *            the disc's bytes at 0x1002AA50.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_68F6B8.c
 *     disc: match: 304 bytes at 0x68F6B8, and its TOC entries at 0x8AA348,
 *       and its strings at 0x1002AA50
 *
 * What the code does
 * ------------------
 * It tests `p0->f_4 != -1`: when it holds, it calls `sub_5BE9F8`. It
 * calls `sub_5BEA70` and writes one field. It tests `p1->f_10 != 0`: when
 * it holds, it writes three fields and moves its variable on; otherwise
 * it writes two fields and moves its variable on. It calls `sub_59E650`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_59E650` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r3,-0x5B14(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a string is
 * relocated to the literal of the source, which the compiler writes with
 * the file's other strings, each on eight bytes, in the order of their
 * first use; the link places them at 0x1002AA50, the `Strings` line, and
 * the gate compares their bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_59E650`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_68F6B8_s0`, `struct sub_68F6B8_s1` stand for what a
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
 * * The name.  `sub_68F6B8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_68F6B8_s0;
struct sub_68F6B8_s1;
struct sub_68F6B8_s0 {
    char pad_0[0x4];
    unsigned int f_4;
    unsigned int f_8;
};
struct sub_68F6B8_s1 {
    unsigned int f_0;
    unsigned int f_4;
    char *f_8;
    unsigned int f_c;
    unsigned char f_10;
};

extern void sub_59E650(unsigned int, int, int);
extern void sub_5BE9F8(char *);
extern int sub_5BEA70(char *, int, int, int, int, char *);

void sub_68F6B8(struct sub_68F6B8_s0 *p0,
                struct sub_68F6B8_s1 *p1,
                unsigned int p2)
{
    unsigned int x0;
    if (p0->f_4 != -1) {
        sub_5BE9F8(p0->f_4);
    }
    p0->f_4 =
        (sub_5BEA70("Moby Update Class Heap", 0x80, (p2 >> 7), 0x1000, 0, p1));
    if (p1->f_10 != 0) {
        unsigned int t1 = p1->f_c;
        unsigned int t0 = p1->f_0;
        p1->f_c =
            (p1->f_4 - (((((t0 + p1->f_4) - t1) - 0x8000) & 0xFFFFFFF0) - t0));
        p1->f_10 = 1;
        x0 = ((((t0 + p1->f_4) - t1) - 0x8000) & 0xFFFFFFF0);
        p0->f_8 = ((((t0 + p1->f_4) - t1) - 0x8000) & 0xFFFFFFF0);
    } else {
        char *t2 = p1->f_8;
        p1->f_8 =
            ((((unsigned int)(t2 + 0xF) & 0xFFFFFFF0) + 0x10000) - 0x8000);
        x0 = (((unsigned int)(t2 + 0xF) & 0xFFFFFFF0) + p1->f_0);
        p0->f_8 = (((unsigned int)(t2 + 0xF) & 0xFFFFFFF0) + p1->f_0);
    }
    sub_59E650(x0, 0, 0x8000);
}
