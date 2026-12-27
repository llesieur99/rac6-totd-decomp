/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_192618`
 * Address  : 0x00192618 (disc)
 * Extent   : 0x00192618 .. 0x00192678 (96 bytes, 24 instructions)
 * Callee   : `sub_1922B8`, at 0x001922B8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

struct Holder;
extern "C" void sub_1922B8(Holder *,int,int) __attribute__((visibility("hidden")));
extern "C"
void sub_192618(Holder *p,int enabled)
{
    for (int i=0;i<3;++i)
        sub_1922B8(p,i,enabled);
}
