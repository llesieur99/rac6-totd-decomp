/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1277B8`
 * Address  : 0x001277B8 (disc)
 * Extent   : 0x001277B8 .. 0x00127918 (352 bytes, 88 instructions)
 * Callee   : `sub_19C148`, at 0x0019C148 (disc)
 * Callee   : `sub_19C178`, at 0x0019C178 (disc)
 * Callee   : `sub_19C338`, at 0x0019C338 (disc)
 * Callee   : `sub_19BEB0`, at 0x0019BEB0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891D44, 0x00891D48, 0x00891D4C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1277B8.cpp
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

#include "actor_bounds.h"

typedef struct {
    char pad_0[0x10];
    Body *body;
    float f_14;
    int f_18;
} Action;

extern unsigned int g_106755B0;
extern "C" void sub_19C148(Body *, int);
extern "C" void sub_19C178(Body *, int);
extern "C" void sub_19C338(Body *);
extern "C" void sub_19BEB0(Body *);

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

extern "C" void sub_1277B8(Action *a)
{
    Body *body = a->body;
    Body *current;
    a->f_18 = 0;
    aim(body, &body->f_598, 1);
    a->f_14 = mix(5.0f, 10.0f, random_unit());
    current = a->body;
    if (current) {
        *(float *)((char *)current + 0xE1C) = 5.0f;
        sub_19C148(current, 1);
        sub_19C178(current, 1);
        sub_19C338(current);
        sub_19BEB0(current);
    }
}
