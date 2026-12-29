/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_128848`: a routine of four calls and three branches.
 * * `sub_128900`: a routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_128848`
 * Address  : 0x00128848 (disc)
 * Extent   : 0x00128848 .. 0x00128900 (184 bytes, 46 instructions)
 * Symbol   : `sub_128900`
 * Address  : 0x00128900 (disc)
 * Extent   : 0x00128900 .. 0x00128954 (84 bytes, 21 instructions)
 * Callee   : `sub_19BEE8`, at 0x0019BEE8 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_C2690`, at 0x000C2690 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_128848.cpp
 *
 * The source of `sub_128848` and `sub_128900` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "action_query_e4d00.h"

typedef struct { char pad[16]; Unit *unit; } Action;

extern "C" Byte sub_19BEE8(Unit *);

extern "C" Byte sub_11190(void *);

extern "C" int sub_128848(Action *a)
{
    void *handle;
    bool valid = sub_19BEE8(a->unit) &&
        (handle = (char *)a->unit + 600) && sub_11190(handle);
    if (!valid)
        return 0;
    int id = a->unit->table->query(a->unit, 4);
    return sub_BEE48(a->unit, id, 1);
}

typedef struct { char pad[16]; void *unit; } Action_128900;

extern "C" unsigned char sub_C2690(void *);

extern "C" int sub_128900(Action_128900 *a)
{
    if ((unsigned char)sub_128848((Action *)a))
        return 1;
    return sub_C2690(a->unit);
}
