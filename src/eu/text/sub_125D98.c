/*
 * Target   : EU (BCES00052)
 * Address  : 0x00125D98 (disc)
 * Extent   : 0x00125D98 .. 0x00125E18 (128 bytes, 32 instructions)
 * Callee   : `sub_12060`, at 0x00012060 (disc)
 * Callee   : `sub_19CF18`, at 0x0019CF18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891C80, 0x00891C84 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct sub_125D98_s0 {
    char pad_0[16];
    void *f_10;
    char pad_14[4];
    float f_18;
};

extern void sub_12060(unsigned long long);
extern void sub_19CF18(unsigned long long);

void sub_125D98(struct sub_125D98_s0 *self)
{
    sub_12060((unsigned int)self);
    if (self->f_18 <= 0.0f) {
        if (self->f_10)
            sub_19CF18((unsigned int)self->f_10);
        self->f_18 = 0.6f;
    }
}
