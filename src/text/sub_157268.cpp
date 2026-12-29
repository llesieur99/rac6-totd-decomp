/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_157268`
 * Address  : 0x00157268 (disc)
 * Extent   : 0x00157268 .. 0x00157384 (284 bytes, 71 instructions)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892890, 0x00892894 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_157268.cpp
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
    char pad[92];
    float f5c;
    char pad60[32];
    unsigned int flags;
} Motion;
typedef struct { unsigned int state; float start; unsigned char fresh; } Step;
typedef struct {
    char pad0[16];
    Body *body;
    Step step;
} Action;

extern "C" int sub_12860(void *);
extern struct { char pad[180]; float now; } g_10731D00;

extern "C" void sub_157268(Action *a)
{
    Body *body = a->body;
    aim(body, &body->f_580, 0);
    if (sub_12860((char *)a->body + 84) != -1) {
        Motion *m = (Motion *)((char *)a->body + 552);
        m->f5c = 5.0f;
        m->flags |= 8;
    }
    Step *p = &a->step;
    p->state = 0;
    p->fresh = 1;
    p->start = g_10731D00.now;
}
