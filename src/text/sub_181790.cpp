/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of nine calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_181790`
 * Address  : 0x00181790 (disc)
 * Extent   : 0x00181790 .. 0x00181950 (448 bytes, 112 instructions)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `_ZN12QueryContextC1Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `_ZN12QueryContextD1Ev`, at 0x00011960 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089343C, 0x00893440, 0x00893444, 0x00893448 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_181790.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "react.h"

struct __attribute__((aligned(16))) Request {
    Node *entry;
    char pad4[96];
    int attached;
    char pad68[24];
};
struct Tuning {
    char pad_0[0xb30];
    float amount;
};
struct Sender : Reactor {
    char pad_58[0x810 - 0x58];
    bool sent;
};

extern "C" Tuning g_101B9EE8;
extern "C" void sub_137E0(Request *, int);
extern "C" void sub_11070(unsigned *, Request *);

extern "C"
extern "C" void sub_181790(Sender *self, float time)
{
    unsigned key;
    Reaction reaction __attribute__((aligned(8)));
    if (time > 0.0f) {
        Node *node = self->node;
        self->sent = true;
        Node *subject = subject_of(node);
        sub_BBAE8(&reaction);
        sub_BBB78(&reaction, self->node, 1);
        sub_BB9D8(&reaction, g_101B9EE8.amount, 0x8000, 2, 4, 0.0f);

        QueryContext context(7, 0, 0);
        context.entry = subject;
        sub_B9DF8(&self->node->position, 3.0f, &context, &reaction);
        Request request;
        sub_137E0(&request, 49);
        request.entry = self->node;
        request.attached = 1;
        sub_11070(&key, &request);
        self->v6();
    }
}
