/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00080730
 * Extent   : 0x00080730 .. 0x000807C8 (152 bytes, 38 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11D90`, at 0x00011D90 (disc)
 * Callee   : `sub_11ED0`, at 0x00011ED0 (disc)
 * Callee   : `sub_12BD0`, at 0x00012BD0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 152 bytes at
 *            0x00080730 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_80730.c
 *     disc: match: 152 bytes at 0x80730
 *
 * What the code does
 * ------------------
 * It tests `c1`: when it holds, it calls `sub_11D90` and `sub_11ED0` and
 * `sub_12BD0`.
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
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_11D90`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r7` is its own.
 * * The arguments of `sub_11ED0`.  The code hands it four, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_12BD0`.  The code hands it two, more than the
 *   one its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r4` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_80730_s0`, `struct sub_80730_s1` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The tests in one value.  `c0` holds both conditions as one `_Bool`,
 *   which the compiler lays out as the disc does: the side that returns
 *   falls through with a copy of the epilogue of its own.  It lays out a
 *   C++ `if (a && f(a))` so too, and C's `&&` in the `if`, or the tests
 *   as two `if`s, otherwise (docs/COMPILER.md, a test and a call as one
 *   truth value).
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_80730` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_80730_s0;
struct sub_80730_s1;
struct sub_80730_s0 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_80730_s1 {
    char pad_0[0x4];
    struct sub_80730_s0 *f_4;
    char pad_8[0x180];
    unsigned char f_188;
    unsigned char f_189;
    unsigned char f_18a;
};

extern void sub_11D90(char *);
extern int sub_11ED0(unsigned int, int, int, int);
extern void sub_12BD0(char *, int);

void sub_80730(struct sub_80730_s1 *p0)
{
    _Bool c0 = p0->f_189 == 0 && p0->f_18a != 0;
    _Bool c1 = c0 && p0->f_188 == 0;
    if (c1) {
        char *v0 = p0->f_4;
        char *q0 = v0 + 0x8;
        sub_11D90(q0);
        struct sub_80730_s0 *v1 = p0->f_4;
        int r1 = sub_11ED0(v1->f_4, 0, 0, 0);
        sub_12BD0(p0, (int)r1);
    }
}
