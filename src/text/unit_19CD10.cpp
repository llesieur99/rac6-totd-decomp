/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_19CD10`
 * Address  : 0x0019CD10 (disc)
 * Extent   : 0x0019CD10 .. 0x0019CF48 (568 bytes, 142 instructions)
 * Symbol   : `sub_19CF48`
 * Address  : 0x0019CF48 (disc)
 * Extent   : 0x0019CF48 .. 0x0019CF9C (84 bytes, 21 instructions)
 * Callee   : `sub_115D0`, at 0x000115D0 (disc)
 * Callee   : `sub_11A70`, at 0x00011A70 (disc)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Global   : `g_10675540`, at 0x10675540 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893F18, 0x00893F3C, 0x00893F40, 0x00893F44 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The two were matched on the European disc, BCES00052 v01.00, and have
 * the disc's addresses here; the gate has not been run on them on the
 * US disc.
 * The names, the types and the layouts are inferences.
 */

#include "vec4.h"

extern "C" {
typedef struct { unsigned long long value; } Handle;
typedef struct { Handle handle; int field; float time; int count; unsigned char kind,flags; } Node;
typedef struct { char gap[48]; Vec4 vector; } Unit;
typedef struct {
    Vec4 axis;
    char gap[32];
    Vec4 position;
    Unit *unit;
    char gap2[4];
    Handle handle;
    char gap3[8];
    unsigned field88;
    char gap4[8];
    unsigned field100;
    char gap5[40];
    void *list;
} Entry;
typedef struct {
    char gap[20];
    Entry *owner;
    char gap2[0xe54 - 24];
    unsigned char index;
} Actor;
extern char g_10675540[];
extern Entry *sub_11B70(int,int,Vec4 *,void *,float);
extern unsigned char sub_115D0(void *,Handle *);
extern Node *sub_11A70(void *);

static inline Vec4 scale(const Vec4 *v,float s)
{
    Vec4 r = {v->x*s,v->y*s,v->z*s,v->w*s};
    return r;
}

void sub_19CD10(Actor *p,unsigned flags)
{
    Entry *e = sub_11B70(19,900,&p->owner->position,g_10675540,1.0f);
    if (e) {
        e->field88 = p->owner->field100;
        void *list = e->list;
        Handle h = p->owner->handle;
        if (!sub_115D0(list,&h)) {
            Node *node = sub_11A70(list);
            if (node) {
                node->handle = h;
                node->count = 0;
                node->kind = 2;
                node->flags = 0;
                node->time = 0;
            }
        }
        Unit *unit = e->unit;
        if (unit) {
            if (flags & 1)
                unit->vector = scale(&p->owner->axis,3);
            else
                unit->vector = scale(&p->owner->axis,-3);
        }
    }
}
}

extern "C" {


void sub_19CF48(Actor *o)
{
    unsigned char next;

    sub_19CD10(o, o->index);
    next = (unsigned char)(o->index + 1);
    o->index = next;
    if (next > 5) {
        o->index = 0;
    }
}
}
