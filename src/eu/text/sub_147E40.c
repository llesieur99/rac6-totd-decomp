/*
 * Target   : EU (BCES00052)
 * Address  : 0x00147E40 (disc)
 * Extent   : 0x00147E40 .. 0x00147E70 (48 bytes, 12 instructions)
 * Callee   : `sub_147D10`, at 0x00147D10 (disc)
 * Callee   : `sub_1B46F0`, at 0x001B46F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892544, 0x00892548 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern unsigned long long sub_147D10(void *) __attribute__((visibility("hidden")));
extern void sub_1B46F0(unsigned long long, float, float);
void sub_147E40(void *a)
{
    sub_1B46F0(sub_147D10(a),25.0f,0.5f);
}
