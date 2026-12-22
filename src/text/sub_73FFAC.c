/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0073FFAC
 * Extent   : 0x0073FFAC .. 0x00740034 (136 bytes, 34 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_72108C`, at 0x0072108C (disc)
 * Callee   : `sub_734ADC`, at 0x00734ADC (disc)
 * Callee   : `sub_769FCC`, at 0x00769FCC (disc)
 * Callee   : `sub_79A530`, at 0x0079A530 (disc)
 * Callee   : `sub_7A5858`, at 0x007A5858 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 136 bytes at
 *            0x0073FFAC are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callees at their
 * retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_73FFAC.c
 *     disc: match: 136 bytes at 0x73FFAC
 *
 * What the code does
 * ------------------
 * It calls `sub_7A5858` and `sub_734ADC` and `sub_769FCC` and
 * `sub_79A530` and `sub_72108C`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_73FFAC_s0`, `struct sub_73FFAC_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_73FFAC` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_73FFAC_s0;
struct sub_73FFAC_s1;
struct sub_73FFAC_s0 {
    char pad_0[0x8];
    unsigned int f_8;
};
struct sub_73FFAC_s1 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_72108C(unsigned int, char *, int);
extern int sub_734ADC(char *);
extern int sub_769FCC(int, char *);
extern void sub_79A530(int, char *);
extern void sub_7A5858(char *);

void sub_73FFAC(struct sub_73FFAC_s0 *p0, struct sub_73FFAC_s1 *p1)
{
    unsigned int l0;
    l0 = p1->f_c;
    sub_7A5858(p1);
    int r1 = sub_734ADC(p0);
    int r2 = sub_769FCC(r1, &l0);
    char *q0 = (char *)p0 + 0xC;
    sub_79A530(r2, q0);
    sub_72108C(p0->f_8, &l0, 0);
}
