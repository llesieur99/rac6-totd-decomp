/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CABB0`
 * Address  : 0x000CABB0
 * Extent   : 0x000CABB0 .. 0x000CAC40 (144 bytes, 36 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CABB0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "user.h"
extern "C" int sub_CABB0(User *p, Actor *a);
extern "C" int sub_CABB0(User *p, Actor *a)
{
    Handle user = a->body->handle;
    u8 i;
    for (i = 0; i < p->claim_count; i++)
        if (p->claims[i].user == user)
            return p->claims[i].id;
    return -1;
}
