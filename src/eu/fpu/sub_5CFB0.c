/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005CFB0 (disc)
 * Extent   : 0x0005CFB0 .. 0x0005D1B0 (512 bytes, 128 instructions)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Callee   : `sub_133A0`, at 0x000133A0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4E8, 0x0088A4F4, 0x0088A500 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
typedef struct __attribute__((aligned(16))) { float x,y,z,w; } V;
struct Point { char pad[48]; V pos; char tail[80]; };
struct List { char pad[4]; unsigned short *ids; char gap[2]; unsigned short count; };
struct Owner;
struct S { char pad[4]; struct Point *obj; char gap[8]; struct Owner *owner; char rest[112]; struct List *list; };
extern struct Point *g_10723AC0;
extern void sub_133A0(V *,V *,V *);
static inline struct Point *point(int index)
{
    return index == -1 ? 0 : &g_10723AC0[index];
}
static inline V subtract(const V *a,const V *b)
{
    V delta = {a->x-b->x,a->y-b->y,a->z-b->z,a->w-b->w};
    return delta;
}
static inline float square(const V *v)
{
    return v->x*v->x + v->y*v->y + v->z*v->z;
}
static inline V up(void) { V v; v.x = 0; v.y = 1; v.z = 0; v.w = 0; return v; }

struct Point *sub_5CFB0(struct S *s)
{
    struct Point *best = 0;
    float max = 0;
    unsigned i;
    if (s->list) {
        for (i=0;i<s->list->count;i++) {
            struct Point *p = point(s->list->ids[i]);
            V axis;
            V delta = subtract(&p->pos,&s->obj->pos);
            axis = up();
            sub_133A0(&delta,&delta,&axis);
            float d = ppu_sqrt(square(&delta));
            if (d >= max) {
                max = d;
                best = p;
            }
        }
    }
    return best;
}
