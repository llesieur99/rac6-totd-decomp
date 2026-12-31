/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: a routine and the functions that call
 * it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6FB4D4`
 * Address  : 0x006FB4D4
 * Extent   : 0x006FB4D4 .. 0x006FB518 (68 bytes, 17 instructions)
 * Symbol   : `sub_6FB518`
 * Address  : 0x006FB518
 * Extent   : 0x006FB518 .. 0x006FB554 (60 bytes, 15 instructions)
 * Symbol   : `sub_6FB554`
 * Address  : 0x006FB554
 * Extent   : 0x006FB554 .. 0x006FB590 (60 bytes, 15 instructions)
 * Symbol   : `sub_6FB590`
 * Address  : 0x006FB590
 * Extent   : 0x006FB590 .. 0x006FB5CC (60 bytes, 15 instructions)
 * Symbol   : `sub_6FB5CC`
 * Address  : 0x006FB5CC
 * Extent   : 0x006FB5CC .. 0x006FB60C (64 bytes, 16 instructions)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -fno-exceptions
 *            -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 312 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_6FB4D4`.  Copies `n` bytes from `src` to `dst` in reverse order.
 * * `sub_6FB518`, `sub_6FB554`.  Return the 32-bit argument byte-reversed.
 * * `sub_6FB590`, `sub_6FB5CC`.  Return the 16-bit argument byte-reversed.
 *
 * What is still a hypothesis
 * --------------------------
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

void sub_6FB4D4(const void *src, void *dst, int n)
{
    const unsigned char *s = (const unsigned char *)src;
    unsigned char *d = (unsigned char *)dst;
    int i;
    for (i = 0; i < n; i++)
        d[i] = s[n - i - 1];
}

unsigned int sub_6FB518(unsigned int p0)
{
    unsigned int l0;
    l0 = p0;
    sub_6FB4D4(&p0, &l0, 4);
    return l0;
}

unsigned int sub_6FB554(unsigned int p0)
{
    unsigned int l0;
    l0 = p0;
    sub_6FB4D4(&p0, &l0, 4);
    return l0;
}

unsigned short sub_6FB590(unsigned short p0)
{
    unsigned short l0;
    l0 = p0;
    sub_6FB4D4(&p0, &l0, 2);
    return l0;
}

short sub_6FB5CC(unsigned short p0)
{
    unsigned short l0;
    l0 = p0;
    sub_6FB4D4(&p0, &l0, 2);
    return l0;
}
