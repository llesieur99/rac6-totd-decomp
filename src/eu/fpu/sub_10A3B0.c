/*
 * Target   : EU (BCES00052)
 * Address  : 0x0010A3B0 (disc)
 * Extent   : 0x0010A3B0 .. 0x0010A9D8 (1576 bytes, 394 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_CC910`, at 0x000CC910 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_CC960`, at 0x000CC960 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891394, 0x00891398, 0x0089139C, 0x008913A0, 0x008913A4,
 *            0x008913A8, 0x008913AC, 0x008913B0, 0x008913B4, 0x008913B8,
 *            0x008913BC, 0x008913C0, 0x008913C4, 0x008913C8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "FPU.h"

typedef unsigned int Word;
typedef unsigned long long Handle;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { float x, y, z; } Point;
typedef struct { Point a, b; } Segment;
typedef struct { char data[32]; } Clip;
typedef struct { Word kind, variant; } ClipInfo;
typedef struct {
    char pad[0x16];
    unsigned short count;
    char pad18[0x28];
    Clip *clips;
} Model;

typedef struct {
    char pad_0[0x1c4];
    Point a;
    char pad_1d0[4];
    Point b;
} AimTarget;

typedef struct {
    char pad_0[0x10];
    Vec turn;
    char pad_20[0x10];
    Vec pos;
    char pad_40[0x14];
    Model *model;
} Node;

typedef struct Unit Unit;
struct UnitTable {
    char pad_0[0x74];
    void (*set_mode)(Unit *, int);
};
struct Unit {
    struct UnitTable *table;
    char pad_4[0x10];
    Node *entry;
    char pad_18[0x240];
    Handle handle;
    char pad_260[0x2f0];
    AimTarget *target;
    char pad_554[0x44];
    Segment f_598;
    int mode;
    Word f_5b4;
    char pad_5b8[0x2a8];
    int f_860;
};

typedef struct {
    char pad_0[0x28];
    Handle handle;
    Word clip;
    float radius;
    float f_38;
    float f_3c;
    float f_40;
} MoveCtrl;

typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Unit *unit;
    char pad_14[4];
    MoveCtrl ctrl;
    float dist;
    unsigned char f_64;
} Action;

extern Word g_106755B0;
extern Vec sub_13310(Handle *);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern void sub_CC910(MoveCtrl *, AimTarget *, float, float, float);
extern const ClipInfo *sub_13670(Clip *);
extern void sub_CC960(MoveCtrl *);

static inline void aim(Unit *u, const Segment *segment, int mode)
{
    u->mode = mode;
    if (u->target) {
        Point *to = &u->target->a;
        float x = segment->a.x, y = segment->a.y, z = segment->a.z;
        to->x = x;
        to->y = y;
        to->z = z;
        to = &u->target->b;
        x = segment->b.x;
        y = segment->b.y;
        z = segment->b.z;
        to->x = x;
        to->y = y;
        to->z = z;
    }
    u->table->set_mode(u, mode);
}

static inline Vec make_vec(float x, float y, float z, float w)
{
    Vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

static inline Word next_rand(void)
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return g_106755B0;
}

static inline float rand_unit(void)
{
    unsigned int r = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = r >> 1;
    return (float)(r >> 8) * 5.9604645e-08f;
}

static inline Model *unit_model(Unit *u) { return u->entry->model; }
static inline Word model_count(Model *m) { return m->count; }
static inline Word clip_count(Unit *u) { return model_count(unit_model(u)); }

static inline int matches(const ClipInfo *c, Word kind, Word variant)
{
    return c->kind == kind && c->variant == variant;
}

static inline Word find_clip(Unit *u, Word kind, Word variant)
{
    Word first = -1, count = 0, i;
    for (i = 0; i < clip_count(u); ++i) {
        const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
        if (matches(info, kind, variant)) {
            ++count;
            if (first == -1)
                first = i;
        }
    }
    if (count > 1) {
        Word choice = next_rand() % count;
        for (i = 0; i < clip_count(u); ++i) {
            const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
            if (matches(info, kind, variant)) {
                if (choice-- == 0)
                    return i;
            }
        }
    }
    return first;
}

static inline Word pick_clip(Unit *u, Word kind, Word variant)
{
    Word index = find_clip(u, kind, variant);
    if (index == -1)
        index = find_clip(u, kind, 0);
    return index;
}

void sub_10A3B0(Action *a)
{
    Unit *u = a->unit;
    Vec turn;
    Vec d;
    Vec target;
    Vec *pos;
    float dist;
    float radius;
    float angle;
    Word clip;

    aim(u, &u->f_598, 1);
    target = sub_13310(&a->unit->handle);
    pos = &a->node->pos;
    d = make_vec(target.x - pos->x, target.y - pos->y,
                 target.z - pos->z, target.w - pos->w);
    turn = a->node->turn;
    d = sub_11AC0(&d, &turn);
    dist = ppu_sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    a->dist = dist;

    switch (a->unit->f_860) {
    case 0:
        radius = 3.0f;
        a->f_64 = 1;
        break;
    case 1:
    case 2:
        a->f_64 = dist < 8.0f;
        if (!a->f_64)
            radius = 9.0f;
        else
            radius = 3.0f;
        break;
    }

    if (next_rand() & 1)
        angle = rand_unit() * 20.0f - 30.0f;
    else
        angle = rand_unit() * 20.0f + 10.0f;

    MoveCtrl *c = &a->ctrl;
    sub_CC910(c, a->unit->target, 0.0f, 1.0f, 0.05f);
    clip = pick_clip(a->unit, 4, a->unit->f_5b4);
    c->clip = clip;
    c->handle = a->unit->handle;
    c->radius = radius;
    c->f_38 = 0.1f;
    c->f_3c = 0.95f;
    c->f_40 = angle * 0.017453292f;
    sub_CC960(c);
}
