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
 * Symbol   : `sub_758774`
 * Address  : 0x00758774
 * Extent   : 0x00758774 .. 0x007587F4 (128 bytes, 32 instructions)
 * Symbol   : `sub_758864`
 * Address  : 0x00758864
 * Extent   : 0x00758864 .. 0x00758884 (32 bytes, 8 instructions)
 * Symbol   : `sub_758884`
 * Address  : 0x00758884
 * Extent   : 0x00758884 .. 0x007588B8 (52 bytes, 13 instructions)
 * Symbol   : `sub_7588B8`
 * Address  : 0x007588B8
 * Extent   : 0x007588B8 .. 0x007588EC (52 bytes, 13 instructions)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 264 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_758774`.  Hashes up to 100 signed bytes and sets the high bit.
 * * `sub_758864`.  Hashes the inline or allocated string.
 * * `sub_758884`.  Stores the string hash.
 * * `sub_7588B8`.  Stores the string hash.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (1 of its 4 functions differs).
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

struct string {
    unsigned int field_0;
    union { signed char local[16]; signed char *heap; } data;
    unsigned int length, capacity;
};

unsigned int sub_758774(const signed char *s)
{
    unsigned int hash = 0;
    int count = 100;
    int c;
    while ((c = *s++) && count-- > 0) {
        hash = c + (hash << 6) + (hash << 16) - hash;
    }
    return hash | 0x80000000u;
}

unsigned int sub_758864(const struct string *s)
{
    return sub_758774(s->capacity > 15 ? s->data.heap : s->data.local);
}

void sub_758884(unsigned int *out, const struct string *s)
{
    *out = sub_758864(s);
}

void sub_7588B8(unsigned int *out, const struct string *s)
{
    *out = sub_758864(s);
}
