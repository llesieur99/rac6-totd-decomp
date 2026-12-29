/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Includes the assembler alignment nop at 0x0014F864.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_14F598`
 * Address  : 0x0014F598 (disc)
 * Extent   : 0x0014F598 .. 0x0014F838 (672 bytes, 168 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008926A4, 0x008926BC, 0x008926C4, 0x008926CC, 0x008926D8,
 *            0x008926DC, 0x008926E0, 0x008926E8, 0x008926EC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_14F598.cpp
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

#include "actor.h"

typedef struct {
    char pad[4];
    Entry *node;
    char gap[24];
    struct Motion {
        char pad[114];
        bool flip;
        char tail[13];
    } motion;
    Phase phase;
    unsigned id;
    unsigned short next;
    unsigned short resume;
    char gap2[4];
    float delay, time, value;
    char gap3[12];
    Vec point;
} Action;

extern char g_10731DA0[];
extern "C" unsigned char sub_11330(Entry *);
extern "C" unsigned char sub_14000(void *, float *, float);
extern "C" unsigned char sub_CFB48(void *);

static inline float random01(void)
{
    unsigned n = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = n >> 1;
    return (n >> 8) * 0x1p-24f;
}

static inline void toggle(Action::Motion *m)
{
    m->flip = !m->flip;
}

extern "C" void sub_14F598(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 1: {
        bool expired = a->value != -1 && sub_14000(g_10731DA0, &a->value, 1);
        if (expired)
            change(p, 5);
        else if (a->next && sub_14000(g_10731DA0, &a->time, 1))
            change(p, a->next);
        break;
    }
    case 3: {
        Vec *v = &a->point, *b = &a->node->pos;
        float x = v->x - b->x, y = v->y - b->y, z = v->z - b->z;
        if (__builtin_sqrt((double)(x*x + y*y + z*z)) < .1f) {
            change(p, 1);
            a->next = 0;
        }
        break;
    }
    case 4: {
        Action::Motion *m = &a->motion;
        if (sub_CFB48(m)) {
            a->value = random01() > .5f ? a->delay * .5f : -1;
            toggle(m);
            a->next = 4;
            change(p, 1);
        }
        break;
    }
    case 5:
        if (sub_11330(a->node)) {
            a->value = -1;
            change(p, 1);
        }
        break;
    case 6:
        if (sub_11330(a->node))
            change(p, a->resume);
        break;
    }
}
