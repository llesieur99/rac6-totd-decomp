/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00771FB4
 * Extent   : 0x00771FB4 .. 0x00772030 (124 bytes, 31 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_769C74`, at 0x00769C74 (disc)
 * Callee   : `sub_769FCC`, at 0x00769FCC (disc)
 * Callee   : `sub_78A534`, at 0x0078A534 (disc)
 * Callee   : `sub_79A55C`, at 0x0079A55C (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 124 bytes at
 *            0x00771FB4 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callees at their
 * retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_771FB4.c
 *     disc: match: 124 bytes at 0x771FB4
 *
 * What the code does
 * ------------------
 * It calls `sub_769FCC` and `sub_79A55C` and `sub_769C74` and
 * `sub_78A534` and returns `1`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_78A534`.  The code hands it two, more than the
 *   one its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r4` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_771FB4_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_771FB4` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_771FB4_s0;
struct sub_771FB4_s0 {
    unsigned int f_0;
};

extern int sub_769C74(unsigned int);
extern int sub_769FCC(unsigned int, int);
extern void sub_78A534(int, int);
extern int sub_79A55C(int);

int sub_771FB4(struct sub_771FB4_s0 *p0, int p1)
{
    int r0 = sub_769FCC(p0->f_0, p1);
    unsigned int v0 = p0->f_0;
    int r1 = sub_79A55C(r0);
    int r2 = sub_769FCC(v0, r1);
    int r3 = sub_769C74(p0->f_0);
    sub_78A534(r2, r3);
    return 1;
}
