/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 2 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_19DBC8`
 * Address  : 0x0019DBC8 (disc)
 * Extent   : 0x0019DBC8 .. 0x0019DD08 (320 bytes, 80 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893F18 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

#include "moby.h"

struct Holder_19DBC8 {
    char pad_0[0x14];
    Moby *moby;
};

extern "C"
Vec sub_19DBC8(Holder_19DBC8 *self)
{
    Moby *m = self->moby;
    Part *part = find_part(m->model->table, 0);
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
    Vec r = { matrix.row3.x, matrix.row3.y, matrix.row3.z, matrix.row3.w };
    return r;
}
