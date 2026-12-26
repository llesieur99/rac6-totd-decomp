/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005B038 (disc)
 * Extent   : 0x0005B038 .. 0x0005B0A4 (108 bytes, 27 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot    : 0x0088A41C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct sub_5B038_state {
    int active;
    float time;
    unsigned char first;
};

struct Owner { char pad[20]; void *obj; };
struct sub_5B038_s0 {
    char pad[16]; struct Owner *owner;
    struct sub_5B038_state state;
};

struct sub_5B038_tuning {
    char pad_0[0xB4];
    float f_b4;
};

extern struct sub_5B038_tuning g_10731D00[];
extern _Bool sub_11330(void *);

void sub_5B038(struct sub_5B038_s0 *p0)
{
    struct sub_5B038_state *state = &p0->state;
    switch (state->active) {
    case 0:
        if (sub_11330(p0->owner->obj)) {
            state->active = 1;
            state->first = 1;
            state->time = g_10731D00->f_b4;
        }
    }
}
