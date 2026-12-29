/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_74158`: a leaf routine.
 * * `sub_741A0`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_74158`
 * Address  : 0x00074158
 * Extent   : 0x00074158 .. 0x000741A0 (72 bytes, 18 instructions)
 * Symbol   : `sub_741A0`
 * Address  : 0x000741A0
 * Extent   : 0x000741A0 .. 0x00074208 (104 bytes, 26 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088AD90 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_74158.cpp
 *
 * The source of `sub_74158` and `sub_741A0` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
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

extern "C" void sub_741A0(Target *self, Source *p)
{
    sub_74158(self, &self->f_c0, p);
    self->f_d0 = p->f_20;
    self->f_e0 = p->f_a0;
}
