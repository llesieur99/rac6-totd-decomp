/*
 * Target   : EU (BCES00052)
 * Address  : 0x00108AD8 (disc)
 * Extent   : 0x00108AD8 .. 0x00108B60 (136 bytes, 34 instructions)
 * Callee   : `sub_108AB0`, at 0x00108AB0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089131C (disc)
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
    unsigned int f_14;
    unsigned int f_18;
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
    unsigned int f_34;
    unsigned int f_38;
};

extern struct Clock g_10731D00[];
extern struct Config *sub_108AB0(struct Action *) __attribute__((visibility("hidden")));

void sub_108AD8(struct Action *p0)
{
    struct Config *r0 = sub_108AB0(p0);
    Phase *q = &p0->phase;
    p0->f_30 = r0->f_10;
    p0->f_34 = r0->f_14;
    p0->f_20 = r0->f_0;
    p0->f_38 = r0->f_18;
    q->index = 0;
    q->fresh = 1;
    q->start = g_10731D00->now;
}
