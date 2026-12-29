/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C87C8`
 * Address  : 0x000C87C8
 * Extent   : 0x000C87C8 .. 0x000C8A38 (624 bytes, 156 instructions)
 * Callee   : `sub_12EE0`, at 0x00012EE0 (disc)
 * Callee   : `sub_107C0`, at 0x000107C0 (disc)
 * Callee   : `sub_12800`, at 0x00012800 (disc)
 * Callee   : `sub_12170`, at 0x00012170 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089032C, 0x00890344, 0x00890348, 0x0089034C, 0x00890350,
 *            0x00890354 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C87C8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "mover.h"
extern "C" float sub_12EE0(Path *, float, int);
extern "C" float sub_12800(Path *, float, float, int, int);
extern "C" void sub_C87C8(Mover *p);
extern "C" void sub_C87C8(Mover *p)
{
    Path *path = path_at(p->path);
    float left = sub_12EE0(path, p->along, 0);
    if (left < 0.0002f) {
        p->mode.set(2);
        return;
    }
    float step = sub_107C0(0.0f, left, &p->velocity, p->rate * 0.5f, p->rate * 0.5f, p->rate, g_10731D00.step);
    p->along = sub_12800(path, p->along, step, 0, 0);
    Vec at = sub_12170(path, p->along);
    Vec turn, d;
    d = subtract(at, p->pos);
    turn = p->leader->turn;
    d = sub_11AC0(&d, &turn);
    add(p->pos, d);
}
