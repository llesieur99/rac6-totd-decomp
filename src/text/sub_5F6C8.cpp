/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5F6C8`
 * Address  : 0x0005F6C8 (disc)
 * Extent   : 0x0005F6C8 .. 0x0005F818 (336 bytes, 84 instructions)
 * Callee   : `_ZN12QueryContextC1Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `_ZN12QueryContextD1Ev`, at 0x00011960 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A5CC, 0x0088A5D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_5F6C8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "react.h"

struct Emitter {
    char pad0[20];
    Node *node;
    char pad18[120];
    float amount;
};

extern "C"
extern "C" void sub_5F6C8(Emitter *self, Vec4 pos, float radius)
{
    Node *subject = subject_of(self->node);
    QueryContext context(7, 0, 0);
    context.entry = subject;
    Reaction reaction;
    sub_BBAE8(&reaction);
    sub_BBB78(&reaction, subject, 1);
    sub_BB9D8(&reaction, self->amount, 512, 0, 2, 0.0f);
    sub_B9DF8(&pos, radius, &context, &reaction);
}
