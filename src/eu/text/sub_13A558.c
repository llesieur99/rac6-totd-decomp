/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013A558 (disc)
 * Extent   : 0x0013A558 .. 0x0013AA30 (1240 bytes, 310 instructions)
 * Callee   : `sub_D0B28`, at 0x000D0B28 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_13A058`, at 0x0013A058 (disc)
 * Callee   : `sub_13A060`, at 0x0013A060 (disc)
 * Callee   : `sub_D1198`, at 0x000D1198 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089220C, 0x00892210, 0x00892220, 0x00892224, 0x00892228 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"
#include "clip_break.h"

typedef struct {
    char pad[0x30];
    Vec pos;
    char pad40[0x90 - 0x40];
} Waypoint;

typedef struct {
    char pad0[0x570];
    Vec target_pos;
    char pad580[0x850 - 0x580];
    int point_index;
} OwnerExt;

typedef struct {
    char pad0[0x20];
    Vec pos;
    char pad30[0x44 - 0x30];
    Word clip;
    char pad48[0x50 - 0x48];
} MoverReq;

typedef struct {
    char pad0[0x10];
    Unit *unit;
    char pad14[0x20 - 0x14];
    MoverReq mover;
    Vec out_pos;
} Action;

extern Waypoint *g_10723AC0;
extern void sub_D0B28(MoverReq *, Word, float, float, float);
extern OwnerExt *sub_13A058(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_13A060(Action *) __attribute__((visibility("hidden")));
extern void sub_D1198(MoverReq *);

void sub_13A558(Action *a)
{
    Body *body = (Body *)a->unit;
    aim(body, &body->f_580, 0);
    MoverReq *m = &a->mover;
    sub_D0B28(m, a->unit->f550, 0.0f, 1.0f, 0.1f);
    m->clip = pick_clip(a->unit, 2, a->unit->f5b4);
    OwnerExt *o = sub_13A058(a);
    if (o->point_index != -1) {
        if (sub_13A060(a)) {
            m->pos = a->out_pos;
        } else {
            Waypoint *pt = (o->point_index == -1) ? 0 : &g_10723AC0[o->point_index];
            m->pos = pt->pos;
        }
    } else {
        m->pos = ((OwnerExt *)a->unit)->target_pos;
    }
    sub_D1198(m);
}
