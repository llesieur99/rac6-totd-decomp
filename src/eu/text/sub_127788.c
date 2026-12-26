/*
 * Target   : EU (BCES00052)
 * Address  : 0x00127788 (disc)
 * Extent   : 0x00127788 .. 0x001278E8 (352 bytes, 88 instructions)
 * Callee   : `sub_19C118`, at 0x0019C118 (disc)
 * Callee   : `sub_19C148`, at 0x0019C148 (disc)
 * Callee   : `sub_19C308`, at 0x0019C308 (disc)
 * Callee   : `sub_19BE80`, at 0x0019BE80 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891D44, 0x00891D48, 0x00891D4C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

typedef struct {
    char pad_0[0x10];
    Body *body;
    float f_14;
    int f_18;
} Action;

extern unsigned int g_106755B0;
extern void sub_19C118(Body *, int);
extern void sub_19C148(Body *, int);
extern void sub_19C308(Body *);
extern void sub_19BE80(Body *);

/* The next random number, from 0 up to 1. */
static inline float random_unit(void)
{
    unsigned int v = g_106755B0 * 0x343FD + 0x269EC3;
    g_106755B0 = v >> 1;
    return (float)(v >> 8) * 5.9604645e-08f;
}

static inline float mix(float low, float high, float t)
{
    return t * (high - low) + low;
}

void sub_127788(Action *a)
{
    Body *body = a->body;
    Body *current;
    a->f_18 = 0;
    aim(body, &body->f_598, 1);
    a->f_14 = mix(5.0f, 10.0f, random_unit());
    current = a->body;
    if (current) {
        *(float *)((char *)current + 0xE1C) = 5.0f;
        sub_19C118(current, 1);
        sub_19C148(current, 1);
        sub_19C308(current);
        sub_19BE80(current);
    }
}
