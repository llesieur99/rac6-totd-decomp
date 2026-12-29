/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Fires a moby from part 6 or 7 of the model of the object's moby, upright
 * or with two axes turned over, and attaches the object's effect to it.
 * Names and layouts are provisional.
 *
 * Inferred from the bytes: the union of the four rows with four quadwords
 * (the rows are kept in memory and copied as records), and the two masks
 * that keep the part index in 6..7.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_4B208`
 * Address  : 0x0004B208 (disc)
 * Extent   : 0x0004B208 .. 0x0004B610 (1032 bytes, 258 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Callee   : `sub_10E60`, at 0x00010E60 (disc)
 * Callee   : `sub_68070`, at 0x00068070 (disc)
 * Callee   : `sub_680A0`, at 0x000680A0 (disc)
 * Callee   : `sub_692D0`, at 0x000692D0 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Global   : `g_10675450`, at 0x10675450 (disc)
 * Global   : `g_10675460`, at 0x10675460 (disc)
 * Global   : `g_10675470`, at 0x10675470 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Global   : `g_843040`, at 0x00843040 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A020, 0x0088A038, 0x0088A03C, 0x0088A050, 0x0088A058,
 *            0x0088A090, 0x0088A0C0, 0x0088A0D4, 0x0088A0D8, 0x0088A0DC,
 *            0x0088A0E0, 0x0088A104, 0x0088A108, 0x0088A10C, 0x0088A110,
 *            0x0088A114 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_4B208.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "moby.h"

struct Shot;
struct Effect {
    void *table;
    char pad_4[0x30];
    int f_34;
    char pad_38[0x70];
};
struct Spawned { char pad_0[0x40]; Shot *shot; };
struct Self {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x418];
    Effect effect;
    unsigned short flags;
};
/* The four rows handed to the new moby: its axes and position. */
union Placement {
    Matrix matrix;
    vector unsigned int quad[4];
};
struct Settings { char pad_0[0xCF0]; float f_cf0; };

extern "C" {
extern Vec g_10675450, g_10675460, g_10675470;
extern Settings g_101B9EE8;
extern char g_843040[];
extern Spawned *sub_11B70(int, int, const Vec *, const Axes *, float);
extern void sub_10E60(Shot *, Moby *, float, float, float, float, int, int, float, float);
extern void sub_68070(Effect *);
extern void sub_680A0(Effect *);
extern void sub_692D0(Effect *, Vec, float, float, float, float, float);
extern void sub_116A0(Spawned *, int);
}

static inline int larger(int a, int b)
{
    return a - ((a - b) & ((a - b) >> 31));
}

static inline int smaller(int a, int b)
{
    return a + ((b - a) & ((b - a) >> 31));
}

static inline Vec negate(const Vec &a)
{
    Vec r = { -a.x, -a.y, -a.z, -a.w };
    return r;
}

static inline void set(Vec &d, const Vec &s)
{
    d.x = s.x;
    d.y = s.y;
    d.z = s.z;
    d.w = s.w;
}

static inline void set_rows(Matrix &m, const Matrix &a)
{
    float x0 = a.row0.x, y0 = a.row0.y, z0 = a.row0.z, w0 = a.row0.w;
    float x1 = a.row1.x, y1 = a.row1.y, z1 = a.row1.z, w1 = a.row1.w;
    float x2 = a.row2.x, y2 = a.row2.y, z2 = a.row2.z, w2 = a.row2.w;

    m.row0.x = x0;
    m.row0.y = y0;
    m.row0.z = z0;
    m.row0.w = w0;
    m.row1.x = x1;
    m.row1.y = y1;
    m.row1.z = z1;
    m.row1.w = w1;
    m.row2.x = x2;
    m.row2.y = y2;
    m.row2.z = z2;
    m.row2.w = w2;
}

extern "C"
void sub_4B208(Self *self, int index, int upright)
{
    self->flags |= 4;
    Moby *m = self->moby;
    index = smaller(larger(index, 6), 7);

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
    Placement placement;
    set(placement.matrix.row3, matrix.row3);

    if (upright) {
        placement.matrix.row0 = g_10675450;
        placement.matrix.row1 = g_10675460;
        placement.matrix.row2 = g_10675470;
    } else {
        placement.matrix.row0 = g_10675450;
        placement.matrix.row1 = negate(g_10675460);
        placement.matrix.row2 = negate(g_10675470);
    }
    set_rows(matrix, placement.matrix);

    Vec at = placement.matrix.row3;
    Spawned *spawned = sub_11B70(0, 449, &at, reinterpret_cast<Axes *>(&matrix), 1.0f);
    sub_10E60(spawned->shot, self->moby, 1.5f, 0.0f, 25.0f, g_101B9EE8.f_cf0, 1, 1, 0.7f, 0.5f);

    Effect *effect = &self->effect;
    sub_68070(effect);
    effect->table = g_843040;
    effect->f_34 = 0;
    sub_680A0(effect);
    sub_692D0(effect, self->moby->transform.row3, 40.0f, 80.0f, 0.8f, 10.0f, 1.8f);

    sub_116A0(spawned, 0);
}
