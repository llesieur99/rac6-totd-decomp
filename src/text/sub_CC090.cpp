/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CC090`
 * Address  : 0x000CC090
 * Extent   : 0x000CC090 .. 0x000CC1F8 (360 bytes, 90 instructions)
 * Callee   : `sub_CB7C8`, at 0x000CB7C8 (disc)
 * Callee   : `sub_CB508`, at 0x000CB508 (disc)
 * Callee   : `sub_CC630`, at 0x000CC630 (disc)
 * Callee   : `sub_CB9E0`, at 0x000CB9E0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890424 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CC090.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "duel.h"
extern "C" bool sub_CB7C8(Duel *, Bearer *);
extern "C" u8 sub_CB9E0(Duel *, Bearer *);
extern "C" unsigned sub_CB508(Duel *, Node *);
struct Turn { float f_0; bool f_4; float f_8; };
extern "C" int sub_CC090(Duel *p, Bearer *a);
extern "C" int sub_CC090(Duel *p, Bearer *a)
{
    if (sub_CB7C8(p, a))
        return true;
    if (p->strict) {
        Node *n = lookup(key_of(a->handle));
        if (n) {
            int i = sub_CB508(p, n);
            Turn *t = (Turn *)&a->f_540;
            if (i != -1 && t->f_8 < p->strength[i]) {
                if (!t->f_4)
                    return false;
                sub_CC630(&p->parties[i], a->body);
            }
        }
    }
    return sub_CB9E0(p, a);
}
