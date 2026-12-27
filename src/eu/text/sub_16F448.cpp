/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_16F448`
 * Address  : 0x0016F448 (disc)
 * Extent   : 0x0016F448 .. 0x0016F5B0 (360 bytes, 90 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_16F348`, at 0x0016F348 (disc)
 * Callee   : `sub_16F3B0`, at 0x0016F3B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892DE4, 0x00892DF8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "moby.h"
/* The part transform calls sub_14250 and sub_13F70. */
struct Holder {
    char pad[4]; Moby *moby; char gap[24]; Vec axis;
    char rest[20]; float timer; char tail[8]; unsigned char flag;
};
struct Config { char pad[1492]; unsigned char flag; };
extern "C" Config *sub_16F348(Holder *) LOCAL;
extern "C" void sub_16F3B0(Holder *) LOCAL;

extern "C"
void sub_16F448(Holder *self)
{
    self->flag = sub_16F348(self)->flag;
    sub_16F3B0(self);
    self->timer = self->flag ? 1.5f : 0;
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
    self->axis = matrix.row2;
}
