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
 * Symbol   : `sub_463070`
 * Address  : 0x00463070
 * Extent   : 0x00463070 .. 0x00463180 (272 bytes, 68 instructions)
 * Symbol   : `sub_463180`
 * Address  : 0x00463180
 * Extent   : 0x00463180 .. 0x00463190 (16 bytes, 4 instructions)
 * Callee   : `sub_24F208`, at 0x0024F208 (disc)
 * Callee   : `sub_24F998`, at 0x0024F998 (disc)
 * Callee   : `sub_252508`, at 0x00252508 (disc)
 * Callee   : `sub_252698`, at 0x00252698 (disc)
 * Callee   : `sub_46A3C8`, at 0x0046A3C8 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A5E88, 0x008A5E98 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 288 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_463070`. Looks up a state object, checks a flag on its member at 0x40,
 *   and either activates/updates or deactivates the block at +0x88D4.
 * * `sub_463180`. Calls `sub_463070` with (-1.0f, -1.0f, -1.0f).
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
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

struct State {
    char pad[0x40];
    void *object;
};

struct Block {
    char pad[0x34];
    int active;
    char gap[0x200];
    float x;
    float y;
    float z;
};

extern "C" {
State *sub_46A3C8(void *obj);
bool sub_24F208(void *obj, int id);
char *sub_252698(void *obj);
void sub_24F998(Block *b);
void sub_252508(Block *b);

void sub_463070(void *object, float x, float y, float z)
{
    State *s = sub_46A3C8(object);
    void *inner = s ? s->object : 0;
    if (inner && sub_24F208(inner, 185)) {
        Block *b = (Block *)(sub_252698(s->object) + 0x88D4);
        if (y > 0.0f) {
            if (!b->active) {
                sub_24F998(b);
            }
            b->x = x;
            b->y = y;
            b->z = z;
        } else if (b->active) {
            sub_252508(b);
        }
    }
}

void sub_463180(void *object)
{
    sub_463070(object, -1.0f, -1.0f, -1.0f);
}
}
