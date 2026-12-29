/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_F9D20`
 * Address  : 0x000F9D20 (disc)
 * Extent   : 0x000F9D20 .. 0x000F9E00 (224 bytes, 56 instructions)
 * Callee   : `sub_E4C48`, at 0x000E4C48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_F9D20.cpp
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
    char pad[16];
    Body *body;
} State;

typedef struct {
    char pad[40];
    unsigned flags;
} Flags;

extern "C" void sub_E4C48(State *);

extern "C" void sub_F9D20(State *s)
{
    sub_E4C48(s);
    Body *body = s->body;
    aim(body, &body->f_580, 0);
    Flags *f = (Flags *)((char *)s->body + 480);
    f->flags &= ~2u;
}
