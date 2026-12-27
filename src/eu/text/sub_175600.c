/*
 * Target   : EU (BCES00052)
 * Address  : 0x00175600 (disc)
 * Extent   : 0x00175600 .. 0x00175630 (48 bytes, 12 instructions)
 * Callee   : `sub_1751D0`, at 0x001751D0 (disc)
 * Callee   : `sub_174BF8`, at 0x00174BF8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char pad[116]; int mode; } Action;
extern void sub_1751D0(Action *) __attribute__((visibility("hidden")));
extern void sub_174BF8(Action *) __attribute__((visibility("hidden")));

void sub_175600(Action *a)
{
    switch (a->mode) {
    case 0: sub_1751D0(a); break;
    case 1: sub_174BF8(a); break;
    }
}
