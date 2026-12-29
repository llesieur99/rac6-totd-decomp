/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Includes the section alignment nop at 0x16CB1C.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_16CA90`
 * Address  : 0x0016CA90 (disc)
 * Extent   : 0x0016CA90 .. 0x0016CB50 (192 bytes, 48 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_16D740`, at 0x0016D740 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892D38 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_16CA90.cpp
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
typedef struct { char gap[4]; Entry *node; char gap8[8]; Unit *unit; Phase phase; char gap20[16]; Vec dir; float speed,vertical,time,save1,save2; unsigned char flag; } Action;
/* change reads g_10731D00. */

extern "C" unsigned char sub_11190(Handle *);
extern "C" void sub_16D740(Action *);
static inline bool busy(Handle *h) { return h && sub_11190(h); }
extern "C" void sub_16CA90(Action *a)
{
    if ((bool)(!a->flag && busy(&a->unit->handle))) {
        change(&a->phase,0);
        a->flag=1;
    }
    sub_16D740(a);
}
