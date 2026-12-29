/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Starts the object: one mode when its unit has a target, another when not.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D7E70`
 * Address  : 0x000D7E70 (disc)
 * Extent   : 0x000D7E70 .. 0x000D7F28 (184 bytes, 46 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890750 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D7E70.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "mode.h"

struct Reference { unsigned long long handle; };
struct Unit {
    char pad_0[0x258];
    Reference target;
};
struct Object {
    char pad_0[0x10];
    Unit *unit;
    Mode mode;
    char pad_20[4];
    bool started;
};
extern "C" unsigned char sub_11190(Reference *);

static inline bool valid(Reference *reference)
{
    return reference && sub_11190(reference);
}

extern "C" void sub_D7E70(Object *self);
extern "C" void sub_D7E70(Object *self)
{
    if (valid(&self->unit->target))
        self->mode.set(1);
    else
        self->mode.set(2);
    self->started = true;
}
