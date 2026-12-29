/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The position of a mover: its leader's own position, or the position of
 * one part of the leader's model, composed with the leader's matrix.
 * The matrix is four named rows: an array of four rows orders the vector
 * stores of the copy differently.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C8280`
 * Address  : 0x000C8280
 * Extent   : 0x000C8280 .. 0x000C8410 (400 bytes, 100 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890324 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C8280.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "mover.h"
#include "moby.h"

static inline void store(Vec *d, const Vec &s)
{
    d->x = s.x;
    d->y = s.y;
    d->z = s.z;
    d->w = s.w;
}

extern "C"
extern "C" void sub_C8280(Mover *object)
{
    int index = object->f_8c;
    if (index != -1) {
        Moby *m = reinterpret_cast<Moby *>(object->leader);
        Table *table = m->model->table;
        Part *part = GET_PART(table, index);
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
        store(&object->from, matrix.row3);
    } else {
        object->from = reinterpret_cast<Moby *>(object->leader)->transform.row3;
    }
}
