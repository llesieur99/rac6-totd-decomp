/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013AC48 (disc)
 * Extent   : 0x0013AC48 .. 0x0013AEC8 (640 bytes, 160 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089222C, 0x00892238, 0x0089223C, 0x00892240, 0x00892244, 0x00892248, 0x0089224C, 0x00892250, 0x00892254, 0x00892258, 0x0089225C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct sub_13AC48_phase {
    unsigned int index;
    float start;
    unsigned char fresh;
};
struct sub_13AC48_clock {
    char pad_0[0xB4];
    float now;
};
struct sub_13AC48_model {
    char pad_0[0x40];
    char *clips;
};
struct sub_13AC48_entry {
    char pad_0[0x54];
    struct sub_13AC48_model *model;
};
struct sub_13AC48_unit {
    char pad_0[0x14];
    struct sub_13AC48_entry *entry;
};
struct sub_13AC48_s0 {
    char pad_0[0x10];
    struct sub_13AC48_unit *unit;
    char pad_14[0x70 - 0x14];
    struct sub_13AC48_phase phase;
    float timer;
};

extern unsigned int g_106755B0;
extern struct sub_13AC48_clock g_10731D00;
extern char g_10731DA0[];
extern void sub_11230(struct sub_13AC48_entry *, char *, float, float, float);
extern unsigned char sub_14000(char *, float *, float);

static inline float rand_range(float lo, float hi)
{
    unsigned int next = g_106755B0 * 0x343FD + 0x269EC3;
    g_106755B0 = next >> 1;
    return (float)(next >> 8) * 5.9604645e-08f * (hi - lo) + lo;
}

void sub_13AC48(struct sub_13AC48_s0 *p0)
{
    struct sub_13AC48_phase *ph = &p0->phase;
    unsigned char fresh = ph->fresh;
    ph->fresh = 0;
    if (fresh) {
        if (rand_range(0.0f, 1.0f) < 0.7f) {
            struct sub_13AC48_entry *e = p0->unit->entry;
            sub_11230(e, e->model->clips + 0x20, 0.0f, 1.0f, 0.1f);
        } else {
            struct sub_13AC48_entry *e = p0->unit->entry;
            sub_11230(e, e->model->clips + 0x40, 0.0f, 1.0f, 0.1f);
        }
        p0->timer = rand_range(0.4f, 0.5f);
    }
    if (sub_14000(g_10731DA0, &p0->timer, 1.0f)) {
        if (rand_range(0.0f, 1.0f) < 0.2f) {
            ph->index = 1;
            ph->fresh = 1;
            ph->start = g_10731D00.now;
        } else {
            ph->index = 0;
            ph->fresh = 1;
            ph->start = g_10731D00.now;
        }
    }
}
