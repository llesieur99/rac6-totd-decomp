/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Attaches an object to one part of a model: records the part's index,
 * composes the part's matrix with the model's own, and keeps the first
 * three rows as both the current and the previous axes.
 * The twelve floats of the axes are read before any is written, once for
 * each copy.  The test of a part is a function of its own: written inside
 * the lookup it gives the same instructions, but the compiler then
 * expects the lookup to succeed and does not align the block after it.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CEF50`
 * Address  : 0x000CEF50
 * Extent   : 0x000CEF50 .. 0x000CF188 (568 bytes, 142 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089049C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CEF50.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "moby.h"

struct Grip {
    int f_0;
    Moby *moby;
    char pad_8[0x28];
    Axes current;
    Axes previous;
    char pad_90[0x10];
    Vec axis;
    char pad_b0[0x18];
    unsigned int part;
};

extern "C"
extern "C" void sub_CEF50(Grip *self, unsigned int index)
{
    self->part = index;
    Moby *m = self->moby;
    Part *part = find_part(m->model->table, index);
    sub_14250(m);

    /* The original reads the index even when the lookup returns null. */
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

    self->axis = matrix.row2;
    set_axes(self->current, matrix);
    set_axes(self->previous, matrix);
}
