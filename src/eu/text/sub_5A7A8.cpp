/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_5A7A8`
 * Address  : 0x0005A7A8 (disc)
 * Extent   : 0x0005A7A8 .. 0x0005A9D8 (560 bytes, 140 instructions)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_68070`, at 0x00068070 (disc)
 * Callee   : `sub_692A0`, at 0x000692A0 (disc)
 * Callee   : `sub_5A598`, at 0x0005A598 (disc)
 * Callee   : `sub_59EB0`, at 0x00059EB0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A3CC, 0x0088A3D0, 0x0088A3F4, 0x0088A400, 0x0088A404 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

#include "moby.h"

struct Effect;

struct Request {
    Moby *entry;
    char pad_4[0x60];
    int attached;
    char pad_68[0x18];
};

struct Source {
    char pad_0[0x14];
    Moby *moby;
};

struct Holder {
    char pad_0[4];
    Moby *moby;
    char pad_8[8];
    Source *source;
    char pad_14[0xC];
    char effect[0x56];
    unsigned short count;
};

extern "C" {
void sub_137E0(Request *, int);
void sub_11070(int *, Request *);
void sub_68070(Effect *);
void sub_692A0(Effect *, Vec, float, float, float, float, float);
void sub_5A598(unsigned long long) __attribute__((visibility("hidden")));
void sub_59EB0(unsigned long long) __attribute__((visibility("hidden")));
}

static inline void emit(Source *source)
{
    Request request;
    int result;
    sub_137E0(&request, 76);
    request.entry = source->moby;
    request.attached = 1;
    sub_11070(&result, &request);
}

extern "C"
void sub_5A7A8(Holder *self)
{
    emit(self->source);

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

        Effect *effect = reinterpret_cast<Effect *>(self->effect);
        Vec position;
        position.x = matrix.row3.x;
        position.y = matrix.row3.y;
        position.z = matrix.row3.z;
        position.w = matrix.row3.w;
        sub_68070(effect);
        sub_692A0(effect, position, 20.0f, 40.0f, 0.1f, 10.0f, 1.0f);

    }
    sub_5A598((unsigned int)self);
    if (self->count > 2)
        sub_59EB0((unsigned int)self);
}
