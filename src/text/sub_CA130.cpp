/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CA130`
 * Address  : 0x000CA130
 * Extent   : 0x000CA130 .. 0x000CA1F0 (192 bytes, 48 instructions)
 * Callee   : `sub_13C20`, at 0x00013C20 (disc)
 * Callee   : `sub_13C70`, at 0x00013C70 (disc)
 * Callee   : `sub_128E0`, at 0x000128E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CA130.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "places.h"
extern "C" void sub_CA130(Places *p, unsigned node, signed char n);
extern "C" void sub_CA130(Places *p, unsigned node, signed char n)
{
    if (!sub_13C20(&p->tickets)) {
        Ticket *t = sub_13C70(&p->tickets);
        do {
            Ticket *next = t->next;
            if (t->node == node) {
                n--;
                sub_128E0(&p->tickets, t);
            }
            t = next;
        } while (t && n);
    }
}
