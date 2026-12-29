/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_57E50`
 * Address  : 0x00057E50 (disc)
 * Extent   : 0x00057E50 .. 0x000580E0 (656 bytes, 164 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `_ZN12QueryContextC1Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `_ZN12QueryContextD1Ev`, at 0x00011960 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A310, 0x0088A314, 0x0088A318, 0x0088A31C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_57E50.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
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
    char pad_0[4];
    Moby *moby;
    char pad_8[0xc];
    float amount;
};

struct MobyId {
    char pad_0[0x90];
    unsigned int id;
};

extern "C" {
void sub_BBAE8(Reaction *);
void sub_BBB78(Reaction *, Moby *, int);
void sub_BB9D8(Reaction *, float, unsigned int, int, int, float);
void sub_B9DF8(const Vec *, float, QueryContext *, const Reaction *);
}

static inline Vec madd(Vec a, Vec b, float k){ a.x += b.x * k; a.y += b.y * k; a.z += b.z * k; a.w += b.w * k; return a; }
extern "C"
void sub_57E50(Holder *self)
{
    Moby *m = self->moby;
    Part *part = find_part(m->model->table, 4);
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

    Vec position = madd(matrix.row3, matrix.row0, 0.75f);
    QueryContext context(0, 0, 0);
    Moby *owner = self->moby;
    unsigned int id = reinterpret_cast<MobyId *>(owner)->id;
    context.entry = owner;
    context.id = id;
    Reaction reaction;
    sub_BBAE8(&reaction);
    sub_BBB78(&reaction, self->moby, 1);
    sub_BB9D8(&reaction, self->amount, 1, 0, 2, 0.0f);
    sub_B9DF8(&position, 0.6f, &context, &reaction);
}
