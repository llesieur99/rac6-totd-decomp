/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Sends the reaction of the object's node, or of the node that one refers
 * to, to what is within half a unit of the object's node, then calls the
 * object's seventh virtual routine.
 *
 * The names of the types and fields are provisional.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D5CF8`
 * Address  : 0x000D5CF8 (disc)
 * Extent   : 0x000D5CF8 .. 0x000D5E9C (420 bytes, 105 instructions)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `_ZN12QueryContextC1Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `_ZN12QueryContextD1Ev`, at 0x00011960 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089068C, 0x00890690, 0x00890694 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D5CF8.cpp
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
extern "C" void sub_137E0(Request *, int);
extern "C" void sub_11070(unsigned *, Request *);

extern "C"
extern "C" void sub_D5CF8(Reactor *self)
{
    unsigned key;
    // The 44-byte query record has 8-byte alignment in sub_B9DF8.
    Reaction reaction __attribute__((aligned(8)));
    Node *subject = subject_of(self->node);
    sub_BBAE8(&reaction);
    sub_BBB78(&reaction, subject, 1);
    sub_BB9D8(&reaction, self->amount, 0x8000, 2, 4, 0.0f);

    QueryContext context(7, 0, 0);
    context.entry = subject;
    sub_B9DF8(&self->node->position, 0.5f, &context, &reaction);
    Request request;
    sub_137E0(&request, 49);
    request.entry = self->node;
    request.attached = 1;
    sub_11070(&key, &request);
    self->v6();
}
