/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_5C260`: a routine of six calls and three branches.
 * * `sub_5C470`: a routine of one call and two branches.
 * * `sub_5C710`: a routine of eight calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5C260`
 * Address  : 0x0005C260 (disc)
 * Extent   : 0x0005C260 .. 0x0005C470 (528 bytes, 132 instructions)
 * Symbol   : `sub_5C470`
 * Address  : 0x0005C470 (disc)
 * Extent   : 0x0005C470 .. 0x0005C4F0 (128 bytes, 32 instructions)
 * Symbol   : `sub_5C710`
 * Address  : 0x0005C710 (disc)
 * Extent   : 0x0005C710 .. 0x0005C888 (376 bytes, 94 instructions)
 * Callee   : `sub_11D00`, at 0x00011D00 (disc)
 * Callee   : `sub_11D70`, at 0x00011D70 (disc)
 * Callee   : `sub_13D30`, at 0x00013D30 (disc)
 * Callee   : `sub_14180`, at 0x00014180 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_12580`, at 0x00012580 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A494, 0x0088A498, 0x0088A49C, 0x0088A4A0, 0x0088A4B8,
 *            0x0088A4BC, 0x0088A4C0, 0x0088A4C4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_5C260.cpp
 *
 * The source of `sub_5C260`, `sub_5C470` and `sub_5C710` is by cadelass,
 * who wrote it from the European build, BCES00052 v01.00, and matched it
 * there.  Here it has the disc's addresses, and callers and callees stand
 * in one file.  The names, the types and the layouts are inferences; a
 * type or a global that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "vec4.h"

struct Shape;

struct ShapeData;

struct ShapePart;

struct Node {
    char pad0[0x30];
    Vec4 position;
    char pad40[0x24];
    unsigned key;
    char pad68[0x60];
    Shape *shape;
    char padcc[0xa4];
    unsigned char f_170;
    char pad171[0xf];
};

struct Value { char pad[136]; unsigned flags; };

struct Owner;

struct Vtable { char pad[36]; Value *(*get)(Owner *,int); };

struct Owner { Vtable *vt; };

struct Actor { char pad[4]; Node *node; char gap[8]; Owner *owner; };

extern "C" ShapeData *sub_14180(Shape *);

extern "C" ShapePart *sub_13D30(ShapeData *, int);

extern "C" const Vec4 *sub_11D70(ShapePart *);

extern "C" int sub_11D00(Node *, Vec4, float, Vec4, unsigned, unsigned, int, unsigned,
              bool, float, int);

extern "C" void sub_5C260(Actor *actor, unsigned first, unsigned last)
{
    Owner *o = actor->owner;
    unsigned flags = o->vt->get(o,108)->flags;
    unsigned kind = flags & 0x8290 ? 1 : flags & 0x20400 ? 3 : 0;
    float x = 0.0f, y = 0.0f, z = 0.0f, w = 0.0f;
    if (actor->node->shape && sub_14180(actor->node->shape)) {
        Vec4 part = *sub_11D70(sub_13D30(sub_14180(actor->node->shape), 0));
        x = part.x * 0.25f;
        y = part.y * 0.25f;
        z = part.z * 0.25f;
        w = part.w * 0.25f;
    }
    Vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;

    sub_11D00(actor->node, v, 15.0f, actor->node->position, first, last,
              -1, kind, true, 2.0f, 0);
}

struct sub_5C470_state {
    int active;
    float time;
    unsigned char first;
};

struct Owner_5C470 { char pad[20]; void *obj; };

struct sub_5C470_s0 {
    char pad[16]; struct Owner_5C470 *owner;
    struct sub_5C470_state state;
};

struct sub_5C470_tuning {
    char pad_0[0xB4];
    float f_b4;
};

extern struct sub_5C470_tuning g_10731D00[];

extern "C" bool sub_11330(void *);

extern "C" void sub_5C470(struct sub_5C470_s0 *p0)
{
    struct sub_5C470_state *state = &p0->state;
    if (!state->active) {
        if (sub_11330(p0->owner->obj)) {
            state->active = 1;
            state->first = 1;
            state->time = g_10731D00->f_b4;
        }
    }
}

struct Table { char pad[64]; char *base; };

struct Obj { char pad[84]; struct Table *table; };

struct Owner_5C710;

struct Value_5C710 { char pad[4]; float x; char gap[128]; unsigned flags; };

struct Vtable_5C710 { char pad[36]; struct Value_5C710 *(*get)(struct Owner_5C710 *,int); };

struct Owner_5C710 { struct Vtable_5C710 *vt; char pad[16]; struct Obj *obj; };

struct State { unsigned mode; float time; unsigned char first; };

struct S { char pad[4]; struct Obj *obj; char gap[8]; struct Owner_5C710 *owner; struct State state; unsigned id; float duration; };

extern "C" int sub_11840(struct Obj *,int,int);

extern "C" void sub_11230(struct Obj *,char *,float,float,float);

static inline int first(struct State *p)
{
    unsigned char value = p->first;
    p->first = 0;
    return value;
}

struct Event { struct Obj *obj; char pad[96]; int flag; char tail[22]; unsigned char active; };

extern "C" void sub_12580(struct Obj *,int);

extern "C" void sub_137E0(struct Event *,int);

extern "C" void sub_11070(unsigned *,struct Event *);

extern "C" void sub_116A0(struct Obj *,int);

extern "C" void sub_5C710(struct S *s)
{
    sub_5C470((struct sub_5C470_s0 *)s);
    struct State *p = &s->state;
    switch (p->mode) {
    case 0:
        if (first(p)) {
            struct Owner_5C710 *o = s->owner;
            int index = sub_11840(o->obj,13,0);
            struct Obj *obj = o->obj;
            sub_11230(obj,(index << 5)+obj->table->base,0,.5f,.05f);
        }
        break;
    case 1:
        if (first(p)) {
            sub_12580(s->obj,-1);
            sub_5C260((Actor *)s, 0, 5);
            struct Owner_5C710 *o = s->owner;
            struct Event e;
            unsigned result[4];
            sub_137E0(&e,49);
            e.active = 1;
            e.obj = o->obj;
            e.flag = 1;
            sub_11070(result,&e);
            s->id = result[0];
            sub_116A0(s->obj,0);
            s->duration = 1.5f;
        }
        break;
    }
}
