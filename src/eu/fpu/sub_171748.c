/*
 * Target   : EU (BCES00052)
 * Address  : 0x00171748 (disc)
 * Extent   : 0x00171748 .. 0x001718C0 (376 bytes, 94 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892E3C, 0x00892E40, 0x00892E44, 0x00892E48, 0x00892E5C (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_170DE8`, at 0x00170DE8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/shot.h"
static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float x = v->x * scale, y = v->y * scale, z = v->z * scale;
    float valid = ppu_fsub(square, 1.0e-30f);
    v->x = ppu_fsel(valid, x, 1.0f);
    v->y = ppu_fsel(valid, y, 0.0f);
    v->z = ppu_fsel(valid, z, 0.0f);
}


typedef struct { char pad[4]; Node *node; char gap[8]; Owner *owner; Phase phase; } Action;
extern Clock g_10731D00;
extern Owner *sub_170DE8(Action *) __attribute__((visibility("hidden"),pure));
extern Vec sub_11AC0(const Vec *, const Vec *);
extern void sub_11230(Node *, char *, float, float, float);
extern unsigned char sub_11330(Node *);
void sub_171748(Action *s)
{
    Phase *p = &s->phase;
    unsigned char fresh = p->fresh;
    p->fresh = 0;
    if (fresh) {
        Owner *o = sub_170DE8(s);
        Vec axis;
        Node *node;
        o->look = s->node->forward;
        axis = o->node->up;
        o->look = sub_11AC0(&o->look,&axis);
        normalize(&o->look);
        node = s->owner->node;
        sub_11230(node,node->model->clips,0,1,0.1f);
    }
    if (sub_11330(s->node)) {
        p->state = 0;
        p->fresh = 1;
        p->since = g_10731D00.now;
    }
}
