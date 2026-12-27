/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_7CB98`
 * Address  : 0x0007CB98 (disc)
 * Extent   : 0x0007CB98 .. 0x0007CC48 (176 bytes, 44 instructions)
 * Callee   : `sub_7B7F8`, at 0x0007B7F8 (disc)
 * Global   : `g_10616290`, at 0x10616290 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B160 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Releases the holder of every slot, then calls sub_7B7F8.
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
extern "C" void sub_7B7F8(void);
extern "C" void sub_7CB98(void);

void sub_7CB98(void)
{
    for (unsigned i = 0; i < g_10616290.slot_count; i++) {
        Slot32 *s = &g_10616290.slots[i];
        s->holder->held->release();
        s->holder = 0;
    }
    sub_7B7F8();
}
