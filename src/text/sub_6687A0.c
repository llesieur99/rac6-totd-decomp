/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Push light userdata onto the Lua stack. The tag is 2 and the payload
 * is a pointer. The cursor is reloaded after both fields have been
 * written.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x006687A0
 * Extent   : 0x006687A0 .. 0x006687C0 (32 bytes)
 * Package  : NPUA80965 v01.00, at 0x00691528 .. 0x00691548
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py sub_6687A0.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

void sub_6687A0(struct State *s, void *pointer)
{
    struct Value *slot = s->top;
    slot->tag = 2;
    slot->data.pointer = pointer;
    ++s->top;
}
