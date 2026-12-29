/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_73F88`
 * Address  : 0x00073F88
 * Extent   : 0x00073F88 .. 0x0007410C (388 bytes, 97 instructions)
 * Callee   : `sub_68428`, at 0x00068428 (disc)
 * Callee   : `sub_10A50`, at 0x00010A50 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_73F88.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "vector_records.h"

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

extern "C" Holder *sub_68428(Source *);
extern "C" Info *sub_10A50(void *);

static inline Vec sub(const Vec *a, const Vec *b){Vec r={a->x-b->x,a->y-b->y,a->z-b->z,a->w-b->w};return r;}
static inline float dot(const Vec *a, const Vec *b){return a->x*b->x+a->y*b->y+a->z*b->z;}
static inline Vec madd(const Vec *a, const Vec *b, float t){Vec r={a->x+b->x*t,a->y+b->y*t,a->z+b->z*t,a->w+b->w*t};return r;}
extern "C" void sub_73F88(Path *self, Source *p)
{
    Info *info = sub_10A50(sub_68428(p)->f_28);
    self->f_80 = info->shape->f_30;
    self->f_90 = info->shape->f_20;
    self->f_b0 = info->f_10;
    self->f_b4 = info->f_14;
    Vec d = sub(&p->f_30, &self->f_80);
    float t = dot(&d, &p->f_a0);
    self->f_a0 = madd(&self->f_80, &p->f_a0, t);
    self->table->f_40(self, p);
}
