/*
 * Target   : EU (BCES00052)
 * Address  : 0x00073F58
 * Extent   : 0x00073F58 .. 0x000740DC (388 bytes, 97 instructions)
 * Callee   : `sub_683F8`, at 0x000683F8 (disc)
 * Callee   : `sub_10A50`, at 0x00010A50 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "layout_0029.h"

typedef struct {
    char pad_0[0x20];
    Vec f_20;
    Vec f_30;
} Shape;

typedef struct {
    Shape *shape;
    char pad_4[0xc];
    float f_10;
    float f_14;
} Info;

typedef struct { char pad_0[0x28]; void *f_28; } Holder;

typedef struct Path Path;

typedef struct {
    char pad_0[0x40];
    void (*f_40)(Path *, Source *);
} PathTable;

struct Path {
    PathTable *table;
    char pad_4[0x7c];
    Vec f_80;
    Vec f_90;
    Vec f_a0;
    float f_b0;
    float f_b4;
};

extern Holder *sub_683F8(Source *);
extern Info *sub_10A50(void *);

static inline Vec sub(const Vec *a, const Vec *b){Vec r={a->x-b->x,a->y-b->y,a->z-b->z,a->w-b->w};return r;}
static inline float dot(const Vec *a, const Vec *b){return a->x*b->x+a->y*b->y+a->z*b->z;}
static inline Vec madd(const Vec *a, const Vec *b, float t){Vec r={a->x+b->x*t,a->y+b->y*t,a->z+b->z*t,a->w+b->w*t};return r;}
void sub_73F58(Path *self, Source *p)
{
    Info *info = sub_10A50(sub_683F8(p)->f_28);
    self->f_80 = info->shape->f_30;
    self->f_90 = info->shape->f_20;
    self->f_b0 = info->f_10;
    self->f_b4 = info->f_14;
    Vec d = sub(&p->f_30, &self->f_80);
    float t = dot(&d, &p->f_a0);
    self->f_a0 = madd(&self->f_80, &p->f_a0, t);
    self->table->f_40(self, p);
}
