/*
 * Target   : EU (BCES00052)
 * Address  : 0x00133790 (disc)
 * Extent   : 0x00133790 .. 0x00133808 (120 bytes, 30 instructions)
 * Callee   : `sub_133768`, at 0x00133768 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892014 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    unsigned int index;
    float start;
    unsigned char fresh;
} Phase;

struct Config {
    Vec4 f_0;
    unsigned int f_10;
};

struct Clock {
    char pad_0[0xb4];
    float now;
};

struct Action {
    char pad_0[0x14];
    Phase phase;
    Vec4 f_20;
    unsigned int f_30;
};

extern struct Clock g_10731D00[];
extern struct Config *sub_133768(struct Action *) __attribute__((visibility("hidden")));

void sub_133790(struct Action *p0)
{
    struct Config *r0 = sub_133768(p0);
    Phase *q = &p0->phase;
    p0->f_30 = r0->f_10;
    p0->f_20 = r0->f_0;
    q->index = 0;
    q->fresh = 1;
    q->start = g_10731D00->now;
}
