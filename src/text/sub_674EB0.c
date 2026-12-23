/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00674EB0
 * Extent   : 0x00674EB0 .. 0x00674F30 (128 bytes, 32 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_674F30`, at 0x00674F30 (disc)
 * Callee   : `sub_678518`, at 0x00678518 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes at
 *            0x00674EB0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_674EB0.c
 *     disc: match: 128 bytes at 0x674EB0
 *
 * What the code does
 * ------------------
 * It calls `sub_678518` and passes it four arguments: its first argument;
 * 0; 0; and a value computed from its second argument. It then calls
 * `sub_674F30` and passes it three arguments: its first argument; the
 * result of the first call; and 6. It writes 1 into the byte at 0x6 of
 * the object the first call returns; it writes its second argument into
 * the byte at 0x7 of the object the first call returns. It returns the
 * result of the first call.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_674EB0_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_674EB0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_674EB0_s0;
struct sub_674EB0_s0 {
    char pad_0[0x6];
    unsigned char f_6;
    unsigned char f_7;
};

extern void sub_674F30(int, char *, int);
extern char *sub_678518(int, int, int, unsigned int);

char *sub_674EB0(int p0, int p1)
{
    struct sub_674EB0_s0 *r0 =
        sub_678518(p0, 0, 0, (((p1 << 3) + 0x10) & 0xFFFFFFF8));
    sub_674F30(p0, r0, 6);
    r0->f_7 = p1;
    r0->f_6 = 1;
    return r0;
}
