/*
 * Target   : EU (BCES00052)
 * Address  : 0x00139950 (disc)
 * Extent   : 0x00139950 .. 0x001399A0 (80 bytes, 20 instructions)
 * Callee   : `sub_139390`, at 0x00139390 (disc)
 * Callee   : `sub_1395D0`, at 0x001395D0 (disc)
 * Callee   : `sub_139738`, at 0x00139738 (disc)
 * Callee   : `sub_139878`, at 0x00139878 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

struct sub_139950_s0 {
    char pad_0[0x24];
    unsigned int phase;
};

extern void sub_139390(struct sub_139950_s0 *) __attribute__((visibility("hidden")));
extern void sub_1395D0(struct sub_139950_s0 *) __attribute__((visibility("hidden")));
extern void sub_139738(struct sub_139950_s0 *) __attribute__((visibility("hidden")));
extern void sub_139878(struct sub_139950_s0 *) __attribute__((visibility("hidden")));

void sub_139950(struct sub_139950_s0 *p0)
{
    switch (p0->phase) {
    case 0:
        sub_1395D0(p0);
        break;
    case 1:
        sub_139878(p0);
        break;
    case 2:
        sub_139738(p0);
        break;
    case 3:
        sub_139390(p0);
        break;
    }
}
