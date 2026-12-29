/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_FD350`: a routine of five calls and 26 branches.
 * * `sub_FD6E8`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_FD350`
 * Address  : 0x000FD350 (disc)
 * Extent   : 0x000FD350 .. 0x000FD6E8 (920 bytes, 230 instructions)
 * Symbol   : `sub_FD6E8`
 * Address  : 0x000FD6E8 (disc)
 * Extent   : 0x000FD6E8 .. 0x000FD728 (64 bytes, 16 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089101C, 0x00891020, 0x00891024, 0x00891028, 0x0089102C,
 *            0x00891030 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_FD350.cpp
 *
 * The source of `sub_FD350` and `sub_FD6E8` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "clip_pick.h"

typedef struct {
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    Word f14, index;
} Action;

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" void sub_FD350(Action *a)
{
    Unit *u = a->unit;
    a->index = pick_clip(u, 8, u->f5b4);
    if (a->index != -1) {
        Word random = next_random();
        Unit *unit = a->unit;
        Entry *entry = unit->entry;
        float fraction = (random >> 7) * (1.f / 16777216.f);
        float rate = fraction * (1.1f - 0.9f) + 0.9f;
        sub_11230(entry, &entry->model->clips[a->index], 0.f, rate, 0.05f);
    }
}

struct sub_FD6E8_s0 {
    char pad_0[0x14];
    int f_14;
    char pad_18[8];
    int f_20;
};

extern "C" void sub_FD6E8(struct sub_FD6E8_s0 *p0)
{
    p0->f_14 = 1;
    sub_FD350((Action *)((unsigned int)p0));
    p0->f_20 = 0;
}
