/*
 * Target   : EU (BCES00052)
 * Address  : 0x00058678 (disc)
 * Extent   : 0x00058678 .. 0x000587F8 (384 bytes, 96 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A35C, 0x0088A360, 0x0088A364, 0x0088A368, 0x0088A36C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Clock {
    char pad_0[0xb4];
    float f_b4;
};

struct Timer {
    unsigned int state;
    float time;
    unsigned char flag;
};

struct Inner {
    char pad_0[0x14];
    void *f_14;
};

struct Object {
    char pad_0[4];
    void *f_4;
    char pad_8[8];
    struct Inner *f_10;
    struct Timer timer;
    char pad_20[0x68];
    float delay;
    char pad_8c[6];
    unsigned char f_92;
};

extern struct Clock g_10731D00;
extern char g_10731DA0[];

extern unsigned char sub_11330(void *);
extern float sub_12B60(void *);
extern unsigned char sub_14000(char *, float *, float);

static inline void change(struct Timer *t, int state)
{
    t->state = state;
    t->flag = 1;
    t->time = g_10731D00.f_b4;
}

void sub_58678(struct Object *p0)
{
    struct Timer *t = &p0->timer;

    switch (t->state) {
    case 0:
        if (sub_11330(p0->f_10->f_14))
            change(t, 6);
        break;
    case 1:
        if (sub_11330(p0->f_10->f_14))
            change(t, 2);
        break;
    case 2:
        if (sub_14000(g_10731DA0, &p0->delay, 1.0f))
            change(t, 3);
        break;
    case 3:
        if (sub_12B60(p0->f_4) >= 26.0f)
            change(t, 4);
        break;
    case 4:
        if (sub_11330(p0->f_10->f_14))
            change(t, p0->f_92 > 2 ? 5 : 4);
        break;
    case 5:
        if (sub_11330(p0->f_10->f_14))
            change(t, 6);
        break;
    }
}
