/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_50318`
 * Address  : 0x00050318 (disc)
 * Extent   : 0x00050318 .. 0x00050470 (344 bytes, 86 instructions)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_1E8E30`, at 0x001E8E30 (disc)
 * Callee   : `sub_4D8C8`, at 0x0004D8C8 (disc)
 * Callee   : `sub_683F8`, at 0x000683F8 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots   : 0x0088A144, 0x0088A160, 0x0088A178, 0x0088A214, 0x0088A218, 0x0088A21C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "node.h"
struct Self {
    char pad[20]; Node *owner;
    char gap[840]; unsigned key;
    char rest[1023]; u8 selector;
};
struct Fields { char pad[108]; float a,b; char gap[4]; u8 x,y; };
struct Tail { char pad[100]; float value; int flag; };
extern "C" {
unsigned sub_4D8C8(u8) LOCAL;
bool sub_13C10(Unit *, int);
void *sub_134C0(Unit *);
Fields *sub_683F8(void *);
void sub_1E8E30(Node *, Node *, float, float);
}
extern "C"
void sub_50318(Self *p)
{
    if (p->key)
        return;
    p->key = sub_4D8C8(p->selector);
    Node *node = lookup(p->key);
    if (!node)
        return;
    if (node->unit && sub_13C10(node->unit, 185)) {
        Unit *u = node->unit;
        Fields *f = sub_683F8(sub_134C0(u));
        f->a = 15.0f;
        f->x = 1;
        f->b = 10.0f;
        f->y = 1;
        Tail *tail = (Tail *)((char *)u + 8128);
        tail->value = 2.6f;
        tail->flag = 1;
    }
    sub_1E8E30(node, p->owner, 6.28319f, 1.0f);
}
