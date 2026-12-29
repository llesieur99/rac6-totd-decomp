/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CAD70`
 * Address  : 0x000CAD70
 * Extent   : 0x000CAD70 .. 0x000CAE18 (168 bytes, 42 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CAD70.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "user.h"
extern "C" void sub_CAD70(User *p, int id);
extern "C" void sub_CAD70(User *p, int id)
{
    u8 i;
    for (i = 0; i < p->choice_count; i++) {
        if (p->choices[i].id == id) {
            p->choice_count--;
            p->choices[i] = p->choices[p->choice_count];
            p->choices[p->choice_count].id = -1;
            return;
        }
    }
}
