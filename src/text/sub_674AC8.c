/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00674AC8
 * Extent   : 0x00674AC8 .. 0x00674BC4 (252 bytes, 63 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_678518`, at 0x00678518 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 252 bytes at
 *            0x00674AC8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_674AC8.c
 *     disc: match: 252 bytes at 0x674AC8
 *
 * What the code does
 * ------------------
 * It calls `sub_678518` and passes it four arguments: its first argument;
 * the 32-bit field at 0xC of its second argument; a value computed from
 * the 32-bit field at 0x2C of its second argument; and 0. It then calls
 * `sub_678518` and passes it four arguments: its first argument; the
 * 32-bit field at 0x10 of its second argument; a value computed from the
 * 32-bit field at 0x34 of its second argument; and 0. It then calls
 * `sub_678518` and passes it four arguments: its first argument; the
 * 32-bit field at 0x8 of its second argument; a value computed from the
 * 32-bit field at 0x28 of its second argument; and 0. It then calls
 * `sub_678518` and passes it four arguments: its first argument; the
 * 32-bit field at 0x14 of its second argument; a value computed from the
 * 32-bit field at 0x30 of its second argument; and 0. It then calls
 * `sub_678518` and passes it four arguments: its first argument; the
 * 32-bit field at 0x18 of its second argument; a value computed from the
 * 32-bit field at 0x38 of its second argument; and 0. It then calls
 * `sub_678518` and passes it four arguments: its first argument; the
 * 32-bit field at 0x1C of its second argument; a value computed from the
 * 32-bit field at 0x24 of its second argument; and 0. It then calls
 * `sub_678518` and passes it four arguments: its first argument; its
 * second argument; 72; and 0.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_678518`.  The code hands it four, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r8`, `r9`, `r10` is its own.
 * * The result of `sub_678518`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_674AC8_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_674AC8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_674AC8_s0;
struct sub_674AC8_s0 {
    char pad_0[0x8];
    char *f_8;
    char *f_c;
    char *f_10;
    char *f_14;
    char *f_18;
    char *f_1c;
    char pad_20[0x4];
    unsigned int f_24;
    unsigned int f_28;
    unsigned int f_2c;
    unsigned int f_30;
    unsigned int f_34;
    unsigned int f_38;
};

extern int sub_678518(int, char *, unsigned int, unsigned int);

void sub_674AC8(int p0, struct sub_674AC8_s0 *p1)
{
    char *v0 = p1->f_c;
    sub_678518(p0, v0, (p1->f_2c << 2), 0);
    char *v1 = p1->f_10;
    sub_678518(p0, v1, (p1->f_34 << 2), 0);
    char *v2 = p1->f_8;
    sub_678518(p0, v2, (p1->f_28 << 3), 0);
    char *v3 = p1->f_14;
    sub_678518(p0, v3, (p1->f_30 << 2), 0);
    char *v4 = p1->f_18;
    sub_678518(p0, v4, ((p1->f_38 * 0xC) & 0xFFFFFFFC), 0);
    sub_678518(p0, p1->f_1c, (p1->f_24 << 2), 0);
    sub_678518(p0, p1, 0x48, 0);
}
