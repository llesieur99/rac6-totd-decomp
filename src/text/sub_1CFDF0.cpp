/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1CFDF0`
 * Address  : 0x001CFDF0 (disc)
 * Extent   : 0x001CFDF0 .. 0x001CFEC8 (216 bytes, 54 instructions)
 * Global   : `g_10027BE8`, at 0x10027BE8 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00894E88, 0x00894E8C, 0x00894E90, 0x00894E94, 0x00894E98 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */
#include "node.h"
extern "C" const unsigned long long g_10027BE8;
extern "C" const unsigned long long g_10027BF0;
struct Slot_1CFDF0 { Handle handle; int f_8, f_c; };
struct Holder_1CFDF0 { char pad_0[0x148]; Slot_1CFDF0 slots[8]; };
extern "C" unsigned sub_1CFDF0(Holder_1CFDF0 *p);
unsigned sub_1CFDF0(Holder_1CFDF0 *p)
{
    unsigned count = 0;
    for (unsigned i = 0; i < 8; i++) {
        const Handle &h = p->slots[i].handle;
        if ((h.v & g_10027BE8) != g_10027BF0 && lookup(key_of(h)))
            count++;
    }
    return count;
}
