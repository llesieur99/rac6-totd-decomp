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
 * Symbol   : `sub_824368`
 * Address  : 0x00824368
 * Extent   : 0x00824368 .. 0x008246A8 (832 bytes, 208 instructions)
 * Symbol   : `sub_8246A8`
 * Address  : 0x008246A8
 * Extent   : 0x008246A8 .. 0x008246B0 (8 bytes, 2 instructions)
 * Callee   : `sub_81A7C8`, at 0x0081A7C8 (disc)
 * Callee   : `sub_8144E0`, at 0x008144E0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor gives
 *            the functions
 * Slot     : 0x008AD160 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10143D60`, at 0x10143D60 (disc)
 * Strings  : 0x10048E98 (disc), the two static tables of `sub_824368`
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -fno-tree-vrp -falign-functions=4 -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 840 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_824368`.  Parses an unsigned integer and optionally reports overflow.
 * * `sub_8246A8`.  Calls the parser without an overflow flag.
 *
 * What is still a hypothesis
 * --------------------------
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The flag.  `-fno-tree-vrp`: with value range propagation GCC 4.1.1
 *   turns the `n > 0` test that follows `n < 0` into `bne`; the retail
 *   code has `ble` on the same compare.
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

extern const unsigned short *g_10143D60;
extern const char *sub_81A7C8(const void *, int, unsigned int);
extern int *sub_8144E0(void);

static inline int lower(int c)
{
    if (g_10143D60[c] & 2)
        c += 32;
    return c;
}

unsigned long sub_824368(const char *s, char **end, int base, int *error)
{
    int n;
    const char *sc;
    char sign;
    const char *sd;
    char digit;
    unsigned long x;
    const char *s1;
    unsigned long y;
    const char *s2;
    static const char digits[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    static const char ndigs[] = {0,0,33,21,17,14,13,12,11,11,10,10,9,9,9,9,9,8,8,8,8,8,8,8,7,7,7,7,7,7,7,7,7,7,7,7,7};

    if (error)
        *error = 0;
    for (sc = s; g_10143D60[(unsigned char)*sc] & 0x144; ++sc)
        ;
    sign = *sc == '-' || *sc == '+' ? *sc++ : '+';

    if (base < 0 || base == 1 || base > 36) {
        if (end)
            *end = (char *)s;
        return 0;
    }
    if (base > 0) {
        if (base == 16 && *sc == '0' && (sc[1] == 'x' || sc[1] == 'X'))
            sc += 2;
    } else if (*sc != '0')
        base = 10;
    else if (sc[1] == 'x' || sc[1] == 'X') {
        base = 16;
        sc += 2;
    } else
        base = 8;

    for (s1 = sc; *sc == '0'; ++sc)
        ;
    for (x = 0, y = 0, digit = 0, s2 = sc; (sd = sub_81A7C8(digits, lower((unsigned char)*sc), base)) != 0; ++sc) {
        y = x;
        digit = sd - digits;
        x = x * base + digit;
    }
    if (s1 == sc) {
        if (end)
            *end = (char *)s;
        return 0;
    }
    n = sc - s2 - ndigs[base];
    if (n < 0)
        ;
    else if (0 < n || x < x - digit || (x - digit) / base != y) {
        *sub_8144E0() = 0x8001001c;
        x = ~0UL;
        if (error)
            *error = 1;
        sign = '+';
    }
    if (sign == '-')
        x = 0 - x;
    if (end)
        *end = (char *)sc;
    return x;
}

unsigned long sub_8246A8(const char *input, char **end, int base)
{
    return sub_824368(input, end, base, 0);
}
