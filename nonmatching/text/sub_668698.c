/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Set the Lua stack top. Extend with nil tags for a nonnegative index.
 * A negative index is relative to the current top.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00668698
 * Extent   : 0x00668698 .. 0x00668700 (104 bytes)
 * Paired   : package NPUA80965 v01.00 at 0x006911A8, 108 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Parked. The disc comparison succeeds for this indexed stack form.
 * The same object linked at the package address gives 104 bytes.
 * At 0x6911AF (+7) the package has 0x50 and the candidate has 0x4C.
 * The package also extends the scaled index differently. The existing
 * callee mapping is retained. Neither placement is counted.
 *
 * Reopen when the package's pointer arithmetic and branch layout can
 * be reproduced under a qualified common source and compiler profile.
 * See docs/LUA.md for the Lua 5.0.2 reference and licence.
 */

#include "../../src/text/lua_vm.h"

void sub_668698(struct State *s, int index)
{
    if (index >= 0) {
        while (s->top < s->base + index)
            (s->top++)->tag = 0;
        s->top = s->base + index;
    } else {
        s->top += index + 1;
    }
}
