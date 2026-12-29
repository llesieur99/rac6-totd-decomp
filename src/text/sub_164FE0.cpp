/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_164FE0`
 * Address  : 0x00164FE0 (disc)
 * Extent   : 0x00164FE0 .. 0x001651B0 (464 bytes, 116 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892BA0, 0x00892BA4, 0x00892BA8, 0x00892BAC, 0x00892BB0,
 *            0x00892BB4, 0x00892BB8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_164FE0.cpp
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
typedef Entry Node;
typedef struct {
    char gap[4]; Node *node; char pad[12]; Phase phase;
    HandleRef ref; char rest[52]; float timer, base;
    unsigned short remaining; char pad2[10]; float threshold, margin;
} Action;
extern "C" unsigned char sub_11330(Node *);
extern "C" unsigned char sub_14000(void *, float *, float);
extern char g_10731DA0[];
extern "C" void sub_164FE0(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        if (sub_11330(a->node))
            change(p, 1);
        break;
    case 1:
        if (sub_14000(g_10731DA0, &a->timer, 1))
            change(p, 2);
        break;
    case 2:
        if (sub_11330(a->node)) {
            if (--a->remaining) {
                float base = a->base;
                Word r = g_106755B0 * 214013u + 2531011u;
                g_106755B0 = r >> 1;
                a->timer = base + base * ((r >> 8)*0x1p-24f*0.2f - 0.1f);
                change(p, 1);
            } else
                change(p, 3);
        }
        break;
    }
}
