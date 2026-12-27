/*
 * Target   : EU (BCES00052)
 * Address  : 0x00157238 (disc)
 * Extent   : 0x00157238 .. 0x00157354 (284 bytes, 71 instructions)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892890, 0x00892894 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

typedef struct {
    char pad[92];
    float f5c;
    char pad60[32];
    unsigned int flags;
} Motion;
typedef struct { unsigned int state; float start; unsigned char fresh; } Step;
typedef struct {
    char pad0[16];
    Body *body;
    Step step;
} Action;

extern int sub_12860(void *);
extern struct { char pad[180]; float now; } g_10731D00;

void sub_157238(Action *a)
{
    Body *body = a->body;
    aim(body, &body->f_580, 0);
    if (sub_12860((char *)a->body + 84) != -1) {
        Motion *m = (Motion *)((char *)a->body + 552);
        m->f5c = 5.0f;
        m->flags |= 8;
    }
    Step *p = &a->step;
    p->state = 0;
    p->fresh = 1;
    p->start = g_10731D00.now;
}
