/*
 * Target   : EU (BCES00052)
 * Address  : 0x00157C38 (disc)
 * Extent   : 0x00157C38 .. 0x00157E50 (536 bytes, 134 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008928B4, 0x008928BC, 0x008928C0, 0x008928C4, 0x008928C8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/move.h"
typedef struct { unsigned state; float start; unsigned char fresh; } Phase;
typedef struct { char gap[16]; Vec turn, forward, position; } Node;
typedef struct { char gap[4]; Node *node; char pad[12]; Phase phase; Vec point; } Owner;
extern struct { char pad[180]; float time; } g_10731D00;
extern Vec sub_11AC0(const Vec *, const Vec *);
extern unsigned char sub_11330(Node *);
static inline void change(Phase *p, unsigned state)
{
    p->state = state;
    p->fresh = 1;
    p->start = g_10731D00.time;
}
void sub_157C38(Owner *a)
{
    Phase *p = &a->phase;
    switch (p->state) {
    case 0: {
        Vec turn, d = vec_sub(&a->point, &a->node->position);
        turn = a->node->turn;
        d = sub_11AC0(&d, &turn);
        float q = d.x*d.x + d.y*d.y + d.z*d.z;
        float k = 1.0f / ppu_sqrt(q);
        d.x = ppu_fsel(ppu_fsub(q, 1e-30f), d.x*k, 1);
        d.y = ppu_fsel(ppu_fsub(q, 1e-30f), d.y*k, 0);
        d.z = ppu_fsel(ppu_fsub(q, 1e-30f), d.z*k, 0);
        Vec f = a->node->forward;
        if (d.x*f.x + d.y*f.y + d.z*f.z > 0.95f)
            change(p, 1);
        break;
    }
    case 1:
        if (sub_11330(a->node))
            change(p, 2);
    }
}
