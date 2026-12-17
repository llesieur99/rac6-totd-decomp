/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Push a boolean onto the Lua stack. The payload is zero or one, even
 * when the argument is negative. The tag is 1. Advance the top after
 * writing the slot.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00668770
 * Extent   : 0x00668770 .. 0x006687A0 (48 bytes)
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_668770.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

void sub_668770(struct State *s, int value)
{
    s->top->tag = 1;
    s->top->data.boolean = value != 0;
    ++s->top;
}
