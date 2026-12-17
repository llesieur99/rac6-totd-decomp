/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Transfer values between two Lua stacks. Decrease the source top
 * before the loop. Copy one eight-byte slot at a time and advance the
 * destination after each copy.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x006685F0
 * Extent   : 0x006685F0 .. 0x00668668 (120 bytes)
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_6685F0.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

void sub_6685F0(struct State *from, struct State *to, int count)
{
    int i;
    from->top -= count;
    for (i = 0; i < count; ++i) {
        *to->top = from->top[i];
        ++to->top;
    }
}
