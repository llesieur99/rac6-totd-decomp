/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_5C230`
 * Address  : 0x0005C230 (disc)
 * Extent   : 0x0005C230 .. 0x0005C440 (528 bytes, 132 instructions)
 * Callee   : `sub_11D00`, at 0x00011D00 (disc)
 * Callee   : `sub_11D70`, at 0x00011D70 (disc)
 * Callee   : `sub_13D30`, at 0x00013D30 (disc)
 * Callee   : `sub_14180`, at 0x00014180 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A494, 0x0088A498, 0x0088A49C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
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

extern "C" {
ShapeData *sub_14180(Shape *);
ShapePart *sub_13D30(ShapeData *, int);
const Vec4 *sub_11D70(ShapePart *);
int sub_11D00(Node *, Vec4, float, Vec4, unsigned, unsigned, int, unsigned,
              bool, float, int);
}

extern "C"
void sub_5C230(Actor *actor, unsigned first, unsigned last)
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
