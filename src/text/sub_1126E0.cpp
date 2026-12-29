/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1126E0`
 * Address  : 0x001126E0 (disc)
 * Extent   : 0x001126E0 .. 0x00112820 (320 bytes, 80 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_CCA10`, at 0x000CCA10 (disc)
 * Callee   : `sub_191150`, at 0x00191150 (disc)
 * Callee   : `sub_192648`, at 0x00192648 (disc)
 * Callee   : `sub_18F7D0`, at 0x0018F7D0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891680, 0x00891684, 0x00891688 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1126E0.cpp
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

#include "actor_bounds.h"
typedef struct {
    char pad[40];
    unsigned long long handle;
    int index;
    float x, y, z, value;
} Control;
typedef struct { char gap[16]; Body *body; int field; Control control; int state; float timer; } Action;
extern char g_10731DA0[];
extern "C" unsigned char sub_14000(void *, float *, float);
extern "C" void sub_CCA10(Control *);
extern "C" void sub_191150(Body *);
extern "C" void sub_192648(Body *, int);
extern "C" float sub_18F7D0(Body *);

extern "C" void sub_1126E0(Action *a)
{
    sub_14000(g_10731DA0, &a->timer, 1.f);
    sub_CCA10(&a->control);
    switch (a->state) {
    case 0:
        if (a->timer <= 0.f) {
            Body *u = a->body;
            a->state = 1;
            sub_191150(u);
            sub_192648(u, 1);
            a->timer = 5.f;
        }
        break;
    case 1:
        if (a->timer <= 0.f) {
            Body *u = a->body;
            a->state = 2;
            a->timer = sub_18F7D0(u);
            sub_192648(u, 0);
        }
        break;
    case 2:
        if (a->timer <= 0.f) a->state = 3;
    }
}
