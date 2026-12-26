/*
 * Target   : EU (BCES00052)
 * Address  : 0x00139220 (disc)
 * Extent   : 0x00139220 .. 0x0013932C (268 bytes, 67 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089219C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

struct BodyTableExt {
    char pad_0[0x8C];
    void (*f_8c)(Body *);
};

struct Phase139220 {
    unsigned int index;
    float start;
    unsigned char fresh;
};

struct Clock139220 {
    char pad[0xB4];
    float now;
};

extern struct Clock139220 g_10731D00;

struct sub_139220_s0 {
    char pad_0[0x10];
    Body *body;
    char pad_14[4];
    unsigned char f_18;
    char pad_19[0x24 - 0x19];
    struct Phase139220 phase;
};

void sub_139220(struct sub_139220_s0 *p0)
{
    Body *body = p0->body;
    aim(body, &body->f_598, 1);
    {
        struct Phase139220 *ph = &p0->phase;
        ph->fresh = 1;
        ph->index = 0;
        ph->start = g_10731D00.now;
    }
    p0->f_18 = 0;
    ((struct BodyTableExt *)p0->body->table)->f_8c(p0->body);
}
