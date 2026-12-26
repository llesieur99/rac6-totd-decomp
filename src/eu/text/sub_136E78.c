/*
 * Target   : EU (BCES00052)
 * Address  : 0x00136E78 (disc)
 * Extent   : 0x00136E78 .. 0x00136F60 (232 bytes, 58 instructions)
 * Callee   : `sub_136E50`, at 0x00136E50 (disc)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892110 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

typedef unsigned int Word;
typedef struct { Word index; float start; unsigned char fresh; } Phase;
typedef struct {
    char pad_0[0x68];
    Word f_68;
} Node;
typedef struct {
    char pad_0[0x10];
    Word f_10;
    char pad_14[4];
    Word f_18;
    char pad_1c[0x2C - 0x1C];
    Point f_2c;
} Params;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Body *body;
    char pad_14[0xA0 - 0x14];
    Phase phase;
    Word f_ac;
    Word f_b0;
} Owner;

extern struct { char pad[0xB4]; float now; } g_10731D00;
extern Params *sub_136E50(unsigned long long) __attribute__((visibility("hidden")));
extern int sub_12860(void *);

static inline void change(Phase *p, Word index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

void sub_136E78(Owner *o)
{
    Params *p = sub_136E50((Word)o);
    o->f_ac = p->f_18;
    o->f_b0 = p->f_10;
    Point *to = &o->body->target->a;
    float x = p->f_2c.x, y = p->f_2c.y, z = p->f_2c.z;
    to->x = x;
    to->y = y;
    to->z = z;
    if (sub_12860((char *)o->body + 0x54) == -1) {
        o->node->f_68 |= 0x04000000u;
        change(&o->phase, 1);
    } else {
        change(&o->phase, 0);
    }
}
