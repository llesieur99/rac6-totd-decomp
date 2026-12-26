/*
 * Target   : EU (BCES00052)
 * Address  : 0x001126B0 (disc)
 * Extent   : 0x001126B0 .. 0x001127F0 (320 bytes, 80 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_CC9E0`, at 0x000CC9E0 (disc)
 * Callee   : `sub_191120`, at 0x00191120 (disc)
 * Callee   : `sub_192618`, at 0x00192618 (disc)
 * Callee   : `sub_18F7A0`, at 0x0018F7A0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891680, 0x00891684, 0x00891688 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"
typedef struct {
    char pad[40];
    unsigned long long handle;
    int index;
    float x, y, z, value;
} Control;
typedef struct { char gap[16]; Body *body; int field; Control control; int state; float timer; } Action;
extern char g_10731DA0[];
extern unsigned char sub_14000(void *, float *, float);
extern void sub_CC9E0(Control *);
extern void sub_191120(Body *);
extern void sub_192618(Body *, int);
extern float sub_18F7A0(Body *);

void sub_1126B0(Action *a)
{
    sub_14000(g_10731DA0, &a->timer, 1.f);
    sub_CC9E0(&a->control);
    switch (a->state) {
    case 0:
        if (a->timer <= 0.f) {
            Body *u = a->body;
            a->state = 1;
            sub_191120(u);
            sub_192618(u, 1);
            a->timer = 5.f;
        }
        break;
    case 1:
        if (a->timer <= 0.f) {
            Body *u = a->body;
            a->state = 2;
            a->timer = sub_18F7A0(u);
            sub_192618(u, 0);
        }
        break;
    case 2:
        if (a->timer <= 0.f) a->state = 3;
    }
}
