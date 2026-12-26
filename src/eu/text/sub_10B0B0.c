/*
 * Target   : EU (BCES00052)
 * Address  : 0x0010B0B0 (disc)
 * Extent   : 0x0010B0B0 .. 0x0010B368 (696 bytes, 174 instructions)
 * Callee   : `sub_10AE28`, at 0x0010AE28 (disc)
 * Callee   : `sub_D0400`, at 0x000D0400 (disc)
 * Callee   : `sub_D09F8`, at 0x000D09F8 (disc)
 * Callee   : `sub_D1198`, at 0x000D1198 (disc)
 * Callee   : `sub_D10F0`, at 0x000D10F0 (disc)
 * Callee   : `sub_D2080`, at 0x000D2080 (disc)
 * Callee   : `sub_11E60`, at 0x00011E60 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008913F8, 0x008913FC, 0x00891404, 0x00891410, 0x00891414,
 *            0x00891418, 0x0089141C, 0x00891420, 0x00891424 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "actor.h"

typedef struct {
    char pad_0[4];
    unsigned short *ids;
    char pad_8[2];
    unsigned short count;
    char pad_c[4];
} Region;

typedef struct {
    char pad_0[0x20];
    Vec forward;
    Vec pos;
    char pad_40[0x50];
} Point;

typedef struct {
    float f_0;
    float f_4;
    float f_8;
    Word f_c;
    int f_10;
    int f_14;
} Config;

typedef struct {
    char pad_0[0x30];
    Vec pos;
    char pad_40[0x20];
    float f_60;
    char pad_64[0x1c];
} IdleCtrl;

typedef struct {
    char pad_0[0x20];
    Vec pos;
    Vec forward;
    float f_40;
    char pad_44[0xc];
} MoveCtrl;

typedef struct {
    char pad_0[4];
    Entry *node;
    char pad_8[8];
    Unit *unit;
    Config *cfg;
    char pad_18[8];
    IdleCtrl idle;
    MoveCtrl move;
    Phase phase;
    float f_fc;
    float f_100;
} Action;

extern Region *g_10723AD4;
extern Point *g_10723AC0;

extern void sub_10AE28(Action *) __attribute__((visibility("hidden")));
extern void sub_D0400(IdleCtrl *);
extern void sub_D09F8(IdleCtrl *);
extern void sub_D1198(MoveCtrl *);
extern void sub_D10F0(MoveCtrl *);
extern void sub_D2080(Word);
extern float sub_11E60(Entry *, int);
extern void sub_11230(Entry *, Clip *, float, float, float);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

static inline Region *get_region(int idx)
{
    return idx == -1 ? 0 : &g_10723AD4[idx];
}

static inline Point *get_point(int idx)
{
    return idx == -1 ? 0 : &g_10723AC0[idx];
}

static inline float rand_range(float lo, float hi)
{
    unsigned int r = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = r >> 1;
    return ((float)(r >> 8) * 5.9604645e-08f) * (hi - lo) + lo;
}

void sub_10B0B0(Action *a)
{
    sub_10AE28(a);
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        if (entered(p)) {
            IdleCtrl *idle = &a->idle;
            idle->f_60 = -1.0f;
            idle->pos = a->node->pos;
            sub_D0400(idle);
            a->f_fc = a->cfg->f_4;
            a->f_100 = a->cfg->f_8;
        }
        sub_D09F8(&a->idle);
        break;
    case 1:
        if (entered(p)) {
            Config *cfg = a->cfg;
            Region *r = get_region(cfg->f_10);
            Point *pt;
            if (r && r->count != 0) {
                cfg->f_c++;
                if (cfg->f_c >= r->count)
                    cfg->f_c = 0;
                pt = get_point(r->ids[cfg->f_c]);
            } else {
                pt = get_point(cfg->f_14);
            }
            MoveCtrl *move = &a->move;
            move->pos = pt->pos;
            move->forward = pt->forward;
            move->f_40 = 1.0f;
            sub_D1198(move);
        }
        sub_D10F0(&a->move);
        break;
    case 2:
        if (entered(p)) {
            float start = sub_11E60(a->node, 14);
            float speed = rand_range(0.9f, 1.1f);
            Entry *e = a->unit->entry;
            sub_11230(e, &e->model->clips[14], start, speed, 0.2f);
        }
        if (a->unit->f550)
            sub_D2080(a->unit->f550);
        break;
    }
}
