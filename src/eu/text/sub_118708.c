/*
 * Target   : EU (BCES00052)
 * Address  : 0x00118708 (disc)
 * Extent   : 0x00118708 .. 0x00118738 (48 bytes, 12 instructions)
 * Callee   : `sub_118320`, at 0x00118320 (disc)
 * Callee   : `sub_195740`, at 0x00195740 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891854, 0x00891858 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern unsigned long long sub_118320(void *) __attribute__((visibility("hidden")));
extern void sub_195740(unsigned long long, float, float);
void sub_118708(void *a)
{
    sub_195740(sub_118320(a),25.0f,0.5f);
}
