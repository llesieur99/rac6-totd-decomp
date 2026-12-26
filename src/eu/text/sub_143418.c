/*
 * Target   : EU (BCES00052)
 * Address  : 0x00143418 (disc)
 * Extent   : 0x00143418 .. 0x00143440 (40 bytes, 10 instructions)
 * Callee   : `sub_142A10`, at 0x00142A10 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct { char pad[1772]; unsigned char active; } Part;
extern Part *sub_142A10(void *) __attribute__((visibility("hidden")));

void sub_143418(void *a)
{
    sub_142A10(a)->active = 0;
}
