/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_10DF70`
 * Address  : 0x0010DF70 (disc)
 * Extent   : 0x0010DF70 .. 0x0010DFB0 (64 bytes, 16 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00891508 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only sub_10DF70.cpp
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
    char pad[4]; Entry *entry; char pad8[8]; Unit *unit;
    Phase phase;
    int index;
    float low, high;
} Action;
extern struct Clock g_10731D00;
extern "C" void sub_10DF70(Action *a)
{
    change(&a->phase,a->unit->f5b4 == 4 ? 3 : 0);
}
