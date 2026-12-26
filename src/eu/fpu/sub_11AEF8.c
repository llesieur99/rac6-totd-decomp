/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011AEF8 (disc)
 * Extent   : 0x0011AEF8 .. 0x0011B100 (520 bytes, 130 instructions)
 * Callee   : `sub_CFB18`, at 0x000CFB18 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008918D4, 0x008918EC, 0x008918F4, 0x008918F8, 0x008918FC, 0x00891900, 0x00891904, 0x00891908 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/actor.h"

typedef struct {
    char pad[4];
    Entry *node;
    char gap[24];
    struct Motion {
        char pad[114];
        _Bool flip;
        char tail[13];
    } motion;
    Phase phase;
    unsigned id;
    unsigned short next;
    char gap2[6];
    float delay, time, value;
    char gap3[12];
    Vec point;
} Action;

extern char g_10731DA0[];
extern unsigned char sub_14000(void *, float *, float);
extern unsigned char sub_CFB18(void *);

static inline float random01(void)
{
    unsigned n = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = n >> 1;
    return (n >> 8) * 0x1p-24f;
}

static inline void toggle(struct Motion *m)
{
    m->flip = !m->flip;
}

void sub_11AEF8(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 1:
        if (a->next && sub_14000(g_10731DA0, &a->time, 1))
            change(p, a->next);
        break;
    case 3: {
        Vec *v = &a->point, *b = &a->node->pos;
        float x = v->x - b->x, y = v->y - b->y, z = v->z - b->z;
        if (ppu_sqrt(x*x + y*y + z*z) < .1f) {
            change(p, 1);
            a->next = 0;
        }
        break;
    }
    case 4: {
        struct Motion *m = &a->motion;
        if (sub_CFB18(m)) {
            a->value = random01() > .5f ? a->delay * .5f : -1;
            toggle(m);
            a->next = 4;
            change(p, 1);
        }
        break;
    }
    }
}
