/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_E4D30`
 * Address  : 0x000E4D30 (disc)
 * Extent   : 0x000E4D30 .. 0x000E4DF0 (192 bytes, 48 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_E4D30.cpp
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

typedef struct {
    char pad[16];
    Unit *unit;
    int id;
} Action;

extern "C" int sub_10DC0(Entry *);
extern "C" Byte sub_11330(Entry *);

extern "C" int sub_E4D30(Action *a)
{
    bool busy = a->id != -1 && sub_10DC0(a->unit->entry) == a->id && !sub_11330(a->unit->entry);
    if (!busy) {
        int id = a->unit->table->query(a->unit, 7);
        return sub_BEE48(a->unit, id, 1);
    }
    return 0;
}
