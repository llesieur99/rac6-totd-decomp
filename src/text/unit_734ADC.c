/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_734ADC`
 * Address  : 0x00734ADC
 * Extent   : 0x00734ADC .. 0x00734B04 (40 bytes, 10 instructions)
 * Symbol   : `sub_734B04`
 * Address  : 0x00734B04
 * Extent   : 0x00734B04 .. 0x00734B40 (60 bytes, 15 instructions)
 * Symbol   : `sub_734B40`
 * Address  : 0x00734B40
 * Extent   : 0x00734B40 .. 0x00734B68 (40 bytes, 10 instructions)
 * Callee   : `sub_720A68`, at 0x00720A68 (disc)
 * Callee   : `sub_769FCC`, at 0x00769FCC (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O1 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 140 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_734ADC`.  Returns the result of calling `sub_720A68` on the pointer at 8.
 * * `sub_734B04`.  Passes that result and the address of the field at 12 to `sub_769FCC`.
 * * `sub_734B40`.  Reads the word through the pointer at the returned address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (2 of its 3 functions differ).
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct sub_734ADC_s0 {
    char pad_0[0x8];
    const char *f_8;
    unsigned int **f_c;
};

extern struct sub_769FCC_s0 *sub_720A68(const char *);
extern unsigned int **sub_769FCC(struct sub_769FCC_s0 *, unsigned int ***);

struct sub_769FCC_s0 *sub_734ADC(struct sub_734ADC_s0 *p0)
{
    struct sub_769FCC_s0 *r0 = sub_720A68(p0->f_8);
    return r0;
}

unsigned int **sub_734B04(struct sub_734ADC_s0 *p0)
{
    return sub_769FCC(sub_734ADC(p0), &p0->f_c);
}

unsigned int sub_734B40(struct sub_734ADC_s0 *p0)
{
    return **sub_734B04(p0);
}
