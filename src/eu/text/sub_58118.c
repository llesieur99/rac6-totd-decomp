/*
 * Target   : EU (BCES00052)
 * Address  : 0x00058118 (disc)
 * Extent   : 0x00058118 .. 0x00058188 (112 bytes, 28 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_57E20`, at 0x00057E20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A320 (disc)
 * Slot     : 0x0088A324 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct sub_58118_s0 {
    char pad_0[4];
    void *f_4;
};

extern float sub_12B60(void *);
extern void sub_57E20(unsigned long long) __attribute__((visibility("hidden")));

void sub_58118(struct sub_58118_s0 *self)
{
    float t = sub_12B60(self->f_4);
    if (t >= 19.0f && t <= 30.0f)
        sub_57E20((unsigned int)self);
}
