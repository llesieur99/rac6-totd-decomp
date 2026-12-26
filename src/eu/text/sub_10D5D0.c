/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_10D5D0`
 * Address  : 0x0010D5D0 (disc)
 * Extent   : 0x0010D5D0 .. 0x0010D638 (104 bytes, 26 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008914C4 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
struct sub_10D5D0_state {
    int active;
    float time;
    unsigned char first;
};

struct sub_10D5D0_s0 {
    char pad_0[4];
    void *f_4;
    char pad_8[0x14 - 8];
    struct sub_10D5D0_state state;
};

struct sub_10D5D0_tuning {
    char pad_0[0xB4];
    float f_b4;
};

extern struct sub_10D5D0_tuning g_10731D00[];
extern _Bool sub_11330(void *);

void sub_10D5D0(struct sub_10D5D0_s0 *p0)
{
    struct sub_10D5D0_state *state = &p0->state;
    switch (state->active) {
    case 0:
        if (sub_11330(p0->f_4)) {
            state->active = 1;
            state->first = 1;
            state->time = g_10731D00->f_b4;
        }
    }
}
