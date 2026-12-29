/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_139250`
 * Address  : 0x00139250 (disc)
 * Extent   : 0x00139250 .. 0x0013935C (268 bytes, 67 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089219C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_139250.cpp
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

struct BodyTableExt {
    char pad_0[0x8C];
    void (*f_8c)(Body *);
};

struct Phase139220 {
    unsigned int index;
    float start;
    unsigned char fresh;
};

struct Clock139220 {
    char pad[0xB4];
    float now;
};

extern struct Clock139220 g_10731D00;

struct sub_139250_s0 {
    char pad_0[0x10];
    Body *body;
    char pad_14[4];
    unsigned char f_18;
    char pad_19[0x24 - 0x19];
    struct Phase139220 phase;
};

extern "C" void sub_139250(struct sub_139250_s0 *p0)
{
    Body *body = p0->body;
    aim(body, &body->f_598, 1);
    {
        struct Phase139220 *ph = &p0->phase;
        ph->fresh = 1;
        ph->index = 0;
        ph->start = g_10731D00.now;
    }
    p0->f_18 = 0;
    ((struct BodyTableExt *)p0->body->table)->f_8c(p0->body);
}
