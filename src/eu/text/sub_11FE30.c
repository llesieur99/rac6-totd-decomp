/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011FE30 (disc)
 * Extent   : 0x0011FE30 .. 0x00120028 (504 bytes, 126 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_11FAA0`, at 0x0011FAA0 (disc)
 * Callee   : `sub_109C0`, at 0x000109C0 (disc)
 * Callee   : `sub_12E40`, at 0x00012E40 (disc)
 * Callee   : `sub_11F6F0`, at 0x0011F6F0 (disc)
 * Callee   : `sub_11F00`, at 0x00011F00 (disc)
 * Callee   : `sub_11F728`, at 0x0011F728 (disc)
 * Callee   : `sub_199BF0`, at 0x00199BF0 (disc)
 * Callee   : `sub_19A238`, at 0x0019A238 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891A78, 0x00891A88, 0x00891A9C, 0x00891AA0, 0x00891AA4, 0x00891AA8, 0x00891AAC, 0x00891AB0, 0x00891AB4, 0x00891AB8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#define LOCAL __attribute__((visibility("hidden")))

typedef struct Entry Entry;
typedef struct Body Body;
typedef struct {
    char head[4];
    Entry *node;
    char pad8[12];
    int state;
    char pad18[24];
    float timer, limit;
    unsigned int clip;
    unsigned char started, turned;
} Action;

extern char g_10731DA0[];
extern unsigned int g_106755B0;
extern unsigned char sub_14000(void *, float *, float);
extern unsigned char sub_109C0(Entry *, unsigned int);
extern void sub_12E40(Entry *, unsigned int, float);
extern float sub_11F00(Entry *, unsigned int);
extern LOCAL void sub_11FAA0(Action *);
extern LOCAL void sub_11F6F0(Action *);
extern LOCAL Body *sub_11F728(Action *);
extern unsigned char sub_199BF0(Body *, unsigned int);
extern void sub_19A238(Body *, float);

static inline float random_unit(void)
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return (float)(g_106755B0 >> 7) * (1.0f / 16777216.0f);
}

void sub_11FE30(Action *a)
{
    switch (a->state) {
    case 0:
        if (sub_14000(g_10731DA0, &a->timer, 1.0f))
            sub_11FAA0(a);
        break;
    case 1: {
        float length;
        if (!a->started && (length = sub_11F00(a->node, a->clip), a->limit < length)) {
            float angle = random_unit() * 0.34906584f + 0.9599311f;
            float speed = angle * (float)a->clip == 0.0f ? -1.0f : 1.0f;
            unsigned int clip = a->clip;
            Body *body = sub_11F728(a);
            if (sub_199BF0(body, clip))
                a->turned = 1;
            else
                speed *= 1.5f;
            sub_19A238(body, speed);
            a->started = 1;
        }
        if (sub_109C0(a->node, a->clip)) {
            sub_12E40(a->node, a->clip, 0.05f);
            sub_11F6F0(a);
        }
        break;
    }
    }
}
