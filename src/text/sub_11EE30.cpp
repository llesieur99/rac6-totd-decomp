/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_11EE30`
 * Address  : 0x0011EE30 (disc)
 * Extent   : 0x0011EE30 .. 0x0011EF34 (260 bytes, 65 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891A18, 0x00891A20, 0x00891A3C, 0x00891A40 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_11EE30.cpp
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

#include "actor.h"

typedef struct { char pad0[8]; Word length; } ClipInfo;
typedef struct {
    char head[4];
    Entry *node;
    char pad8[16];
    unsigned char f24;
    Word length;
    int first, second;
    char pad28[4];
    float rate;
    unsigned char active, f49, f50;
} Action;

extern "C" int sub_10DC0(Entry *);
extern "C" int sub_11840(Entry *, int, int);
extern "C" void sub_11230(Entry *, Clip *, float, float, float);
extern "C" const ClipInfo *sub_13670(Clip *);

extern "C" void sub_11EE30(Action *a)
{
    int current = sub_10DC0(a->node);
    int index = sub_11840(a->node, 1, 0);
    if (current != index)
        sub_11230(a->node, &a->node->model->clips[index], 0.0f, 1.0f, 0.3f);
    a->first = sub_11840(a->node, 7, 0);
    a->length = sub_13670(&a->node->model->clips[a->first])->length;
    a->second = sub_11840(a->node, 31, 0);
    a->rate = 2.0f;
    a->f50 = 0;
    a->f49 = 0;
    a->f24 = 0;
    a->active = 1;
}
