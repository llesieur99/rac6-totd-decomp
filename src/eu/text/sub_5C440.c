/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005C440 (disc)
 * Extent   : 0x0005C440 .. 0x0005C4C0 (128 bytes, 32 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot    : 0x0088A4A0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct sub_5C440_state {
    int active;
    float time;
    unsigned char first;
};

struct Owner { char pad[20]; void *obj; };
struct sub_5C440_s0 {
    char pad[16]; struct Owner *owner;
    struct sub_5C440_state state;
};

struct sub_5C440_tuning {
    char pad_0[0xB4];
    float f_b4;
};

extern struct sub_5C440_tuning g_10731D00[];
extern _Bool sub_11330(void *);

void sub_5C440(struct sub_5C440_s0 *p0)
{
    struct sub_5C440_state *state = &p0->state;
    if (!state->active) {
        if (sub_11330(p0->owner->obj)) {
            state->active = 1;
            state->first = 1;
            state->time = g_10731D00->f_b4;
        }
    }
}
