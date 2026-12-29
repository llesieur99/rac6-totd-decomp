/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_F1CB8`: a routine of six calls and 29 branches.
 * * `sub_F2640`: a routine of five calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_F1CB8`
 * Address  : 0x000F1CB8 (disc)
 * Extent   : 0x000F1CB8 .. 0x000F20E8 (1072 bytes, 268 instructions)
 * Symbol   : `sub_F2640`
 * Address  : 0x000F2640 (disc)
 * Extent   : 0x000F2640 .. 0x000F29C8 (904 bytes, 226 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890D4C, 0x00890D54, 0x00890D58, 0x00890D5C, 0x00890D60,
 *            0x00890D64, 0x00890D68, 0x00890D6C, 0x00890D84 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_F1CB8.cpp
 *
 * The source of `sub_F1CB8` and `sub_F2640` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "action_clip.h"

typedef struct {
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    Phase phase;
    char pad20[16];
    struct { int f0, count; } *path;
    int step, way;
    char f3c[4];
    float wait;
} Action;

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" Word sub_10DC0(Entry *);

extern "C" void sub_F1CB8(Action *a)
{
    Unit *u;
    Word i;
    int next = a->step + a->way;
    if (next >= a->path->count) {
        --a->step;
        a->way = -1;
    } else if (next < 0) {
        a->way = 1;
        a->step = 1;
    } else {
        a->step = next;
    }
    u = a->unit;
    i = pick_clip(u, 2, u->f5b4);
    if (i != sub_10DC0(a->entry))
        sub_11230(a->entry, &a->entry->model->clips[i], 0.0f, 1.0f, 0.2f);
    {
        Word random = next_random();
        float fraction = (random >> 7) * (1.f / 16777216.f);
        a->wait = fraction * (6.0f - 0.1f) + 0.1f;
    }
    change(&a->phase, 0);
}

typedef struct {
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    Phase phase;
} Action_F2640;

extern "C" void sub_F2640(Action_F2640 *a)
{
    Unit *u = a->unit;
    Word i = pick_clip(u, 14, u->f5b4);
    if (i != -1) {
        sub_11230(a->entry, &a->entry->model->clips[i], 0.0f, 1.0f, 0.05f);
        change(&a->phase, 1);
    } else {
        sub_F1CB8((Action *)a);
    }
}
