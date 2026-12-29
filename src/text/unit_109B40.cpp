/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_109B40`: a leaf routine.
 * * `sub_109BD8`: a routine of five calls and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_109B40`
 * Address  : 0x00109B40 (disc)
 * Extent   : 0x00109B40 .. 0x00109B48 (8 bytes, 2 instructions)
 * Symbol   : `sub_109BD8`
 * Address  : 0x00109BD8 (disc)
 * Extent   : 0x00109BD8 .. 0x00109D38 (352 bytes, 88 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_18B380`, at 0x0018B380 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089136C, 0x00891370, 0x00891374, 0x00891378 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_109B40.cpp
 *
 * The source of `sub_109BD8` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file and share
 * their types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor.h"

struct Aim {
    char pad_0[0x1F0];
    Vec point;
};

struct Action {
    char pad_0[4];
    Entry *entry;
    char pad_8[8];
    Unit *unit;
    bool pending;
};

extern "C" {
float sub_12B60(Entry *);
Vec sub_13310(const Handle *);
void sub_18B380(Unit *, const Vec *);
}

static inline Entry *find_entry(Handle h)
{
    Word id = (h & g_10027BE0) >> g_10027BC0;
    Word index = id & 0xffff;
    if (index > g_1064FC80.last)
        return 0;
    Entry *entry = &g_1064FC80.entries[index];
    int different = (int)((entry->id - id) | (id - entry->id)) >> 31;
    return (Entry *)((Word)entry & ~different);
}

extern "C" Unit *sub_109B40(Action *a)
{
    return a->unit;
}

static inline bool aimed_point(Unit *unit, Vec &point)
{
    Entry *entry = find_entry(unit->handle);
    if (entry) {
        Unit *target = entry->unit;
        if (target) {
            Aim *aim = (Aim *)target->table->get(target, 218);
            if (aim) {
                point = aim->point;
                return true;
            }
        }
    }
    return false;
}

extern "C" void sub_109BD8(Action *a)
{
    float left = sub_12B60(a->entry);
    if (a->pending && left > 21.0f) {
        a->pending = false;
        Vec point;
        if (!aimed_point(a->unit, point))
            point = sub_13310(&a->unit->handle);
        sub_18B380(sub_109B40(a), &point);
    }
}
