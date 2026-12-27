/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_18B350`
 * Address  : 0x0018B350 (disc)
 * Extent   : 0x0018B350 .. 0x0018B6A8 (856 bytes, 214 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_13440`, at 0x00013440 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_139C0`, at 0x000139C0 (disc)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Callee   : `sub_12600`, at 0x00012600 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893814, 0x00893830, 0x00893844, 0x00893898, 0x0089389C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * FPU.h: fsqrt, fsub and fsel of the vector normalisation.
 */
#include "../text/moby.h"
#include "FPU.h"

struct Self {
    char pad_0[0x14];
    Moby *moby;
};

struct ProjUnit {
    char pad_0[0x30];
    Vec vel;
    char pad_40[0x10];
    float f_50;
    float f_54;
};

struct ProjNode {
    char pad_0[0x40];
    ProjUnit *unit;
};

struct Tuning {
    char pad_0[0xc10];
    float f_c10;
};

struct Request {
    Moby *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x18];
} __attribute__((aligned(16)));

extern "C" {
extern Tuning g_101B9EE8;
extern void sub_13440(Vec *, float *, const Vec *, const Vec *, const Vec *, float, float);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern void sub_139C0(Axes *, const Vec *, const Vec *);
extern ProjNode *sub_11B70(int, int, const Vec *, const Axes *, float);
extern void sub_12600(ProjUnit *, Moby *);
extern void sub_137E0(Request *, int);
extern void sub_11070(int *, Request *);
}

static inline void set(Vec &d, const Vec &s)
{
    d.x = s.x;
    d.y = s.y;
    d.z = s.z;
    d.w = s.w;
}

static inline Vec subtract(const Vec &a, const Vec &b)
{
    Vec d = { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w };
    return d;
}

static inline void normalize3(Vec &v)
{
    float square = v.x * v.x + v.y * v.y + v.z * v.z;
    float inverse = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1e-30f);
    float x = ppu_fsel(valid, v.x * inverse, 1.0f);
    float y = ppu_fsel(valid, v.y * inverse, 0.0f);
    float z = ppu_fsel(valid, v.z * inverse, 0.0f);
    v.x = x;
    v.y = y;
    v.z = z;
}

static inline void part_position(Moby *m, unsigned index, Vec &position)
{
    Part *part = find_part(m->model->table, index);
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
    set(position, matrix.row3);
}

extern "C"
void sub_18B350(Self *self, const Vec *target)
{
    Vec up;
    Vec vel;
    Vec pos;
    part_position(self->moby, 0, pos);

    up = self->moby->transform.row1;
    float t;
    sub_13440(&vel, &t, &pos, target, &up, 10.0f, 1.0f);

    Vec diff = subtract(*target, pos);
    diff = sub_11AC0(&diff, &up);
    normalize3(diff);

    Axes axes;
    sub_139C0(&axes, &up, &diff);

    float speed = g_101B9EE8.f_c10;
    ProjNode *proj = sub_11B70(0, 1278, &pos, &axes, 1.0f);
    ProjUnit *pu = proj->unit;
    sub_12600(pu, self->moby);
    pu->vel = vel;
    pu->f_50 = t;
    pu->f_54 = speed;

    {
        Request req;
        int res;
        sub_137E0(&req, 56);
        req.moby = self->moby;
        req.f_64 = 1;
        sub_11070(&res, &req);
    }
}
