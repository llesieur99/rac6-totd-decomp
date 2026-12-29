/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Makes the holder of every slot anew.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7CC78`
 * Address  : 0x0007CC78 (disc)
 * Extent   : 0x0007CC78 .. 0x0007CD88 (272 bytes, 68 instructions)
 * Callee   : `sub_13F60`, at 0x00013F60 (disc)
 * Callee   : `sub_7BA18`, at 0x0007BA18 (disc)
 * Callee   : `sub_7B918`, at 0x0007B918 (disc)
 * Global   : `g_10616290`, at 0x10616290 (disc)
 * Global   : `g_106752F0`, at 0x106752F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B14C, 0x0088B160, 0x0088B178 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7CC78.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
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
extern "C" void sub_7BA18(Holder *);
extern "C" void sub_7B918(void);
extern const Kind g_106752F0;
extern "C" void sub_7CC78(void);

extern "C" void sub_7CC78(void)
{
    for (unsigned i = 0; i < g_10616290.slot_count; i++) {
        Slot32 *s = &g_10616290.slots[i];
        s->holder = sub_13F60(s->id, 102, zero(), g_106752F0, 1.0f);
        s->holder->flags |= 2;
        sub_7BA18(s->holder);
    }
    sub_7B918();
}
