/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015F520 (disc)
 * Extent   : 0x0015F520 .. 0x0015F918 (1016 bytes, 254 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_15D3C0`, at 0x0015D3C0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10019840`, at 0x10019840 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892A08, 0x00892A0C, 0x00892A28, 0x00892A44, 0x00892A50 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_break.h"

typedef struct {
    char pad_0[4];
    Entry *entry;
    char pad_8[8];
    Unit *unit;
    char pad_14[0x24];
    Phase phase;
    char pad_44[8];
    unsigned char step;
    char pad_4d[0x13];
    char request[0x18];
    float speed;
} Action;

extern float g_10019840[];
extern void sub_11230(Entry *, Clip *, float, float, float);
extern float sub_12B60(Entry *);
extern void sub_15D3C0(Action *, char *, int) __attribute__((visibility("hidden")));

static inline int entered(Phase *p)
{
    int fresh = p->fresh;
    p->fresh = 0;
    return fresh;
}

void sub_15F520(Action *a)
{
    if (entered(&a->phase)) {
        float speed = a->speed;
        Unit *u = a->unit;
        Word i = pick_clip(u, 7, u->f5b4);
        if (i != -1)
            sub_11230(u->entry, &u->entry->model->clips[i], 0.0f, speed, 0.5f);
        a->step = 0;
    }
    float left = sub_12B60(a->entry);
    if (g_10019840[a->step] <= left) {
        switch (a->step) {
        case 0:
            a->step = 1;
            sub_15D3C0(a, a->request, 0);
            break;
        default:
            change(&a->phase, 0);
        }
    }
}
