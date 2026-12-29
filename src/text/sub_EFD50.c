/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x000EFD50 (disc)
 * Extent   : 0x000EFD50 .. 0x000F0118 (968 bytes, 242 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890CEC, 0x00890CF0, 0x00890CF4, 0x00890CF8, 0x00890CFC,
 *            0x00890D00, 0x00890D04, 0x00890D08 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_EFD50.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 *
 * The file is in C, though the game's own files are C++ where this
 * function lies: the same statements in C++ give other bytes, and no C++
 * form that gives the disc's is known (docs/COMPILER.md, the language of
 * the game's files).
 */

#include "clip_scan.h"

typedef struct {
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    Phase phase;
    float length;
    float delay;
} Action;

extern void sub_11230(Entry *, Clip *, float, float, float);

void sub_EFD50(Action *a)
{
    Word random = next_random();
    float fraction = (random >> 7) * (1.f / 16777216.f);
    Unit *u;
    Word i;
    a->delay = fraction * (4.0f - 0.3f) + 0.3f;
    u = a->unit;
    i = pick_clip(u, 1, u->f5b4);
    sub_11230(a->entry, &a->entry->model->clips[i], 0.0f, 1.0f, 0.2f);
    change(&a->phase, 0);
}
