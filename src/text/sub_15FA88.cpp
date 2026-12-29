/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_15FA88`
 * Address  : 0x0015FA88 (disc)
 * Extent   : 0x0015FA88 .. 0x0015FB48 (192 bytes, 48 instructions)
 * Callee   : `sub_107C0`, at 0x000107C0 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892A5C, 0x00892A60, 0x00892A64, 0x00892A68 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_15FA88.cpp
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

#include "move.h"

typedef struct {
    char pad[0xA4];
    float step;
} Clock;

typedef struct {
    char pad0[4];
    Body *node;
    char pad8[0xA0 - 8];
    int mode;
    char padA4[0xC4 - 0xA4];
    float target;
    char padC8[8];
    Vec at;
    float speed;
} Owner;

extern Clock g_10731D00;
extern "C" float sub_107C0(float, float, float *, float, float, float, float);
extern "C" void sub_13960(Body *);

extern "C" void sub_15FA88(Owner *self)
{
    if (self->mode == 3) {
        float step = g_10731D00.step;
        sub_107C0(0.0f, self->target - self->at.y, &self->speed, 7.5f, 7.5f, 15.0f, step);
        self->at.y += step * self->speed;
        self->node->position = self->at;
        sub_13960(self->node);
    }
}
