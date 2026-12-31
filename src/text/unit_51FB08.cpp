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
 * Symbol   : `sub_51FB08`
 * Address  : 0x0051FB08
 * Extent   : 0x0051FB08 .. 0x0051FC60 (344 bytes, 86 instructions)
 * Symbol   : `sub_51FC60`
 * Address  : 0x0051FC60
 * Extent   : 0x0051FC60 .. 0x0051FC88 (40 bytes, 10 instructions)
 * Callee   : `sub_252918`, at 0x00252918 (disc)
 * Callee   : `sub_49D4F8`, at 0x0049D4F8 (disc)
 * Callee   : `sub_49E428`, at 0x0049E428 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A7610 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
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
 * of the European disc, 384 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * sub_51FB08 releases a live entry and returns its index to the pool.
 * * sub_51FC60 releases the handle stored at offset 0x64.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (2 of its 2 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_51FB08` are a `nop` the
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

#include "item_pool.h"

extern "C" {
extern void sub_252918(unsigned short);
extern void sub_49E428(void *, void *);
extern void sub_49D4F8(void *, void *);
}

extern "C" unsigned char sub_51FB08(unsigned h)
{
    Item *e = find_item(h);
    if (e->type != 0xffff) {
        if (g_1064FC80->callback)
            g_1064FC80->callback(e);
        e->type = 0xffff;
        e->state = 0;
        g_1064FC80->indices[g_1064FC80->count++] = h;
        unsigned short index = e - g_1064FC80->items;
        if (e->flags & 0x800)
            sub_252918(index);
        sub_49E428(e->f_80, e->f_88);
        sub_49D4F8(e->f_80, e->f_88);
    }
    return 1;
}

extern "C" unsigned char sub_51FC60(Item *entry)
{
    return sub_51FB08(entry->key);
}
