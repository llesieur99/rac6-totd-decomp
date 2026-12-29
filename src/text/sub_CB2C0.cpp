/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CB2C0`
 * Address  : 0x000CB2C0
 * Extent   : 0x000CB2C0 .. 0x000CB3D8 (280 bytes, 70 instructions)
 * Callee   : `sub_13300`, at 0x00013300 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008903D8, 0x008903E0, 0x008903F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CB2C0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "user.h"
struct Group { int f_0; unsigned short *ids; short f_8; unsigned short count; int f_c; };
extern "C" State g_10731D00;
extern "C" Group *g_10723AD4;
extern "C" Handle g_10650288;
extern "C" void sub_13300(User *);
static inline int least(int a, int b)
{
    int d = b - a;
    return a + (d & (d >> 31));
}
extern "C" void sub_CB2C0(User *p);
extern "C" void sub_CB2C0(User *p)
{
    u8 i;
    sub_13300(p);
    if (p->group != -1) {
        Group *g = &g_10723AD4[p->group];
        if (g) {
            p->choice_count = least(g->count, 64);
            for (i = 0; i < p->choice_count; i++) {
                p->choices[i].id = g->ids[i];
                p->choices[i].weight = g_10731D00.now;
            }
        }
    }
    for (i = 0; i < 64; i++) {
        p->claims[i].user = g_10650288;
        p->claims[i].id = -1;
    }
}
