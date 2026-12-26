/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_52B60`
 * Address  : 0x00052B60 (disc)
 * Extent   : 0x00052B60 .. 0x00052B9C (60 bytes, 15 instructions)
 * Callee   : `sub_522F8`, at 0x000522F8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot    : 0x0088A24C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
struct Self { char pad[1876]; float time; int field; unsigned flags; };
extern "C" void sub_522F8(Self *,int,unsigned char) __attribute__((visibility("hidden")));
extern "C"
void sub_52B60(Self *p,int index,unsigned char side)
{
    if (p->time>.7f && !(p->flags&256)) {
        p->flags|=256;
        sub_522F8(p,index,side);
    }
}
