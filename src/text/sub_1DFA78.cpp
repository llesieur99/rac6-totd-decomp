/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1DFA78`
 * Address  : 0x001DFA78 (disc)
 * Extent   : 0x001DFA78 .. 0x001DFB60 (232 bytes, 58 instructions)
 * Global   : `g_84A2A0`, at 0x0084A2A0 (disc)
 * Global   : `g_84A290`, at 0x0084A290 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089542C, 0x00895430 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -fno-rtti -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

#include "Task_1DF1F0.h"

typedef void (Task::*Step)();

extern "C" Step g_84A2A0[];
extern "C" Step g_84A290[];

extern "C"
void sub_1DFA78(Task *self)
{
    Step step = g_84A2A0[self->phase.state];
    (self->*step)();
    Step last = g_84A290[self->other.state];
    (self->*last)();
}
