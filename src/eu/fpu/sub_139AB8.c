/*
 * Target   : EU (BCES00052)
 * Address  : 0x00139AB8 (disc)
 * Extent   : 0x00139AB8 .. 0x00139CF0 (568 bytes, 142 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008921D8, 0x008921DC, 0x008921E0, 0x008921E4 (disc)
 * FPU.h supplies the scalar negation, select, and square root. No C credit.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/vec4.h"

typedef struct Owner Owner;
typedef struct {
    char pad[88];
    int (*select)(Owner *, int);
} Table;
struct Sub {
    char pad_0[0x10];
    Vec4 vel;
    char pad_20[0x28];
    float dt;
};
typedef struct {
    char pad0[0x120];
    struct Sub sub;
} Mover;
struct Owner {
    Table *table;
    char pad4[0x550 - 4];
    Mover *mover;
};
typedef struct {
    char pad[16];
    Vec4 turn;
    char pad20[16];
    Vec4 position;
} Node;
typedef struct {
    char pad[4];
    Node *node;
    char pad8[8];
    Owner *owner;
    char pad14[0x80 - 0x14];
    Vec4 goal;
} State;

extern Vec4 sub_11AC0(const Vec4 *, const Vec4 *);
extern _Bool sub_BEE18(Owner *, int, int);

static inline Vec4 subtract(const Vec4 *a, const Vec4 *b)
{
    return (Vec4){a->x - b->x, a->y - b->y, a->z - b->z, a->w - b->w};
}

static inline Vec4 vec_scale(float s, const Vec4 *v)
{
    Vec4 r;
    r.x = s * v->x;
    r.y = s * v->y;
    r.z = s * v->z;
    r.w = s * v->w;
    return r;
}

static inline Vec4 sub_vel(const struct Sub *s)
{
    float dt = s->dt;
    float inv = ppu_fsel(ppu_fneg(dt), 0.0f, 1.0f / dt);
    return vec_scale(inv, &s->vel);
}

void sub_139AB8(State *s)
{
    Vec4 turn, d;
    d = subtract(&s->goal, &s->node->position);
    turn = s->node->turn;
    d = sub_11AC0(&d, &turn);
    Owner *o = s->owner;
    Mover *m = o->mover;
    Vec4 vel = sub_vel(&m->sub);
    float sq = d.x * d.x + d.y * d.y + d.z * d.z;
    float spd = ppu_sqrt(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
    if (sq > 0.01f && spd < 0.03f) {
        int action = o->table->select(o, 13);
        sub_BEE18(s->owner, action, 1);
    }
}
