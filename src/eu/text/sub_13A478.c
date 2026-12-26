/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013A478 (disc)
 * Extent   : 0x0013A478 .. 0x0013A558 (224 bytes, 56 instructions)
 * Callee   : `sub_E3C00`, at 0x000E3C00 (disc)
 * Callee   : `sub_D0E38`, at 0x000D0E38 (disc)
 * Callee   : `sub_13A058`, at 0x0013A058 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089220C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "vec4.h"

typedef struct {
    char pad[0x30];
    Vec4 pos;
    char pad40[0x90 - 0x40];
} Point;

typedef struct {
    char pad[0x850];
    int point_index;
} Owner;

typedef struct {
    char pad[0x20];
    Vec4 pos;
} Sub;

typedef struct {
    char pad0[0x20];
    Sub sub;
    char pad50[0x80 - 0x50];
    unsigned char flag;
} Action;

extern Point *g_10723AC0;
extern void sub_E3C00(Action *);
extern unsigned char sub_D0E38(Sub *);
extern Owner *sub_13A058(Action *) __attribute__((visibility("hidden")));

void sub_13A478(Action *p0)
{
    sub_E3C00(p0);
    Sub *sub = &p0->sub;
    if (sub_D0E38(sub) && p0->flag) {
        Owner *o = sub_13A058(p0);
        Point *pt = (o->point_index == -1) ? 0 : &g_10723AC0[o->point_index];
        sub->pos = pt->pos;
        p0->flag = 0;
    }
}
