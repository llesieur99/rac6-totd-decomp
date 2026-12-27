/*
 * Target   : EU (BCES00052)
 * Address  : 0x00160D10 (disc)
 * Extent   : 0x00160D10 .. 0x00160DE0 (208 bytes, 52 instructions)
 * Callee   : `sub_CFA78`, at 0x000CFA78 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */
struct sub_160D10_s0;
struct sub_160D10_s1;
struct sub_160D10_s2;
struct sub_160D10_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_160D10_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_160D10_s2 {
    char pad_0[0x4];
    char *f_4;
    char pad_8[0x98];
    unsigned int f_a0;
};

extern unsigned char sub_CFA78(char *, double);

int sub_160D10(struct sub_160D10_s2 *p0, double f0)
{
    unsigned char z = 0;
    struct sub_160D10_s1 *q0 = (struct sub_160D10_s1 *)((char *)p0 + 0xC0);
    switch (p0->f_a0) {
    case 3: {
        char *v0 = p0->f_4;
        struct sub_160D10_s0 *q2 = (struct sub_160D10_s0 *)(v0 + 0x30);
        z =
            (f0 > __builtin_sqrt((((q0->f_8 - q2->f_8) * (q0->f_8 - q2->f_8))
                    + (((q0->f_0 - q2->f_0) * (q0->f_0 - q2->f_0))
                            + ((q0->f_4 - q2->f_4) * (q0->f_4 - q2->f_4))))));
        break;
    }
    case 4: {
        char *q1 = (char *)p0 + 0x20;
        unsigned char r0 = sub_CFA78(q1, f0);
        z = (unsigned char)r0;
        break;
    }
    }
    return z;
}
