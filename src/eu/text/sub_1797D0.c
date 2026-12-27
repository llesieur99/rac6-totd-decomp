/*
 * Target   : EU (BCES00052)
 * Address  : 0x001797D0 (disc)
 * Extent   : 0x001797D0 .. 0x001797F0 (32 bytes, 8 instructions)
 * Callee   : `sub_1797B0`, at 0x001797B0 (disc)
 * Callee   : `sub_1797C0`, at 0x001797C0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct {
    char pad0[0x804];
    unsigned int mode;
} Object;

extern void sub_1797B0(Object *) __attribute__((visibility("hidden")));
extern void sub_1797C0(Object *) __attribute__((visibility("hidden")));

void sub_1797D0(Object *p)
{
    if (p->mode == 0)
        sub_1797C0(p);
    else
        sub_1797B0(p);
}
