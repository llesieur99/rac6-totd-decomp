/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of ten calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0075ADA0
 * Extent   : 0x0075ADA0 .. 0x0075AEE4 (324 bytes, 81 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_75EACC`, at 0x0075EACC (disc)
 * Callee   : `sub_75ECC8`, at 0x0075ECC8 (disc)
 * Callee   : `sub_75ED1C`, at 0x0075ED1C (disc)
 * Callee   : `sub_75ED68`, at 0x0075ED68 (disc)
 * Callee   : `sub_75EDDC`, at 0x0075EDDC (disc)
 * Callee   : `sub_75EECC`, at 0x0075EECC (disc)
 * Callee   : `sub_75EF8C`, at 0x0075EF8C (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 324 bytes at
 *            0x0075ADA0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callees at their
 * retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_75ADA0.c
 *     disc: match: 324 bytes at 0x75ADA0
 *
 * What the code does
 * ------------------
 * It calls `sub_75EACC` and passes it four arguments: the address of a
 * local of its frame; the float field at 0x0 of its second argument; the
 * float field at 0x4 of its second argument; and the float field at 0x8
 * of its second argument. It then calls `sub_75EDDC` and passes it three
 * arguments: the address of a local of its frame; the address of a local
 * of its frame; and its third argument. It then calls `sub_75ED1C` and
 * passes it three arguments: the address of a local of its frame; its
 * third argument; and the float field at 0xC of its second argument. It
 * then calls `sub_75EECC` and passes it two arguments: the address of a
 * local of its frame and the address of a local of its frame. It then
 * calls `sub_75EDDC` and passes it three arguments: the address of a
 * local of its frame; the address of a local of its frame; and the
 * address of a local of its frame. It then calls `sub_75ED68` and passes
 * it two arguments: its third argument and the address of a local of its
 * frame. It then calls `sub_75EF8C` and passes it two arguments: the
 * address of a local of its frame and the result of the sixth call. It
 * then calls `sub_75ED1C` and passes it three arguments: the address of a
 * local of its frame; the address of a local of its frame; and the float
 * field at 0xC of its second argument. It then calls `sub_75EECC` and
 * passes it two arguments: the address of a local of its frame and the
 * address of a local of its frame. It then calls `sub_75ECC8` and passes
 * it three arguments: its first argument; the address of a local of its
 * frame; and the address of a local of its frame. It returns its first
 * argument.
 *
 * The extent
 * ----------
 * A frame and ten calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The frame
 * ---------
 * The locals `l0`, `l4`, `l2`, `l1` and `l3` are in the frame of 304
 * bytes, above the 112 bytes it starts with - the link area and the
 * parameter area of the calls it makes - and below the registers it
 * saves; the size of the frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The result of `sub_75ECC8`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The result of `sub_75ED1C`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The result of `sub_75EDDC`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The result of `sub_75EECC`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The result of `sub_75EF8C`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_75ADA0_s0` stands for what a pointer points to: only the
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
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_75ADA0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_75ADA0_s0;
struct sub_75ADA0_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};

extern void sub_75EACC(char *, float, float, float);
extern int sub_75ECC8(int, char *, char *);
extern int sub_75ED1C(char *, char *, float);
extern float sub_75ED68(char *, char *);
extern int sub_75EDDC(char *, char *, char *);
extern int sub_75EECC(char *, char *);
extern int sub_75EF8C(char *, float);

int sub_75ADA0(int p0, struct sub_75ADA0_s0 *p1, char *p2)
{
    char l0[20];
    char l4[32];
    char l2[20];
    char l1[20];
    char l3[20];
    sub_75EACC(l2, p1->f_0, p1->f_4, p1->f_8);
    sub_75EDDC(l1, l2, p2);
    sub_75ED1C(l3, p2, p1->f_c);
    sub_75EECC(l1, l3);
    sub_75EDDC(l4, l1, l2);
    float r5 = sub_75ED68(p2, l2);
    sub_75EF8C(l2, r5);
    sub_75ED1C(l0, l1, p1->f_c);
    sub_75EECC(l2, l0);
    sub_75ECC8(p0, l2, l4);
    return p0;
}
