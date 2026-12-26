/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_51CA8`
 * Address  : 0x00051CA8 (disc)
 * Extent   : 0x00051CA8 .. 0x00051CF4 (76 bytes, 19 instructions)
 * Callee   : `sub_51958`, at 0x00051958 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots   : 0x0088A170, 0x0088A1C0, 0x0088A218, 0x0088A254 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
struct Self { char pad[1876]; float time; };
extern "C" void sub_51958(Self *,unsigned) __attribute__((visibility("hidden")));
extern "C"
void sub_51CA8(Self *p)
{
    if (p->time>.25f && p->time<1.25f)
        sub_51958(p,2);
    else if (p->time>1.5f && p->time<2.6f)
        sub_51958(p,3);
}
