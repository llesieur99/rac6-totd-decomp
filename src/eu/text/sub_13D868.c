/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013D868 (disc)
 * Extent   : 0x0013D868 .. 0x0013DD10 (1192 bytes, 298 instructions)
 * Callee   : `sub_13CC30`, at 0x0013CC30 (disc)
 * Callee   : `sub_D0B28`, at 0x000D0B28 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_D1198`, at 0x000D1198 (disc)
 * Callee   : `sub_D0E38`, at 0x000D0E38 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008922D4, 0x008922E0, 0x008922E4, 0x008922E8, 0x008922FC, 0x00892318 (disc)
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
    Phase phase;
    char pad7c[4];
    unsigned char flag;
} Action;

extern Waypoint *g_10723AC0;
extern OwnerExt *sub_13CC30(Action *) __attribute__((visibility("hidden")));
extern void sub_D0B28(MoverReq *, Word, float, float, float);
extern void sub_D1198(MoverReq *);
extern unsigned char sub_D0E38(MoverReq *);

void sub_13D868(Action *a)
{
    Phase *ph = &a->phase;
    unsigned char fresh = ph->fresh;
    ph->fresh = 0;
    if (fresh) {
        OwnerExt *o = sub_13CC30(a);
        Vec goal;
        if (o->point_index == -1) {
            goal = o->target_pos;
        } else {
            goal = g_10723AC0[o->point_index].pos;
        }
        MoverReq *m = &a->mover;
        sub_D0B28(m, a->unit->f550, 0.0f, 1.0f, 0.1f);
        m->clip = pick_clip(a->unit, 4, a->unit->f5b4);
        m->pos = goal;
        sub_D1198(m);
    } else {
        a->flag = 1;
        if (sub_D0E38(&a->mover)) {
            a->flag = 0;
            Body *body = (Body *)a->unit;
            aim(body, &body->f_580, 0);
            change(ph, 5);
        }
    }
}
