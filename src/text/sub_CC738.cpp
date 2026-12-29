/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CC738`
 * Address  : 0x000CC738
 * Extent   : 0x000CC738 .. 0x000CC820 (232 bytes, 58 instructions)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890444, 0x00890448, 0x0089044C, 0x00890450 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CC738.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "duel.h"
static inline Node *node_of(const Handle &h) { return lookup(key_of(h)); }
/* Empties a party: whoever it faced is no longer busy. */
extern "C" void sub_CC738(Party *p)
{
    p->self = g_10650288;
    for (unsigned i = 0; i < p->limit; i++) {
        Node *n = node_of(p->other(i));
        if (n)
            ((Bearer *)n->unit)->f_544 = false;
        p->other(i) = g_10650288;
    }
}
