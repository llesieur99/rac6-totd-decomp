/*
 * Target   : EU (BCES00052)
 * Address  : 0x00170B68 (disc)
 * Extent   : 0x00170B68 .. 0x00170BA0 (56 bytes, 14 instructions)
 * Callee   : `sub_16FC50`, at 0x0016FC50 (disc)
 * Callee   : `sub_16FB08`, at 0x0016FB08 (disc)
 * Callee   : `sub_1704B8`, at 0x001704B8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char pad[20]; int mode; } Action;
extern void sub_16FC50(Action *) __attribute__((visibility("hidden")));
extern void sub_16FB08(Action *) __attribute__((visibility("hidden")));

extern void sub_1704B8(Action *) __attribute__((visibility("hidden")));
void sub_170B68(Action *a)
{
    switch (a->mode) {
    case 1: sub_16FC50(a); break;
    case 2: sub_16FB08(a); break;
    case 3: sub_1704B8(a); break;
    }
}
