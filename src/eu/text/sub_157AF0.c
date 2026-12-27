/*
 * Target   : EU (BCES00052)
 * Address  : 0x00157AF0 (disc)
 * Extent   : 0x00157AF0 .. 0x00157B80 (144 bytes, 36 instructions)
 * Callee   : `sub_157AC8`, at 0x00157AC8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008928B4 (disc)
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
    char pad_14[4];
    int f_18;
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
    int f_34;
};

extern struct Clock g_10731D00[];
extern struct Config *sub_157AC8(struct Action *) __attribute__((visibility("hidden")));

static inline void change(Phase *p, unsigned int index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00->now;
}

void sub_157AF0(struct Action *p0)
{
    struct Config *r0 = sub_157AC8(p0);
    Phase *q = &p0->phase;
    p0->f_30 = r0->f_10;
    p0->f_20 = r0->f_0;
    p0->f_34 = r0->f_18;
    _Bool none = !p0->f_34;
    change(q, none);
}
