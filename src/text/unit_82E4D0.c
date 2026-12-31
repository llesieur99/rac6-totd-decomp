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
 * Symbol   : `sub_82E4D0`
 * Address  : 0x0082E4D0
 * Extent   : 0x0082E4D0 .. 0x0082E6D8 (520 bytes, 130 instructions)
 * Symbol   : `sub_82E6D8`
 * Address  : 0x0082E6D8
 * Extent   : 0x0082E6D8 .. 0x0082E6E0 (8 bytes, 2 instructions)
 * Callee   : `sub_824368`, at 0x00824368 (disc)
 * Callee   : `sub_8144E0`, at 0x008144E0 (disc)
 * Global   : `g_10143D60`, at 0x10143D60 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AD3B8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 528 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_82E4D0`: reads a signed integer from a string, in the manner of `strtol`.
 * * `sub_82E6D8`: the same with no overflow flag.
 *
 * What is still a hypothesis
 * --------------------------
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

extern const short *g_10143D60;
unsigned long sub_824368(const char *, char **, int, int *);
int *sub_8144E0(void);
long sub_82E4D0(const char *s, char **endptr, int base, int *overflow);
long sub_82E6D8(const char *s, char **endptr, int base);

long sub_82E4D0(const char *s, char **endptr, int base, int *overflow)
{
    const char *sc;
    char *se;
    char sign;
    unsigned long x;

    if (endptr == 0)
        endptr = &se;
    for (sc = s; g_10143D60[(unsigned char)*sc] & 0x144; ++sc)
        ;
    sign = *sc == '-' || *sc == '+' ? *sc++ : '+';
    x = sub_824368(sc, endptr, base, overflow);
    if (sc == *endptr)
        *endptr = (char *)s;
    if ((s == *endptr && x != 0) || (sign == '+' && 0x7FFFFFFF < x)
        || (sign == '-' && 0x80000000 < x)) {
        *sub_8144E0() = 0x8001001C;
        if (overflow != 0)
            *overflow = 1;
        return sign == '-' ? (long)0x80000000 : 0x7FFFFFFF;
    }
    return (long)(sign == '-' ? -x : x);
}

long sub_82E6D8(const char *s, char **endptr, int base)
{
    return sub_82E4D0(s, endptr, base, 0);
}
