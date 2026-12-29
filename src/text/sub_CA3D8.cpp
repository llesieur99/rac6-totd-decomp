/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and ten branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CA3D8`
 * Address  : 0x000CA3D8
 * Extent   : 0x000CA3D8 .. 0x000CA580 (424 bytes, 106 instructions)
 * Callee   : `sub_13C70`, at 0x00013C70 (disc)
 * Callee   : `sub_128E0`, at 0x000128E0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008903AC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CA3D8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "places.h"
static inline void leave(Places *p, Ticket *t)
{
    for (u8 i = 0; i < p->count; i++) {
        if (p->places[i].node == t->node) {
            p->places[i].used--;
            return;
        }
    }
}
extern "C" void sub_CA3D8(Places *p);
extern "C" void sub_CA3D8(Places *p)
{
    Ticket *next = sub_13C70(&p->tickets);
    Ticket *t;
    while ((t = next)) {
        next = t->next;
        Node *n = lookup(t->holder);
        Unit *u;
        if (!(n && (u = n->unit) && !u->table->gone(u))) {
            leave(p, t);
            sub_128E0(&p->tickets, t);
        }
    }
}
