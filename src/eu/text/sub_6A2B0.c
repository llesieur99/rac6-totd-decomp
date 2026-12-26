/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_6A2B0
 * Address  : 0x0006A2B0 (disc)
 * Extent   : 0x0006A2B0 .. 0x0006A368 (184 bytes, 46 instructions)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Zeroes the two boxes of eight words of the record sub_10620 returns.
 * -frename-registers: without it 34 of 46 words differ (registers).
 */

struct Words {
    unsigned int w[8];
};

struct Record {
    char pad_00[0x14];
    struct Words f_14;
    struct Words f_34;
};

extern struct Record *sub_10620(void *);

void sub_6A2B0(void *p0)
{
    struct Record *r = sub_10620(p0);
    union {
        vector float v[2];
        struct Words w;
    } zero;
    zero.v[0] = zero.v[1] = (vector float){0.0f, 0.0f, 0.0f, 0.0f};
    r->f_14 = zero.w;
    r->f_34 = zero.w;
}
