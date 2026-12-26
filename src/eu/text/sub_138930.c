/*
 * Target   : EU (BCES00052)
 * Address  : 0x00138930 (disc)
 * Extent   : 0x00138930 .. 0x0013897C (76 bytes, 19 instructions)
 * Callee   : `sub_137F38`, at 0x00137F38 (disc)
 * Callee   : `sub_138838`, at 0x00138838 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

extern unsigned char sub_137F38(void *) __attribute__((visibility("hidden")));
extern unsigned char sub_138838(void *) __attribute__((visibility("hidden")));

int sub_138930(void *p0)
{
    unsigned char r0 = sub_137F38(p0);
    if (r0 == 0) {
        unsigned char r1 = sub_138838(p0);
        return (unsigned char)r1;
    } else {
        return 1;
    }
}
