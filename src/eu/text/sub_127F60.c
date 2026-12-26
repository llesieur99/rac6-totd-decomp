/*
 * Target   : EU (BCES00052)
 * Address  : 0x00127F60 (disc)
 * Extent   : 0x00127F60 .. 0x00127FF8 (152 bytes, 38 instructions)
 * The retail extent includes the alignment nop at 0x00127FF4.
 * Callee   : `sub_127E88`, at 0x00127E88 (disc)
 * Callee   : `sub_1276E0`, at 0x001276E0 (disc)
 * Callee   : `sub_1275A0`, at 0x001275A0 (disc)
 * Callee   : `sub_127D20`, at 0x00127D20 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct sub_127F60_s0 {
    char pad_0[0x10];
    void *unit;
};

extern _Bool sub_127E88(unsigned long long) __attribute__((visibility("hidden")));
extern _Bool sub_1276E0(unsigned long long) __attribute__((visibility("hidden")));
extern _Bool sub_1275A0(unsigned long long) __attribute__((visibility("hidden")));
extern _Bool sub_127D20(unsigned long long) __attribute__((visibility("hidden")));

int sub_127F60(struct sub_127F60_s0 *p0)
{
    int done = 0;
    if (p0->unit != 0) {
        if (sub_127E88((unsigned int)p0))
            done = 1;
        else if (sub_1276E0((unsigned int)p0))
            done = 1;
        else if (sub_1275A0((unsigned int)p0))
            done = 1;
        else
            done = sub_127D20((unsigned int)p0);
    }
    return done;
}
