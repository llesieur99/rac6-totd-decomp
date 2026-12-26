/*
 * Target   : EU (BCES00052)
 * Address  : 0x00134D70 (disc)
 * Extent   : 0x00134D70 .. 0x00134EF8 (392 bytes, 98 instructions)
 * Callee   : `sub_133E90`, at 0x00133E90 (disc)
 * Callee   : `sub_1347F8`, at 0x001347F8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089205C, 0x00892060 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

typedef struct { unsigned int state; float start; unsigned char changed; } Timer;
typedef struct { unsigned int words[3]; } Info12 __attribute__((aligned(8)));

struct Params {
    Info12 f_0;
    char pad_c[4];
    unsigned short min_val;
    unsigned short max_val;
    unsigned int f_14;
    float f_18;
    float f_1c;
    char pad_20[0x10];
    unsigned int f_30;
    char pad_34[4];
    unsigned int f_38;
};

struct sub_134D70_s0 {
    char pad_0[0x10];
    Body *body;
    Timer timer;
    Info12 f_20;
    char pad_2c[0x14];
    unsigned int f_40;
    float f_44;
    char pad_48[4];
    float f_4c;
    unsigned short f_50;
    char pad_52[2];
    unsigned int f_54;
    char pad_58[4];
    unsigned int f_5c;
};

extern struct { char pad[180]; float time; } g_10731D00;
extern unsigned int g_106755B0;
extern struct Params *sub_133E90(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_1347F8(unsigned long long) __attribute__((visibility("hidden")));

static inline unsigned int next_random(void)
{
    unsigned int next = (g_106755B0 * 214013u + 2531011u) >> 1;
    g_106755B0 = next;
    return next;
}

void sub_134D70(struct sub_134D70_s0 *p0)
{
    Body *body = p0->body;
    aim(body, &body->f_598, 1);
    struct Params *p = sub_133E90((unsigned int)p0);
    __builtin_memcpy(&p0->f_20, &p->f_0, 12);
    unsigned int hi = p->max_val + 1;
    unsigned int lo = p->min_val;
    p0->f_50 = (unsigned short)(next_random() % (hi - lo) + lo);
    p0->f_40 = p->f_14;
    p0->f_44 = p->f_18;
    p0->f_4c = p->f_1c;
    p0->f_54 = p->f_30;
    p0->f_5c = p->f_38;
    sub_1347F8((unsigned int)p0);
    Timer *t = &p0->timer;
    t->changed = 1;
    t->state = 0;
    t->start = g_10731D00.time;
}
