/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CB688`
 * Address  : 0x000CB688
 * Extent   : 0x000CB688 .. 0x000CB7C8 (320 bytes, 80 instructions)
 * Callee   : `sub_CC738`, at 0x000CC738 (disc)
 * Callee   : `sub_12AE0`, at 0x00012AE0 (disc)
 * Global   : `g_10724B24`, at 0x10724B24 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890400, 0x00890404 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CB688.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "duel.h"
extern "C" Members *g_10724B24;
extern "C" void sub_12AE0(unsigned short, unsigned **);
extern "C" void sub_CB688(Duel *p);
extern "C" void sub_CB688(Duel *p)
{
    if (p->group != -1) {
        for (unsigned i = 0; i < 2; i++) {
            Party &q = p->parties[i];
            q.limit = p->limit;
            sub_CC738(&q);
        }
        Members *m = p->group != -1 ? &g_10724B24[p->group] : 0;
        unsigned *ids;
        sub_12AE0(p->group, &ids);
        for (unsigned i = 0; i < m->count; i++) {
            Node *n = lookup(ids[i]);
            if (n)
                ((Bearer *)n->unit)->f_540 = p->leader->f_54;
        }
    }
}
