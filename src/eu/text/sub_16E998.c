/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016E998 (disc)
 * Extent   : 0x0016E998 .. 0x0016EB40 (424 bytes, 106 instructions)
 * Callee   : `sub_CFB18`, at 0x000CFB18 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892DCC, 0x00892DD0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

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
    int f_ac;
    unsigned next;
    char gap2[4];
    float delay;
    char gap3[4];
    Vec point;
} Action;

extern unsigned char sub_CFB18(void *);

static inline void toggle(struct Motion *m)
{
    m->flip = !m->flip;
}

void sub_16E998(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 1:
        if (g_10731D00.now - p->start > a->delay && a->next)
            change(p, a->next);
        break;
    case 3: {
        Vec *v = &a->point, *b = &a->node->pos;
        float x = v->x - b->x, y = v->y - b->y, z = v->z - b->z;
        if (__builtin_sqrt(x*x + y*y + z*z) < .1f) {
            change(p, 1);
            a->next = 0;
        }
        break;
    }
    case 4: {
        struct Motion *m = &a->motion;
        if (sub_CFB18(m)) {
            toggle(m);
            a->next = 4;
            change(p, 1);
        }
        break;
    }
    }
}
