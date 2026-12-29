/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5EA38`
 * Address  : 0x0005EA38 (disc)
 * Extent   : 0x0005EA38 .. 0x0005EAA8 (112 bytes, 28 instructions)
 * Callee   : `sub_680A0`, at 0x000680A0 (disc)
 * Callee   : `sub_692D0`, at 0x000692D0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A550, 0x0088A554, 0x0088A558, 0x0088A55C,
 *            0x0088A560 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_5EA38.cpp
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

#include "vec4.h"

typedef struct {
    char pad[48];
    Vec4 pos;
} Node;

typedef struct {
    char pad[4];
    Node *node;
    char pad8[152];
    char f_a0[16];
} Object;

extern "C" void sub_680A0(char *);
extern "C" void sub_692D0(char *, Vec4, float, float, float, float, float);

extern "C" void sub_5EA38(Object *self)
{
    sub_680A0(self->f_a0);
    sub_692D0(self->f_a0, self->node->pos, 20.0f, 40.0f, 0.1f, 10.0f, 1.0f);
}
