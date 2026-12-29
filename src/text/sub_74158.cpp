/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_74158`
 * Address  : 0x00074158
 * Extent   : 0x00074158 .. 0x000741A0 (72 bytes, 18 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088AD90 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_74158.cpp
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

#include "vector_records.h"

static inline void scale_add(Triple *out, const Vec *base, const Vec *dir, float k)
{
    float x = dir->x * k + base->x;
    float y = dir->y * k + base->y;
    float z = dir->z * k + base->z;
    out->x = x;
    out->y = y;
    out->z = z;
}

extern "C" void sub_74158(Target *self, Triple *out, Source *p)
{
    scale_add(out, &p->f_30, &p->f_a0, 0.4f);
}
