/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and 27 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x000D9760 (disc)
 * Extent   : 0x000D9760 .. 0x000D9B20 (960 bytes, 240 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890798, 0x0089079C, 0x008907A0, 0x008907A4, 0x008907A8,
 *            0x008907AC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_D9760.c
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
    Word kind;
    float f04, f08, f0c, f10, f14, f18;
} Parameters;

typedef struct {
    Parameters *data;
    Word unknown, kind;
} Tagged;

typedef struct {
    char pad[16];
    Unit *unit;
    Phase phase;
    Word state, kind;
    float f28;
    Word f2c;
    float f30;
    Word f34, f38;
    float f3c, f40, f44, f48;
    unsigned char f4c;
} Action;

void sub_D9760(Action *a)
{
    Unit *u = a->unit;
    Tagged *tag = (Tagged *)((char *)u + 104);
    Parameters *p = tag->kind == 1315 ? tag->data : 0;
    if (p) {
        a->kind = p->kind;
        a->f3c = p->f0c;
        a->f40 = p->f10;
        a->f28 = p->f04;
        a->f30 = p->f08;
        a->f44 = p->f14;
        a->f48 = p->f18;
    } else {
        if (pick_clip(u, 28, u->f5b4) != -1)
            a->kind = 28;
        else
            a->kind = 1;
        a->f3c = 0.25f;
        a->f40 = 1.25f;
        a->f28 = 0.25f;
        a->f30 = 0.3f;
        a->f44 = 5.f;
        a->f48 = 225.f;
    }
}
