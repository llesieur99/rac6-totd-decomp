/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_FF178`: a routine of five calls and 26 branches.
 * * `sub_FF578`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_FF178`
 * Address  : 0x000FF178 (disc)
 * Extent   : 0x000FF178 .. 0x000FF4C0 (840 bytes, 210 instructions)
 * Symbol   : `sub_FF578`
 * Address  : 0x000FF578 (disc)
 * Extent   : 0x000FF578 .. 0x000FF5B8 (64 bytes, 16 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089108C, 0x0089109C, 0x008910C0, 0x008910C4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_FF178.cpp
 *
 * The source of `sub_FF178` and `sub_FF578` is by cadelass, who wrote it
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
    unsigned char tries, played;
} Action;

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" void sub_FF178(Action *a)
{
    if (++a->tries <= 4) {
        Unit *u = a->unit;
        Word i = pick_clip(u, 7, u->f5b4);
        if (i != -1) {
            sub_11230(u->entry, &u->entry->model->clips[i], 0.0f, 1.0f, 0.1f);
        }
        a->played = 1;
    }
}

struct sub_FF578_s0 {
    char pad_0[0x14];
    unsigned char f_14;
    unsigned char f_15;
};

extern "C" void sub_FF578(struct sub_FF578_s0 *p0)
{
    sub_FF178((Action *)((unsigned int)p0));
    p0->f_14 = 0;
    p0->f_15 = 1;
}
