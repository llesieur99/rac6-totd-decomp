/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_70518`
 * Address  : 0x00070518 (disc)
 * Extent   : 0x00070518 .. 0x00070570 (88 bytes, 22 instructions)
 * Callee   : `sub_6F4E0`, at 0x0006F4E0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "vec4.h"

extern "C" Vec4 sub_6F4E0(void *, void *, const Vec4 *) __attribute__((visibility("hidden")));

extern "C" {
Vec4 sub_70518(void *a, void *b, const Vec4 *offset)
{
    Vec4 out = *offset;
    out = sub_6F4E0(a, b, &out);
    return out;
}
}
