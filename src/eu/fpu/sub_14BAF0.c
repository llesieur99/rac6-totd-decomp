/*
 * Target   : EU (BCES00052)
 * Address  : 0x0014BAF0 (disc)
 * Extent   : 0x0014BAF0 .. 0x0014BD48 (600 bytes, 150 instructions)
 * Callee   : `sub_119A0`, at 0x000119A0 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_14B668`, at 0x0014B668 (disc)
 * Callee   : `sub_CF710`, at 0x000CF710 (disc)
 * Callee   : `sub_D0480`, at 0x000D0480 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008925F4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/move.h"
static inline Vec make_vec(float x, float y, float z, float w)
{
    Vec v = { x, y, z, w };
    return v;
}


extern Vec sub_13310(unsigned long long);
extern Vec sub_11AC0(const Vec *, const Vec *);

typedef struct { char gap[4]; Body *body; char pad[8]; char *unit; char pad14[12]; char first[128], second[128]; int phase; char gap124[44]; float range, margin; } Actor;
extern int sub_119A0(Body *);
extern void sub_D0480(void *);
extern void sub_14B668(Actor *, int) LOCAL;

extern void sub_CF710(void *);
void sub_14BAF0(Actor *a)
{
    switch (a->phase) {
    case 1: {
        Vec at = sub_13310((unsigned)(a->unit + 600));
        Vec turn, d = vec_sub(&at, &a->body->position);
        turn = make_vec(0,1,0,0);
        d = sub_11AC0(&d, &turn);
        float distance = ppu_sqrt(d.x*d.x + d.y*d.y + d.z*d.z);
        int state = sub_119A0(a->body);
        if (state == 2) {
            if (a->range + a->margin < distance)
                sub_14B668(a, 4);
        } else if (state == 4 && a->range > distance)
            sub_14B668(a, 2);
        sub_D0480(a->first);
    break;
    }
    case 2:
        sub_CF710(a->second);
    }
}
