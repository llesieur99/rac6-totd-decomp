/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 3 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1AE780`
 * Address  : 0x001AE780 (disc)
 * Extent   : 0x001AE780 .. 0x001AE8C0 (320 bytes, 80 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_11220`, at 0x00011220 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008944E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

#include "moby.h"

struct Skeleton {
    char pad_0[0xc];
    Matrix *bind;
};
struct SkinnedModel {
    char pad_0[0x20];
    Skeleton *skeleton;
};
struct Self {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x638];
    Vec direction;
};

extern "C" void sub_11220(Matrix *, const Matrix *, const Matrix *);

extern "C"
void sub_1AE780(Self *self)
{
    Moby *m = self->moby;
    Part *part = find_part(m->model->table, 2);
    int index = part->index;
    sub_14250(m);
    Matrix matrix;
    sub_11220(&matrix, &((SkinnedModel *)m->model)->skeleton->bind[index],
              &m->pose[index]);
    float scale = m->scale;
    const Vec &row = m->pose[index].row3;
    float x = scale * row.x, y = scale * row.y, z = scale * row.z;
    matrix.row3.x = x;
    matrix.row3.y = y;
    matrix.row3.z = z;
    matrix.row3.w = 1.0f;
    m->transform.row0.w = 0.0f;
    m->transform.row1.w = 0.0f;
    m->transform.row2.w = 0.0f;
    m->transform.row3.w = 1.0f;
    sub_13F70(&matrix, &matrix, m);
    self->direction = matrix.row2;
}
