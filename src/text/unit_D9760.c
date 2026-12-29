/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_D9760`: a routine of four calls and 27 branches.
 * * `sub_D9B20`: a routine of five calls and 24 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D9760`
 * Address  : 0x000D9760 (disc)
 * Extent   : 0x000D9760 .. 0x000D9B20 (960 bytes, 240 instructions)
 * Symbol   : `sub_D9B20`
 * Address  : 0x000D9B20 (disc)
 * Extent   : 0x000D9B20 .. 0x000D9E78 (856 bytes, 214 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890790, 0x00890798, 0x0089079C, 0x008907A0, 0x008907A4,
 *            0x008907A8, 0x008907AC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_D9760.c
 *
 * The source of `sub_D9760` and `sub_D9B20` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is in C, though the game's own files are C++ where these
 * functions lie: the same statements in C++ give other bytes for one of
 * them, and no C++ form that gives the disc's is known (docs/COMPILER.md,
 * the language of the game's files).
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
    char pad_0[0x10];
    Unit *unit;
    Phase phase;
    Word state, kind;
    float f28;
    Word f2c;
    float f30;
    Word f34, f38;
    float f3c, f40, f44, f48;
    _Bool f4c;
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

void sub_D9B20(Action *a)
{
    sub_D9760(a);
    a->state = 1;
    a->f4c = 0;
    a->f2c = find_clip(a->unit, 11, a->unit->f5b4);
    a->f34 = find_clip(a->unit, 10, a->unit->f5b4);
    change(&a->phase, 0);
}
