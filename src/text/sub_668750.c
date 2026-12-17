/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Push a number onto the Lua stack. The tag is 3 and the payload is a
 * single-precision number. The pointer at offset 8 is read again after
 * the two stores.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00668750
 * Extent   : 0x00668750 .. 0x00668770 (32 bytes)
 * Package  : NPUA80965 v01.00, at 0x00691254 .. 0x00691274
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py sub_668750.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

void sub_668750(struct State *s, float number)
{
    struct Value *slot = s->top;
    slot->tag = 3;
    slot->data.number = number;
    ++s->top;
}
