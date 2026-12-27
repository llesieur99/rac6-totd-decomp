/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017DD38 (disc)
 * Extent   : 0x0017DD38 .. 0x0017DD48 (16 bytes, 4 instructions)
 * Callee   : `sub_17DD18`, at 0x0017DD18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089329C, 0x008932A0, 0x008932A4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

extern void sub_17DD18(void *, float, float, float) __attribute__((visibility("hidden")));

void sub_17DD38(void *object)
{
    sub_17DD18(object, 0.5f, 5.0f, 2.0f);
}
