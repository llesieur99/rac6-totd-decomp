/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_693E80` calls `sub_693D18`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_693D18`
 * Address  : 0x00693D18
 * Extent   : 0x00693D18 .. 0x00693E80 (360 bytes, 90 instructions)
 * Symbol   : `sub_693E80`
 * Address  : 0x00693E80
 * Extent   : 0x00693E80 .. 0x00693E90 (16 bytes, 4 instructions)
 * Callee   : `sub_6941D0`, at 0x006941D0 (disc)
 * Callee   : `sub_6943E8`, at 0x006943E8 (disc)
 * Callee   : `sub_6944A0`, at 0x006944A0 (disc)
 * Callee   : `sub_694778`, at 0x00694778 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008AA40C (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_1072A780`, at 0x1072A780 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 376 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008AA40C.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_693D18.c
 *     disc: match: 360 bytes at 0x693D18, and its TOC entries at 0x8AA40C
 *     disc: match: 16 bytes at 0x693E80, and its TOC entries at 0x8AA40C
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_693D18`.  It calls `sub_694778` and `sub_6943E8` and
 *   `sub_6941D0` and `sub_6944A0` and writes eight fields.
 * * `sub_693E80`.  It writes its second argument into the 32-bit field at
 *   0x1A80 of the object its first argument points to. It calls
 *   `sub_693D18` and passes it its first argument.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008AA40C on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_693D18_s0;
void sub_693D18(struct sub_693D18_s0 *p0);
void sub_693E80(char *p0, unsigned int p1);

struct sub_693D18_l0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned short f_10;
    unsigned short f_12;
    unsigned short f_14;
    unsigned short f_16;
};

struct sub_693D18_s0 {
    char pad_0[0x13A0];
    unsigned int f_13a0;
    unsigned int f_13a4;
    char pad_13a8[0x8];
    unsigned int f_13b0;
    unsigned int f_13b4;
    char pad_13b8[0x368];
    unsigned int f_1720;
    unsigned int f_1724;
    char pad_1728[0x8];
    unsigned int f_1730;
    unsigned int f_1734;
    char pad_1738[0x348];
    unsigned int f_1a80;
};

extern char g_1072A780[];
extern char *sub_6941D0(char *);
extern void sub_6943E8(char *);
extern void sub_6944A0(char *, char *, char *, int);
extern void sub_694778(char *, unsigned int);

void sub_693D18(struct sub_693D18_s0 *p0)
{
    struct sub_693D18_l0 l0;
    char *q0 = (char *)p0 + 0x1A84;
    sub_694778(q0, p0->f_1a80);
    sub_6943E8(&l0);
    char *r2 = sub_6941D0(g_1072A780);
    sub_6944A0(&l0, r2, q0, 0);
    p0->f_13a0 =
        (((short)l0.f_0 + (short)l0.f_10)
                & (~((int)((short)l0.f_0 + (short)l0.f_10) >> 0x1F)));
    p0->f_13a4 =
        (((short)l0.f_4 + (short)l0.f_12)
                & (~((int)((short)l0.f_4 + (short)l0.f_12) >> 0x1F)));
    p0->f_13b0 = (l0.f_c + (short)l0.f_14);
    p0->f_13b4 = (l0.f_8 + (short)l0.f_16);
    p0->f_1720 =
        (((short)l0.f_0 + (short)l0.f_10)
                & (~((int)((short)l0.f_0 + (short)l0.f_10) >> 0x1F)));
    p0->f_1724 =
        (((short)l0.f_4 + (short)l0.f_12)
                & (~((int)((short)l0.f_4 + (short)l0.f_12) >> 0x1F)));
    p0->f_1730 = (l0.f_c + (short)l0.f_14);
    p0->f_1734 = (l0.f_8 + (short)l0.f_16);
}

void sub_693E80(char *p0, unsigned int p1)
{
    *(unsigned int *)(p0 + 0x1A80) = p1;
    sub_693D18((struct sub_693D18_s0 *)p0);
}
