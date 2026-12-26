/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013F278 (disc)
 * Extent   : 0x0013F278 .. 0x0013F3B8 (320 bytes, 80 instructions)
 * Callee   : `sub_1B0570`, at 0x001B0570 (disc)
 * Callee   : `sub_111F0`, at 0x000111F0 (disc)
 * Callee   : `sub_1B03D0`, at 0x001B03D0 (disc)
 * Callee   : `sub_1B2358`, at 0x001B2358 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008923A4, 0x008923A8, 0x008923AC, 0x008923B0, 0x008923B4, 0x008923B8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct Unit Unit;

typedef struct {
    char pad_0[0x10];
    Unit *unit;
    char pad_14[0x14];
    _Bool started;
} Action;

extern unsigned int g_106755B0;
extern struct Settings {
    char pad_0[0x430];
    float volume;
} g_101B9EE8;
extern void sub_1B0570(Unit *);
extern float sub_111F0(Action *);
extern void sub_1B03D0(Unit *, int *);
extern void sub_1B2358(Unit *, float, float, int);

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

void sub_13F278(Action *a)
{
    Unit *u = a->unit;
    if (u)
        sub_1B0570(u);
    if (!a->started && sub_111F0(a) > 0.0f) {
        if (u) {
            int id = 0;
            float t = random_unit();
            sub_1B03D0(u, &id);
            sub_1B2358(u, mix(13.0f, 10.0f, t), g_101B9EE8.volume, id);
        }
        a->started = 1;
    }
}
