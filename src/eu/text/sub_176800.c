/*
 * Target   : EU (BCES00052)
 * Address  : 0x00176800 (disc)
 * Extent   : 0x00176800 .. 0x001768B0 (176 bytes, 44 instructions)
 * Callee   : `sub_12060`, at 0x00012060 (disc)
 * Callee   : `sub_175758`, at 0x00175758 (disc)
 * Callee   : `sub_1764D0`, at 0x001764D0 (disc)
 * Callee   : `sub_1761E0`, at 0x001761E0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char pad[0xa0]; unsigned int state; } Object;

extern void sub_12060(unsigned long long);
extern void sub_175758(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_1764D0(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_1761E0(unsigned long long) __attribute__((visibility("hidden")));

void sub_176800(Object *self)
{
    sub_12060((unsigned int)self);
    switch (self->state) {
    case 0:
        sub_175758((unsigned int)self);
        break;
    case 1:
        sub_1764D0((unsigned int)self);
        break;
    case 2:
        sub_1761E0((unsigned int)self);
        break;
    }
}
