/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006DC670
 * Extent   : 0x006DC670 .. 0x006DC71C (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6DE8B4`, at 0x006DE8B4 (disc)
 * Callee   : `sub_70BAD4`, at 0x006E0464 (disc)
 * Callee   : `sub_70BAF8`, at 0x006E0488 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x006DC670 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callees at their
 * retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6DC670.c
 *     disc: match: 172 bytes at 0x6DC670
 *
 * What the code does
 * ------------------
 * It calls `sub_70BAD4`. It tests a condition: when it holds, it calls
 * `sub_70BAF8`; otherwise it calls `sub_6DE8B4` and `sub_70BAF8` and
 * tests again.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_70BAD4`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The arguments of `sub_70BAF8`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r3`, `r9` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6DC670_s0`, `struct sub_6DC670_s1`,
 *   `struct sub_6DC670_s2` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6DC670` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6DC670_s0;
struct sub_6DC670_s1;
struct sub_6DC670_s2;
struct sub_6DC670_s0 {
    char pad_0[0x18];
    unsigned short f_18;
    unsigned short f_1a;
};
struct sub_6DC670_s1 {
    unsigned short f_0;
};
struct sub_6DC670_s2 {
    unsigned short f_0;
};

extern char *sub_6DE8B4(int);
extern void sub_70BAD4(int);
extern void sub_70BAF8(void);

void sub_6DC670(int p0, struct sub_6DC670_s1 *p1, struct sub_6DC670_s2 *p2)
{
    sub_70BAD4(0x502);
    if ((unsigned int)(((p0 >> 0x18) & 0x1F) - 4) > 1) {
        sub_70BAF8();
    } else {
        struct sub_6DC670_s0 *r1 = sub_6DE8B4(p0);
        if (r1 != 0) {
            p1->f_0 = r1->f_18;
            p2->f_0 = r1->f_1a;
        }
        sub_70BAF8();
    }
}
