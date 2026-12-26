/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_5F698`
 * Address  : 0x0005F698 (disc)
 * Extent   : 0x0005F698 .. 0x0005F7E8 (336 bytes, 84 instructions)
 * Callee   : `_ZN12QueryContextC1Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_BBAB8`, at 0x000BBAB8 (disc)
 * Callee   : `sub_BBB48`, at 0x000BBB48 (disc)
 * Callee   : `sub_BB9A8`, at 0x000BB9A8 (disc)
 * Callee   : `sub_B9DC8`, at 0x000B9DC8 (disc)
 * Callee   : `_ZN12QueryContextD1Ev`, at 0x00011960 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A5CC, 0x0088A5D0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "react.h"

struct Emitter {
    char pad0[20];
    Node *node;
    char pad18[120];
    float amount;
};

extern "C"
void sub_5F698(Emitter *self, Vec4 pos, float radius)
{
    Node *subject = subject_of(self->node);
    QueryContext context(7, 0, 0);
    context.entry = subject;
    Reaction reaction;
    sub_BBAB8(&reaction);
    sub_BBB48(&reaction, subject, 1);
    sub_BB9A8(&reaction, self->amount, 512, 0, 2, 0.0f);
    sub_B9DC8(&pos, radius, &context, &reaction);
}
