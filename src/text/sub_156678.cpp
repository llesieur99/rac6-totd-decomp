/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and nine branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_156678`
 * Address  : 0x00156678 (disc)
 * Extent   : 0x00156678 .. 0x00156828 (432 bytes, 108 instructions)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * Callee   : `sub_13870`, at 0x00013870 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_100292B4`, at 0x100292B4 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892868, 0x0089286C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_156678.cpp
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
typedef struct {
    char head[84];
    char f54[516];
    Handle target;
    char pad260[0x294];
    int f4f4;
} Body;
typedef struct { char pad[200]; void *f_c8; } Node;
typedef struct {
    char pad[4];
    Node *node;
    char pad8[8];
    Body *unit;
    char pad14[4];
    Phase phase;
    char pad24[12];
    char motion[1];
} Action;

extern "C" int sub_12860(void *);
extern "C" unsigned char sub_CFB48(void *);
extern "C" void sub_13870(void *, unsigned int, int);
extern "C" unsigned char sub_11190(Handle *);
extern "C" unsigned char sub_11330(Node *);
extern unsigned int g_100292B4[];

static inline int moving(Handle *h)
{
    return h && sub_11190(h);
}

extern "C" void sub_156678(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0: {
        int step = sub_12860(a->unit->f54) == -1 ? 1 : 3;
        change(p, step);
        break;
    }
    case 1:
        if (moving(&a->unit->target))
            change(p, 2);
        break;
    case 2:
        if (sub_11330(a->node)) {
            int step = a->unit->f4f4 != -1 ? 3 : 4;
            change(p, step);
        }
        break;
    case 3:
        if (sub_CFB48(a->motion)) {
            if (a->node->f_c8)
                sub_13870(a->node->f_c8, g_100292B4[0], 0);
            change(p, 4);
        }
        break;
    }
}
