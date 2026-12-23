/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0067E5E8
 * Extent   : 0x0067E5E8 .. 0x0067E694 (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_674D50`, at 0x00674D50 (disc)
 * Callee   : `sub_678518`, at 0x00678518 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x0067E5E8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_67E5E8.c
 *     disc: match: 172 bytes at 0x67E5E8
 *
 * What the code does
 * ------------------
 * It calls `sub_674D50` and passes it two arguments: its second argument
 * and the 32-bit field at 0x1C of its second argument. It then calls
 * `sub_678518` and passes it four arguments: its first argument; the
 * 32-bit field at 0x28 of its second argument; a value computed from the
 * 16-bit field at 0x2C of its second argument; and 0. It then calls
 * `sub_678518` and passes it four arguments: its first argument; the
 * 32-bit field at 0x1C of its second argument; a value computed from the
 * 32-bit field at 0x20 of its second argument; and 0. It then calls
 * `sub_678518` and passes it four arguments: its first argument; its
 * second argument; 88; and 0. It returns the result of the fourth call.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_678518`.  The code hands it four, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r8` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_67E5E8_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_67E5E8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_67E5E8_s0;
struct sub_67E5E8_s0 {
    char pad_0[0x1C];
    char *f_1c;
    unsigned int f_20;
    char pad_24[0x4];
    char *f_28;
    unsigned short f_2c;
};

extern void sub_674D50(char *, unsigned int);
extern unsigned long long sub_678518(char *, char *, unsigned int, int);

unsigned long long sub_67E5E8(int p0, struct sub_67E5E8_s0 *p1)
{
    sub_674D50(p1, p1->f_1c);
    char *v0 = p1->f_28;
    sub_678518(p0, v0, ((p1->f_2c * 0x18) & 0xFFFFFFF8), 0);
    char *v1 = p1->f_1c;
    sub_678518(p0, v1, (p1->f_20 << 3), 0);
    unsigned long long r3 = sub_678518(p0, p1, 0x58, 0);
    return r3;
}
