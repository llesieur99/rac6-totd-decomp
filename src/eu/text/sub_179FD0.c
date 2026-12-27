/*
 * Target   : EU (BCES00052)
 * Address  : 0x00179FD0 (disc)
 * Extent   : 0x00179FD0 .. 0x0017A088 (184 bytes, 46 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_179800`, at 0x00179800 (disc)
 * Callee   : `sub_179810`, at 0x00179810 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893118, 0x00893140 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct {
    char pad0[0x14];
    void *entry;
    char pad18[0x7EC];
    unsigned int mode;
    char pad808[0x268];
    unsigned int flags;
} Object;

extern float sub_12B60(void *);
extern void sub_179800(Object *) __attribute__((visibility("hidden")));
extern void sub_179810(Object *) __attribute__((visibility("hidden")));

void sub_179FD0(Object *p)
{
    float frame = sub_12B60(p->entry);
    if (p->mode == 0) {
        if (frame > 7.0f && !(p->flags & 8))
            sub_179800(p);
    } else {
        if (frame > 1.0f && (p->flags & 8))
            sub_179810(p);
    }
}
