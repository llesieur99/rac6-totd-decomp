/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Releases the holder of every slot, then calls sub_7B828.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7CBC8`
 * Address  : 0x0007CBC8 (disc)
 * Extent   : 0x0007CBC8 .. 0x0007CC78 (176 bytes, 44 instructions)
 * Callee   : `sub_7B828`, at 0x0007B828 (disc)
 * Global   : `g_10616290`, at 0x10616290 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B160 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7CBC8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "manager_groups.h"

struct Held {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(); virtual void v4(); virtual void v5();
    virtual void release();
};
struct Holder {
    char pad_0[0x40];
    Held *held;
};
extern "C" void sub_7B828(void);
extern "C" void sub_7CBC8(void);

extern "C" void sub_7CBC8(void)
{
    for (unsigned i = 0; i < g_10616290.slot_count; i++) {
        Slot32 *s = &g_10616290.slots[i];
        s->holder->held->release();
        s->holder = 0;
    }
    sub_7B828();
}
