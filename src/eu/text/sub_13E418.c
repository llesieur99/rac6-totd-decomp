/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013E418 (disc)
 * Extent   : 0x0013E418 .. 0x0013E454 (60 bytes, 15 instructions)
 * Callee   : `sub_13E080`, at 0x0013E080 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct sub_13E418_s0 {
    char pad_0[4];
    void *f_4;
};

extern void sub_13960(void *);
extern void sub_13E080(unsigned long long) __attribute__((visibility("hidden")));

void sub_13E418(struct sub_13E418_s0 *p0)
{
    sub_13E080((unsigned int)p0);
    sub_13960(p0->f_4);
}
