/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18BC0`
 * Address  : 0x00018BC0
 * Extent   : 0x00018BC0 .. 0x00018D38 (376 bytes, 94 instructions)
 * Callee   : `sub_119A0`, at 0x000119A0 (disc)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888108, 0x00888110, 0x00888114, 0x00888118, 0x0088811C,
 *            0x00888120 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_18BC0.cpp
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

#include "clip_pick.h"

struct Object {
    char pad_0[4];
    char *f_4;
    char pad_8[8];
    Unit *f_10;
    char pad_14[0x10];
    float f_24;
};

extern "C" int sub_119A0(char *);
extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" void sub_18BC0(struct Object *p0, int p1)
{
    unsigned int x = g_106755B0 * 214013u + 2531011u;

    g_106755B0 = x >> 1;
    p0->f_24 = (float)(x >> 8) * (1.0f / 16777216.0f) * 3.0f + 3.0f;
    switch (p1) {
    case 0: {
        if (sub_119A0(p0->f_4) != 1) {
            Unit *o = p0->f_10;
            Word idx = sub_14A48(o, 1);
            if (idx != -1)
                sub_11230(o->entry, &o->entry->model->clips[idx], 0.0f, 1.0f, 0.25f);
        }
        break;
    }
    case 1: {
        if (sub_119A0(p0->f_4) != 28) {
            Unit *o = p0->f_10;
            Word idx = sub_14A48(o, 28);
            if (idx == -1) {
                sub_18BC0(p0, 0);
            } else {
                sub_11230(o->entry, &o->entry->model->clips[idx], 0.0f, 1.0f, 0.25f);
            }
        }
        break;
    }
    }
}
