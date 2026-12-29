/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D1C40`
 * Address  : 0x000D1C40 (disc)
 * Extent   : 0x000D1C40 .. 0x000D1D80 (320 bytes, 80 instructions)
 * Callee   : `sub_138B0`, at 0x000138B0 (disc)
 * Callee   : `sub_12310`, at 0x00012310 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890524, 0x00890528, 0x0089052C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D1C40.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor.h"

typedef struct {
    char pad[80], field50[144];
    Handle handle;
    char padE8[136], field170[80];
    bool enabled;
    char pad1C1[63];
    float value;
} Object;

extern "C" unsigned char sub_138B0(void *);
extern "C" unsigned char sub_12310(void *, void *, Entry *, bool);

extern "C" void sub_D1C40(Object *self)
{
    Entry *entry = lookup((HandleRef){self->handle});
    float value = self->value;
    self->enabled = sub_138B0(self->field170) ||
        sub_12310(self->field170, self->field50, entry, value > 0.0f);
}
