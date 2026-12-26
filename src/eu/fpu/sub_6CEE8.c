/*
 * Target   : EU (BCES00052)
 * Address  : 0x0006CEE8 (disc)
 * Extent   : 0x0006CEE8 .. 0x0006D010 (296 bytes, 74 instructions)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088ABE0, 0x0088ABE4, 0x0088ABE8, 0x0088ABEC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec x,y,z; } Basis;
typedef struct { Basis basis; Vec pos; } Node;
typedef struct Object Object;
typedef void (*Method)(Object *,Node *);
struct Object { Method *methods; char gap[12]; Basis basis; Vec pos; char pad[48]; Vec target,origin,dir; float angle,distance; };
typedef struct { char pad[8]; Node *node; char gap[80]; float distance,angle; } Record;
extern Record *sub_10620(Object *);
void sub_6CEE8(Object *self,Node *other)
{
    Record *r=sub_10620(self);
    self->origin=r->node->pos;
    self->dir=r->node->basis.z;
    Vec *d=&self->dir;
    float q=d->x*d->x+d->y*d->y+d->z*d->z;
    float inv=1.0f/ppu_sqrt(q);
    float x=d->x*inv,y=d->y*inv,z=d->z*inv;
    float c=ppu_fsub(q,1e-30f);
    d->x=ppu_fsel(c,x,1.0f);
    d->y=ppu_fsel(c,y,0.0f);
    d->z=ppu_fsel(c,z,0.0f);
    self->distance=r->distance;
    self->angle=r->angle*0.017453292f;
    self->target=other->pos;
    self->methods[16](self,other);
}
