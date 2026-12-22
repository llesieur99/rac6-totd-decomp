/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007455A8
 * Extent   : 0x007455A8 .. 0x00745660 (184 bytes, 46 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_66A058`, at 0x0066A058 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_7430BC`, at 0x007430BC (disc)
 * Callee   : `sub_7477B8`, at 0x007477B8 (disc)
 * Callee   : `sub_7479E8`, at 0x007479E8 (disc)
 * Callee   : `sub_747D2C`, at 0x00747D2C (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes at
 *            0x007455A8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callees at their
 * retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7455A8.c
 *     disc: match: 184 bytes at 0x7455A8
 *
 * What the code does
 * ------------------
 * It calls `sub_7477B8` and `sub_747D2C` and `sub_66A058` and
 * `sub_66AB40` and `sub_7430BC` and `sub_7479E8` and returns `r3`. It
 * returns an `unsigned long long`.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 176 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_66A058`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_66AB40`.  The code hands it two, as many as its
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
 *   `struct sub_7455A8_s0`, `struct sub_7455A8_s1`,
 *   `struct sub_7455A8_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_7455A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7455A8_s0;
struct sub_7455A8_s1;
struct sub_7455A8_s2;
struct sub_7455A8_s0 {
    unsigned int f_0;
};
struct sub_7455A8_s1 {
    unsigned int f_0;
};
struct sub_7455A8_s2 {
    struct sub_7455A8_s1 *f_0;
};

extern void sub_66A058(unsigned int, int);
extern unsigned long long sub_66AB40(unsigned int, int);
extern void sub_7430BC(unsigned int, int);
extern void sub_7477B8(char *, unsigned int, char *, int);
extern void sub_7479E8(char *);
extern void sub_747D2C(unsigned int, int);

unsigned long long sub_7455A8(struct sub_7455A8_s2 *p0, int p1)
{
    unsigned int l0;
    sub_7477B8(&l0, p0->f_0, p0, 1);
    sub_747D2C(p0->f_0, p1);
    sub_66A058(((struct sub_7455A8_s0 *)p0->f_0)->f_0, -2);
    unsigned long long r3 = sub_66AB40((p0->f_0)->f_0, -1);
    sub_7430BC(p0->f_0, 1);
    sub_7479E8(&l0);
    return r3;
}
