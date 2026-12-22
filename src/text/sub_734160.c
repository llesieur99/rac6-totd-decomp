/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00734160
 * Extent   : 0x00734160 .. 0x007341C0 (96 bytes, 24 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668730`, at 0x00668730 (disc)
 * Callee   : `sub_6687A0`, at 0x006687A0 (disc)
 * Callee   : `sub_669C20`, at 0x00669C20 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 96 bytes at
 *            0x00734160 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callees at their
 * retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_734160.c
 *     disc: match: 96 bytes at 0x734160
 *
 * What the code does
 * ------------------
 * It calls `sub_6687A0` and `sub_668730` and `sub_669C20`.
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
 * * The arguments of `sub_668730`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_6687A0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_669C20`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_734160_s0`, `struct sub_734160_s1`,
 *   `struct sub_734160_s2`, `struct sub_734160_s3` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_734160` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_734160_s0;
struct sub_734160_s1;
struct sub_734160_s2;
struct sub_734160_s3;
struct sub_734160_s0 {
    unsigned int f_0;
};
struct sub_734160_s1 {
    unsigned int f_0;
};
struct sub_734160_s2 {
    unsigned int f_0;
};
struct sub_734160_s3 {
    struct sub_734160_s2 *f_0;
};

extern void sub_668730(unsigned int);
extern void sub_6687A0(unsigned int, char *);
extern void sub_669C20(unsigned int, int);

void sub_734160(struct sub_734160_s3 *p0)
{
    sub_6687A0(((struct sub_734160_s0 *)p0->f_0)->f_0, p0);
    sub_668730(((struct sub_734160_s1 *)p0->f_0)->f_0);
    sub_669C20((p0->f_0)->f_0, -0x2710);
}
