/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and 25 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x00152B80 (disc)
 * Extent   : 0x00152B80 .. 0x00152F48 (968 bytes, 242 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11E60`, at 0x00011E60 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008927AC, 0x008927B0, 0x008927B4, 0x008927B8,
 *            0x008927BC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_152B80.c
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

#include "clip_scan_mixed.h"

typedef struct {
    char pad_0[4];
    Entry *entry;
    char pad_8[8];
    Unit *unit;
    Phase phase;
    char pad_20[4];
    float wait;
} Action;

extern float sub_11E60(Entry *, Word);
extern void sub_11230(Entry *, Clip *, float, float, float);

void sub_152B80(Action *a)
{
    Unit *u = a->unit;
    Word i = pick_clip(u, 28, u->f5b4);
    float start = sub_11E60(a->entry, i);
    sub_11230(a->entry, &a->entry->model->clips[i], start, 1.0f, 0.05f);
    {
        Word random = next_random();
        float fraction = (random >> 7) * (1.f / 16777216.f);
        a->wait = fraction * (2.0f - 1.0f) + 1.0f;
    }
    change(&a->phase, 0);
}
