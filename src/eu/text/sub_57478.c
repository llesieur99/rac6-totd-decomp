/*
 * Target   : EU (BCES00052)
 * Address  : 0x00057478 (disc)
 * Extent   : 0x00057478 .. 0x000574B4 (60 bytes, 15 instructions)
 * Callee   : `sub_57440`, at 0x00057440 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct sub_57478_s0 {
    char pad_0[0x14];
    void *f_14;
};

extern void sub_13960(void *);
extern void sub_57440(unsigned long long) __attribute__((visibility("hidden")));

void sub_57478(struct sub_57478_s0 *p0)
{
    sub_57440((unsigned int)p0);
    sub_13960(p0->f_14);
}
