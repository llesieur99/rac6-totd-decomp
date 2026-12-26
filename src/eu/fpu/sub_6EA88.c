/*
 * Target   : EU (BCES00052)
 * Address  : 0x0006EA88 (disc)
 * Extent   : 0x0006EA88 .. 0x0006EB74 (236 bytes, 59 instructions)
 * Callee   : `sub_104C0`, at 0x000104C0 (disc)
 * Callee   : `sub_12A10`, at 0x00012A10 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AC04, 0x0088AC2C, 0x0088AC5C, 0x0088AC60 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec x,y,z; } Basis;
typedef struct { char gap[208]; Vec a,b; char gap2[56]; float timer,limit; } Object;
extern struct { char pad[164]; float step; } g_10731D00;
extern char g_10731DA0[];
extern float sub_12A10(float,float,float,float);
extern void sub_104C0(void *,float *,float);
static inline float length(Vec *v)
{
    return ppu_sqrt(v->x*v->x+v->y*v->y+v->z*v->z);
}
float sub_6EA88(Object *self,float margin)
{
    float d=length(&self->b),other=length(&self->a);
    if(d<other) d=other;
    float threshold=self->limit-margin;
    if(d<threshold) {
        if(self->timer>1) d=sub_12A10(d,threshold,-5,g_10731D00.step);
        sub_104C0(g_10731DA0,&self->timer,1);
    }
    return ppu_fsel(ppu_fsub(d,self->limit),self->limit,d);
}
