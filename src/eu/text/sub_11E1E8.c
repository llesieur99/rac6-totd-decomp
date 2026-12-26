/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011E1E8 (disc)
 * Extent   : 0x0011E1E8 .. 0x0011E1EC (4 bytes, 1 instruction)
 * Callee   : `sub_11D6A8`, at 0x0011D6A8 (disc)
 * Flags    : -O2 -falign-functions=4
 */

extern void sub_11D6A8(void *) __attribute__((visibility("hidden")));

void sub_11E1E8(void *p0)
{
    sub_11D6A8(p0);
}
