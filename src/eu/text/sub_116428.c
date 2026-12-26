/*
 * Target   : EU (BCES00052)
 * Address  : 0x00116428 (disc)
 * Extent   : 0x00116428 .. 0x00116464 (60 bytes, 15 instructions)
 * Callee   : `sub_1161D0`, at 0x001161D0 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct sub_116428_s0 {
    char pad_0[4];
    void *f_4;
};

extern void sub_13960(void *);
extern void sub_1161D0(unsigned long long) __attribute__((visibility("hidden")));

void sub_116428(struct sub_116428_s0 *p0)
{
    sub_1161D0((unsigned int)p0);
    sub_13960(p0->f_4);
}
