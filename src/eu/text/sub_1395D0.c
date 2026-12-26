/*
 * Target   : EU (BCES00052)
 * Address  : 0x001395D0 (disc)
 * Extent   : 0x001395D0 .. 0x00139738 (360 bytes, 90 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089219C, 0x008921AC, 0x008921B0, 0x008921B4, 0x008921B8, 0x008921BC, 0x008921C0, 0x008921C4, 0x008921C8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct sub_1395D0_phase {
    unsigned int index;
    float start;
    unsigned char fresh;
};
struct sub_1395D0_rng {
    unsigned int f_0;
};
struct sub_1395D0_clock {
    char pad_0[0xB4];
    float now;
};
struct sub_1395D0_model {
    char pad_0[0x40];
    char *clips;
};
struct sub_1395D0_entry {
    char pad_0[0x54];
    struct sub_1395D0_model *model;
};
struct sub_1395D0_unit {
    char pad_0[0x14];
    struct sub_1395D0_entry *entry;
};
struct sub_1395D0_s0 {
    char pad_0[0x10];
    struct sub_1395D0_unit *unit;
    char pad_14[0x24 - 0x14];
    struct sub_1395D0_phase phase;
    float f_30;
    unsigned char f_34;
};

extern struct sub_1395D0_rng g_106755B0[];
extern struct sub_1395D0_clock g_10731D00[];
extern char g_10731DA0[];
extern void sub_11230(struct sub_1395D0_entry *, char *, float, float, float);
extern unsigned char sub_14000(char *, float *, float);

void sub_1395D0(struct sub_1395D0_s0 *p0)
{
    struct sub_1395D0_phase *q0 = &p0->phase;
    float *q1 = &p0->f_30;
    unsigned char v0 = q0->fresh;
    q0->fresh = 0;
    if (v0 != 0) {
        struct sub_1395D0_entry *v2 = p0->unit->entry;
        sub_11230(v2, v2->model->clips + 0x80, 0.0f, 1.0f, 0.1f);
        p0->f_30 = 0.25f;
    } else {
        if (sub_14000(g_10731DA0, q1, 1.0f)) {
            unsigned int v5 = g_106755B0->f_0;
            unsigned int next = (v5 * 0x343FD) + 0x269EC3;
            g_106755B0->f_0 = next >> 1;
            if (!p0->f_34 && ((float)(next >> 8) * 5.9604645e-08f + 0.0f) < 0.45f) {
                q0->index = 1;
                q0->fresh = 1;
                q0->start = g_10731D00->now;
            } else {
                q0->index = 2;
                q0->fresh = 1;
                q0->start = g_10731D00->now;
            }
        }
    }
}
