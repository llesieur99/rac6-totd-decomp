/*
 * Target   : EU (BCES00052)
 * Address  : 0x001095C0 (disc)
 * Extent   : 0x001095C0 .. 0x00109630 (112 bytes, 28 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_109338`, at 0x00109338 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891354, 0x00891358 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

struct sub_1095C0_s0 {
    char pad_0[4];
    void *f_4;
};

extern float sub_12B60(void *);
extern void sub_109338(unsigned long long) __attribute__((visibility("hidden")));

void sub_1095C0(struct sub_1095C0_s0 *self)
{
    float t = sub_12B60(self->f_4);
    if (t >= 12.0f && t <= 15.0f)
        sub_109338((unsigned int)self);
}
