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
 * Symbol   : `sub_7AD9A4`
 * Address  : 0x007AD9A4
 * Extent   : 0x007AD9A4 .. 0x007ADB9C (504 bytes, 126 instructions)
 * Symbol   : `sub_7ADB9C`
 * Address  : 0x007ADB9C
 * Extent   : 0x007ADB9C .. 0x007ADBA8 (12 bytes, 3 instructions)
 * Symbol   : `sub_7ADBA8`
 * Address  : 0x007ADBA8
 * Extent   : 0x007ADBA8 .. 0x007ADBD8 (48 bytes, 12 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AC1C8 (disc)
 * File TOC : 0x008593FC (disc)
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
 * of the European disc, 564 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_7AD9A4`.  Updates a scaled position, clamping or reflecting at the limits.
 * * `sub_7ADB9C`.  Returns the address of the position.
 * * `sub_7ADBA8`.  Updates the position and returns its address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (3 of its 3 functions differ).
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

struct Track {
    int length;
    int repeats;
    unsigned char reflect;
    float scale;
    int offset;
    unsigned char reset;
    int position;
    unsigned char active;
};

void sub_7AD9A4(struct Track *p, const int *time)
{
    int pos;
    if (p->reset)
        p->offset = (int)(p->offset / p->scale) - *time;
    pos = *time + p->offset;
    p->position = pos;
    p->reset = 0;
    if (p->scale != 1.0f)
        p->position = (int)(p->scale * pos);
    p->active = 1;
    if (p->position < 0) {
        p->active = 0;
        p->position = 0;
        return;
    }
    int limited = p->repeats && p->length;
    if (limited && p->repeats * p->length < p->position) {
        p->active = 0;
        p->position = p->repeats * p->length;
    }
    if (p->length) {
        if (!p->reflect) {
            if (limited && p->position == p->repeats * p->length) {
                p->position = p->length;
                return;
            }
        } else {
            if ((p->position / p->length) % 2 > 0) {
                p->position = p->length - p->position % p->length;
                return;
            }
        }
        p->position %= p->length;
    }
}

void *sub_7ADB9C(void *p)
{
    return (void *)((char *)p + 24);
}

void *sub_7ADBA8(struct Track *p, const int *time)
{
    sub_7AD9A4(p, time);
    return sub_7ADB9C(p);
}
