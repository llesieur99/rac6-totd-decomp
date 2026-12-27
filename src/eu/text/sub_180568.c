/*
 * Target   : EU (BCES00052)
 * Address  : 0x00180568 (disc)
 * Extent   : 0x00180568 .. 0x001805BC (84 bytes, 21 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_BF200`, at 0x000BF200 (disc)
 * Callee   : `sub_180320`, at 0x00180320 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893388, 0x008933A8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Clock;

struct Actor {
    char pad0[0x64c];
    float timer;
};

extern struct Clock g_10731DA0;
extern _Bool sub_14000(struct Clock *, float *, float);
extern void sub_BF200(struct Actor *);
extern void sub_180320(struct Actor *) __attribute__((visibility("hidden")));

void sub_180568(struct Actor *actor)
{
    sub_14000(&g_10731DA0, &actor->timer, 1.0f);
    sub_BF200(actor);
    sub_180320(actor);
}
