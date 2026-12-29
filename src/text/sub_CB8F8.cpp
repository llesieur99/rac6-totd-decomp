/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CB8F8`
 * Address  : 0x000CB8F8
 * Extent   : 0x000CB8F8 .. 0x000CB9E0 (232 bytes, 58 instructions)
 * Callee   : `sub_CC738`, at 0x000CC738 (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008903F8, 0x008903FC, 0x00890400, 0x00890408 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CB8F8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "duel.h"
extern "C" unsigned sub_CB8F8(Duel *p);
extern "C" unsigned sub_CB8F8(Duel *p)
{
    for (unsigned i = 0; i < 2; i++) {
        Party &q = p->parties[i];
        if (g_10650288 == q.self)
            return i;
        if (!lookup(key_of(q.self))) {
            sub_CC738(&q);
            return i;
        }
    }
    return -1;
}
