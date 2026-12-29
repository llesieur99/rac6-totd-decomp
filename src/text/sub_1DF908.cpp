/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 4 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1DF908`
 * Address  : 0x001DF908 (disc)
 * Extent   : 0x001DF908 .. 0x001DFA78 (368 bytes, 92 instructions)
 * Callee   : `sub_107C0`, at 0x000107C0 (disc)
 * Callee   : `sub_11770`, at 0x00011770 (disc)
 * Callee   : `sub_12730`, at 0x00012730 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895408, 0x0089540C, 0x0089541C, 0x00895420, 0x00895424, 0x00895428 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -fno-rtti -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

#include "Path_1DF7B0.h"

extern "C"
void sub_1DF908(Task *self)
{
    Path *path = lookup_path(self->index);
    if (self->timer >= 0.0002f) {
        float speed = self->f270;
        float half = speed * 0.5f;
        float step = sub_107C0(0.0f, self->timer, &self->f274, half, half,
                               speed, g_10731D00.step);
        self->timer -= step;
        self->turn = sub_11770(path, self->turn, step, 1, 0);
        Body *body = self->body;
        body->position = sub_12730(path, self->turn, 1);
        sub_13960(self->body);
    }
    if (self->active)
        self->phase.set(3);
}
