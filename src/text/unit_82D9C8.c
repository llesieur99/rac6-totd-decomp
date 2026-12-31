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
 * Symbol   : `sub_82D9C8`
 * Address  : 0x0082D9C8
 * Extent   : 0x0082D9C8 .. 0x0082DBB0 (488 bytes, 122 instructions)
 * Symbol   : `sub_82DBB0`
 * Address  : 0x0082DBB0
 * Extent   : 0x0082DBB0 .. 0x0082DBB8 (8 bytes, 2 instructions)
 * Callee   : `sub_8144E0`, at 0x008144E0 (disc)
 * Callee   : `sub_82DBB8`, at 0x0082DBB8 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AD3A0 (disc)
 * Global   : `g_10143D60`, at 0x10143D60 (disc)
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
 * of the European disc, 496 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_82D9C8`.  Parses a signed 64-bit integer and reports range errors.
 * * `sub_82DBB0`.  Parses without a separate error flag.
 *
 * What is still a hypothesis
 * --------------------------
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_82D9C8` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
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

typedef unsigned long long U64;
typedef long long S64;
extern unsigned short *g_10143D60;
extern U64 sub_82DBB8(const signed char *, signed char **, int, int *);
extern unsigned *sub_8144E0(void);

S64 sub_82D9C8(const signed char *text, signed char **end, int base, int *error)
{
    signed char *local;
    const signed char *p = text;
    if (!end)
        end = &local;
    while (g_10143D60[(unsigned char)*p] & 324)
        ++p;
    signed char sign;
    if (*p == '-' || *p == '+')
        sign = *p++;
    else
        sign = '+';
    U64 value = sub_82DBB8(p, end, base, error);
    if (*end == p)
        *end = (signed char *)text;
    if ((*end == text && value != 0) ||
        (sign == '+' && value > 0x7fffffffffffffffULL) ||
        (sign == '-' && value > 0x8000000000000000ULL)) {
        *sub_8144E0() = 0x8001001c;
        if (error)
            *error = 1;
        return sign == '-' ? (-0x7fffffffffffffffLL - 1) : 0x7fffffffffffffffLL;
    }
    if (sign == '-')
        value = -value;
    return value;
}

S64 sub_82DBB0(const signed char *text, signed char **end, int base)
{
    return sub_82D9C8(text, end, base, 0);
}
