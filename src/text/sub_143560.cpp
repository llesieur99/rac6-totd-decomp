/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_143560`
 * Address  : 0x00143560 (disc)
 * Extent   : 0x00143560 .. 0x00143628 (200 bytes, 50 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_143560.cpp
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

#include "action_query_e4d00.h"
typedef struct { char gap[16]; Unit *unit; char pad[12]; unsigned long long ref; } Action;
extern "C" Byte sub_11190(void *);

extern "C" int sub_143560(Action *a)
{
    char *h = (char *)a->unit + 600;
    bool valid = h && sub_11190(h);
    bool busy = valid && sub_11190(&a->ref);
    if (busy)
        return 0;
    {
        int id = a->unit->table->query(a->unit, 20);
        return sub_BEE48(a->unit, id, 1);
    }
}
