/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_55D98`
 * Address  : 0x00055D98 (disc)
 * Extent   : 0x00055D98 .. 0x00055E00 (104 bytes, 26 instructions)
 * Callee   : `sub_55900`, at 0x00055900 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A174, 0x0088A1BC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 *
 * Plays each of two cues once as the clock at 0x754 passes 0 and 0.5.
 * Names are provisional.
 */

struct Object {
    char pad_0[0x754];
    float clock;
    char pad_758[4];
    unsigned int flags;
};

extern void sub_55900(struct Object *, int) __attribute__((visibility("hidden")));

void sub_55D98(struct Object *p)
{
    if (p->clock > 0.0f && !(p->flags & 2)) {
        p->flags |= 2;
        sub_55900(p, 2);
    } else if (p->clock > 0.5f && !(p->flags & 4)) {
        p->flags |= 4;
        sub_55900(p, 3);
    }
}
