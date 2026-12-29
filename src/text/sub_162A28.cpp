/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_162A28`
 * Address  : 0x00162A28 (disc)
 * Extent   : 0x00162A28 .. 0x00162B18 (240 bytes, 60 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892B3C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_162A28.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor.h"

typedef struct {
    char gap[4]; Entry *node; char pad[12]; Phase phase;
    char data[24]; float duration; int count;
} Action;
extern "C" unsigned char sub_11330(Entry *);

extern "C" void sub_162A28(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        if (sub_11330(a->node))
            change(p, a->count ? 2 : 1);
        break;
    case 1:
        if (g_10731D00.now - p->start > a->duration)
            change(p, 2);
    }
}
