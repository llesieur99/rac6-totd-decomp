/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_1820E0`
 * Address  : 0x001820E0 (disc)
 * Extent   : 0x001820E0 .. 0x001822D8 (504 bytes, 126 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `_ZN12QueryContextC1Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_BBAB8`, at 0x000BBAB8 (disc)
 * Callee   : `sub_BBB48`, at 0x000BBB48 (disc)
 * Callee   : `sub_BB9A8`, at 0x000BB9A8 (disc)
 * Callee   : `sub_B9DC8`, at 0x000B9DC8 (disc)
 * Callee   : `_ZN12QueryContextD1Ev`, at 0x00011960 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008934CC, 0x008934D0, 0x008934D4, 0x008934D8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

#include "moby.h"

struct Reaction {
    int words[11];
};

struct QueryContext {
    QueryContext(int, int, int);
    ~QueryContext();
    char pad_0[16];
    Moby *entry;
    unsigned int id;
    char pad_18[16];
};

struct Holder {
    char pad_0[0x14];
    Moby *moby;
};

struct MobyId {
    char pad_0[0x90];
    unsigned int id;
};

struct Tuning {
    char pad_0[0x628];
    float amount;
};

extern "C" {
extern Tuning g_101B9EE8;
void sub_BBAB8(Reaction *);
void sub_BBB48(Reaction *, Moby *, int);
void sub_BB9A8(Reaction *, float, unsigned int, int, int, float);
void sub_B9DC8(const Vec *, float, QueryContext *, const Reaction *);
}

extern "C"
void sub_1820E0(Holder *self)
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

    Vec position;
    position.x = matrix.row3.x;
    position.y = matrix.row3.y;
    position.z = matrix.row3.z;
    position.w = matrix.row3.w;
    float amount = g_101B9EE8.amount;
    Reaction reaction;
    sub_BBAB8(&reaction);
    sub_BBB48(&reaction, self->moby, 1);
    sub_BB9A8(&reaction, amount, 1, 0, 10, 0.0f);
    QueryContext context(0, 0, 0);
    Moby *owner = self->moby;
    unsigned int id = reinterpret_cast<MobyId *>(owner)->id;
    context.entry = owner;
    context.id = id;
    sub_B9DC8(&position, 0.5f, &context, &reaction);
}
