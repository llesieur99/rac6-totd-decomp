/*
 * Target   : EU (BCES00052)
 * Address  : 0x00167030 (disc)
 * Extent   : 0x00167030 .. 0x00167278 (584 bytes, 146 instructions)
 * Includes section alignment nop at 0x167274.
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_119A0`, at 0x000119A0 (disc)
 * Callee   : `sub_CC9E0`, at 0x000CC9E0 (disc)
 * Callee   : `sub_166C80`, at 0x00166C80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892BF0 (disc)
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

typedef struct { char gap[4]; Body *body; char pad[8]; char *unit; char pad14[4]; char first[104]; float range, margin; } Actor;
extern void sub_166C80(Actor *, int) LOCAL;
extern int sub_119A0(Body *);
extern void sub_CC9E0(void *);
void sub_167030(Actor *a)
{
    Vec at = sub_13310((unsigned)(a->unit + 600));
    Vec turn, d = vec_sub(&at, &a->body->position);
    turn = make_vec(0,1,0,0);
    d = sub_11AC0(&d, &turn);
    float distance = ppu_sqrt(d.x*d.x + d.y*d.y + d.z*d.z);
    int state = sub_119A0(a->body);
    if (state == 2) {
        if (a->range + a->margin < distance)
            sub_166C80(a, 4);
    } else if (state == 4 && a->range > distance)
        sub_166C80(a, 2);
    sub_CC9E0(a->first);
}
