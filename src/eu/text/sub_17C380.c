/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017C380 (disc)
 * Extent   : 0x0017C380 .. 0x0017C428 (168 bytes, 42 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_17BFD8`, at 0x0017BFD8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893118, 0x008931D8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Names and layouts are provisional.
 */
typedef struct {
    char pad0[0x14];
    void *moby;
    char pad18[0xa58];
    unsigned int flags;
} Object;

extern float sub_12B60(void *);
extern void sub_17BFD8(Object *) __attribute__((visibility("hidden")));

void sub_17C380(Object *self)
{
    float level = sub_12B60(self->moby);
    if (level < 1.0f) {
        self->flags &= ~1u;
    } else if (level > 15.0f && !(self->flags & 1)) {
        sub_17BFD8(self);
        self->flags |= 1;
    }
}
