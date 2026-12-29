/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_136550`
 * Address  : 0x00136550 (disc)
 * Extent   : 0x00136550 .. 0x00136650 (256 bytes, 64 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008920EC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_136550.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

extern "C" {
#include "actor.h"
}

struct sub_136550_msg {
    char pad_0[0x10];
    HandleRef ref;
};

struct sub_136550_s0 {
    char pad_0[0x10];
    char *f_10;
    char pad_14[0x50];
    unsigned int f_64;
};

extern "C" {
struct sub_136550_msg *sub_12960(char *, int);
bool sub_13C10(Unit *, int);
void sub_136550(struct sub_136550_s0 *p0);
}

void sub_136550(struct sub_136550_s0 *p0)
{
    struct sub_136550_msg *r0 = sub_12960(p0->f_10 + 8, 0x6A);
    if (r0 != 0 && p0->f_64 == 0) {
        Entry *e = lookup(r0->ref);
        if (e != 0 && e->unit != 0 && sub_13C10(e->unit, 0xB9))
            p0->f_64 = 1;
    }
}
