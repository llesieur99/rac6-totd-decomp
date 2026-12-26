/*
 * Target   : EU (BCES00052)
 * Address  : 0x00100670 (disc)
 * Extent   : 0x00100670 .. 0x001006BC (76 bytes, 19 instructions)
 * Callee   : `sub_100418`, at 0x00100418 (disc)
 * Callee   : `sub_1001E8`, at 0x001001E8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */
extern int sub_100418(void *) __attribute__((visibility("hidden")));
extern int sub_1001E8(void *) __attribute__((visibility("hidden")));

int sub_100670(void *p)
{
    if (!(unsigned char)sub_100418(p))
        return (unsigned char)sub_1001E8(p);
    return 1;
}
