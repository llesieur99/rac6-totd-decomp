/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_59B68`
 * Address  : 0x00059B68 (disc)
 * Extent   : 0x00059B68 .. 0x00059EAC (836 bytes, 209 instructions)
 * Callee   : `sub_11930`, at 0x00011930 (disc)
 * Callee   : `sub_10670`, at 0x00010670 (disc)
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Callee   : `sub_139C0`, at 0x000139C0 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A3C8, 0x0088A3CC, 0x0088A3D0, 0x0088A3D4, 0x0088A3D8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

#include "moby.h"

struct Spot {
    char pad_0[0x20];
    Vec forward;
    Vec position;
    char pad_40[0x50];
};

struct Link {
    char pad_0[0x79];
    u8 flags;
};

struct Body {
    Transform transform;
    char pad_40[8];
    Handle handle;
    unsigned short f_50;
    char pad_52[2];
    unsigned int *model;
    char pad_58[0x28];
    Link *first;
    unsigned int f_84;
    Link *second;
    char pad_8c[0xc];
    unsigned int f_98;
    char pad_9c[0x34];
    float scale;
};

struct Mark {
    int type;
    float x, y, z;
    float value;
};

struct Spawned {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad_4[0x10];
    Body *body;
    char pad_18[0x210];
    Mark marks[2];
    char pad_250[0x658];
    int f_8a8;
};

struct Info { char pad_0[4]; float range; };

struct Item {
    Handle handle;
    int kind;
    int pad_c;
};

struct List {
    char pad_0[0x14];
    Info *info;
    Item *items;
    int *count;
};

extern "C" {
extern Spot *g_10723AC0;
extern Body *sub_11930(int);
extern Spawned *sub_10670(Body *, int, int, int);
extern void sub_10770(unsigned int, unsigned int, unsigned int);
extern void sub_12980(unsigned int, unsigned int, unsigned int, unsigned int,
                      Body *, void *, float, unsigned int);
extern void sub_139C0(Body *, const Vec &, const Vec &);
extern void sub_116A0(Body *, int);
extern void sub_10350(Link *, Link *);
}

static inline Vec make_vec(float x, float y, float z, float w)
{
    Vec v = { x, y, z, w };
    return v;
}

static inline Vec add(const Vec &a, const Vec &b)
{
    Vec v = { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w };
    return v;
}

static inline Vec copy(const Vec &v)
{
    return v;
}

static inline void set_mark(Mark *mark, Vec at, float value)
{
    mark->value = value;
    mark->x = at.x;
    mark->y = at.y;
    mark->z = at.z;
    mark->type = 3;
}

extern "C"
void sub_59B68(List *self, int kind)
{
    Spot *spot = 0;
    if (kind != -1)
        spot = &g_10723AC0[kind];
    Body *body = sub_11930(11);
    Spawned *unit = sub_10670(body, 234, 0, 0);
    if (body->f_50 != 0xFFFF) {
        unsigned int *model;
        sub_10770((unsigned int)body->first, body->f_84, (unsigned int)body->second);
        model = body->model;
        sub_12980((unsigned int)body->first, model[18], (unsigned int)body->second,
                  model[19], body, &body->transform.row3, body->scale, body->f_98);
    }
    body->transform.row3 = add(spot->position, make_vec(0.0f, 20.0f, 0.0f, 0.0f));
    sub_139C0(body, make_vec(0.0f, 1.0f, 0.0f, 0.0f), copy(spot->forward));
    unit->f_8a8 = 1;
    sub_116A0(unit->body, 0);
    Body *b = unit->body;
    if (b->f_50 != 0xFFFF) {
        Link *first = b->first;
        Link *second = b->second;
        sub_10350(first, second);
        if (first)
            first->flags &= ~8;
        if (second)
            second->flags &= ~8;
    }
    unit->v2();
    set_mark(&unit->marks[0], spot->position, self->info->range);
    set_mark(&unit->marks[1], spot->position, 100.0f);
    self->items[*self->count].handle = body->handle;
    self->items[*self->count].kind = kind;
    ++*self->count;
}
