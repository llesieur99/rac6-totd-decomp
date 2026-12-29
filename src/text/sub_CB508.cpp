/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CB508`
 * Address  : 0x000CB508
 * Extent   : 0x000CB508 .. 0x000CB544 (60 bytes, 15 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CB508.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "duel.h"
extern "C" unsigned sub_CB508(Duel *p, Node *n);
extern "C" unsigned sub_CB508(Duel *p, Node *n)
{
    Handle h = n->handle;
    if (p->parties[0].self == h)
        return 0;
    return p->parties[1].self == h ? 1 : -1;
}
