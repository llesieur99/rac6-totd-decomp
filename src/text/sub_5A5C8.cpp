/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5A5C8`
 * Address  : 0x0005A5C8 (disc)
 * Extent   : 0x0005A5C8 .. 0x0005A7D8 (528 bytes, 132 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Callee   : `sub_12600`, at 0x00012600 (disc)
 * Global   : `g_106752F0`, at 0x106752F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A3CC, 0x0088A3D0, 0x0088A3EC, 0x0088A3F0, 0x0088A3F4,
 *            0x0088A3F8, 0x0088A3FC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_5A5C8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "moby.h"

struct Gadget {
    char pad_0[0x54];
    float f_54;
    char pad_58[0x58];
    float f_b0, f_b4, f_b8, f_bc, f_c0;
};

struct Spawned {
    Transform transform;
    Gadget *unit;
};

static inline Vec zero_vec()
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

struct Holder {
    char pad_0[4];
    Moby *moby;
    char pad_8[0x68];
    float f_70;
};

extern "C" {
extern Axes g_106752F0;
extern Spawned *sub_11B70(int, int, const Vec *, const Axes *, float);
extern void sub_12600(Gadget *, Moby *);
}

extern "C"
void sub_5A5C8(Holder *self)
{
    Moby *m = self->moby;
    Part *part = find_part(m->model->table, 8);
    sub_14250(m);
    Matrix matrix = m->pose[part->index];
    float scale = m->scale;
    matrix.row3.x *= scale;
    matrix.row3.y *= scale;
    matrix.row3.z *= scale;
    m->transform.row0.w = 0.0f;
    m->transform.row1.w = 0.0f;
    m->transform.row2.w = 0.0f;
    m->transform.row3.w = 1.0f;
    sub_13F70(&matrix, &matrix, m);

    float x = matrix.row3.x, y = matrix.row3.y;
    float z = matrix.row3.z, w = matrix.row3.w;
    Vec zero = zero_vec();
    Spawned *spawned = sub_11B70(0, 1681, &zero, &g_106752F0, 1.0f);
    Gadget *unit = spawned->unit;
    sub_12600(unit, self->moby);
    unit->f_b4 = 0.75f;
    unit->f_b0 = 0.1f;
    unit->f_b8 = 0.0001f;
    unit->f_bc = 20.0f;
    unit->f_c0 = 3.25f;
    unit->f_54 = self->f_70;
    spawned->transform.row3.w = w;
    spawned->transform.row3.z = z;
    spawned->transform.row3.y = y;
    spawned->transform.row3.x = x;
}
