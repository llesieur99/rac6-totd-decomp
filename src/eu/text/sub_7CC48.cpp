/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_7CC48`
 * Address  : 0x0007CC48 (disc)
 * Extent   : 0x0007CC48 .. 0x0007CD58 (272 bytes, 68 instructions)
 * Callee   : `sub_13F60`, at 0x00013F60 (disc)
 * Callee   : `sub_7B9E8`, at 0x0007B9E8 (disc)
 * Callee   : `sub_7B8E8`, at 0x0007B8E8 (disc)
 * Global   : `g_10616290`, at 0x10616290 (disc)
 * Global   : `g_106752F0`, at 0x106752F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B14C, 0x0088B160, 0x0088B178 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Makes the holder of every slot anew.
 */

#include "manager_groups.h"

struct Vec { float x, y, z, w; } __attribute__((aligned(16)));
struct Holder {
    char pad_0[0x68];
    unsigned flags;
};

static inline Vec zero()
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

struct Kind { char data[16]; };
extern "C" Holder *sub_13F60(unsigned short, int, const Vec &, const Kind &, float);
extern "C" void sub_7B9E8(Holder *);
extern "C" void sub_7B8E8(void);
extern const Kind g_106752F0;
extern "C" void sub_7CC48(void);

void sub_7CC48(void)
{
    for (unsigned i = 0; i < g_10616290.slot_count; i++) {
        Slot32 *s = &g_10616290.slots[i];
        s->holder = sub_13F60(s->id, 102, zero(), g_106752F0, 1.0f);
        s->holder->flags |= 2;
        sub_7B9E8(s->holder);
    }
    sub_7B8E8();
}
