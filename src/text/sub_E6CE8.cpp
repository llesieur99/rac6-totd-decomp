/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_E6CE8`
 * Address  : 0x000E6CE8 (disc)
 * Extent   : 0x000E6CE8 .. 0x000E6EF8 (528 bytes, 132 instructions)
 * Callee   : `sub_119A0`, at 0x000119A0 (disc)
 * Callee   : `sub_13F50`, at 0x00013F50 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890A74, 0x00890A78, 0x00890A7C, 0x00890A80, 0x00890A84,
 *            0x00890A88, 0x00890A8C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_E6CE8.cpp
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

#include "move.h"
typedef struct { char gap[20]; Body *body; } Unit;
typedef struct { void *table; Body *node; char gap[8]; Unit *unit; } Actor;
extern unsigned g_106755B0;
extern "C" int sub_119A0(Body *);
extern "C" void sub_13F50(float *, float *, float);

static inline unsigned next(void)
{
    unsigned v = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = v >> 1;
    return v;
}

static inline float random_unit(void)
{
    return (next() >> 8) * 5.9604645e-08f;
}

static inline Vec offset(const Vec *p, float x, float y, float z, float length)
{
    Vec out;
    out.x = p->x + length*x;
    out.y = p->y + length*y;
    out.z = p->z + length*z;
    out.w = p->w + 0.0f;
    return out;
}

extern "C" void sub_E6CE8(Actor *a)
{
    if (sub_119A0(a->node) != 26) {
        float length = random_unit() * 0.1f + 0.0f;
        long long angle = (int)((next() >> 1) & 4095) - 2048;
        float elevation = random_unit();
        float s, c, t, u;
        sub_13F50(&s, &c, angle * 3.14159274f * 0.00048828125f);
        sub_13F50(&t, &u, elevation * 3.14159274f - 1.57079637f);
        Vec *p = &a->node->position;
        a->unit->body->position = offset(p, u*s, t, u*c, length);
    }
}
