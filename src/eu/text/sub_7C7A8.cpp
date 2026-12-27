/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_7C7A8`
 * Address  : 0x0007C7A8 (disc)
 * Extent   : 0x0007C7A8 .. 0x0007C858 (176 bytes, 44 instructions)
 * Callee   : `sub_13A00`, at 0x00013A00 (disc)
 * Global   : `g_10616290`, at 0x10616290 (disc)
 * Global   : `g_10616C18`, at 0x10616C18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B160, 0x0088B16C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Answers whether the test holds for every member the list counts.
 */

#include "manager_groups.h"

extern "C" bool sub_13A00(unsigned);
extern unsigned g_10616C18[];
extern "C" int sub_7C7A8(void);

int sub_7C7A8(void)
{
    for (unsigned i = 0; i < g_10616290.list->count; i++) {
        if (!sub_13A00(g_10616C18[i]))
            return 0;
    }
    return 1;
}
