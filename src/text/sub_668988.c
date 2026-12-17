/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Copy a Lua value to the top of the stack. Copy both words before the
 * capacity test. If the stack grows, increment the new top.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00668988
 * Extent   : 0x00668988 .. 0x006689F8 (112 bytes)
 * Package  : not claimed
 * Callee   : `sub_672130`, at 0x00672130 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_668988.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern void sub_672130(struct State *, int);

void sub_668988(struct State *s, const struct Value *value)
{
    *s->top = *value;
    if ((char *)s->limit - (char *)s->top <= 8)
        sub_672130(s, 1);
    ++s->top;
}
