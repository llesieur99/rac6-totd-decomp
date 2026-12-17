/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Check Lua stack capacity. Reject a request beyond the 2048-slot
 * limit. Grow the stack if needed and extend the current frame to cover
 * the requested slots.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x006688D0
 * Extent   : 0x006688D0 .. 0x00668988 (184 bytes)
 * Package  : not claimed
 * Callee   : `sub_672130`, at 0x00672130 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_6688D0.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern void sub_672130(struct State *, int);

int sub_6688D0(struct State *s, int slots)
{
    if (s->top - s->base + slots > 2048)
        return 0;
    if ((char *)s->limit - (char *)s->top <=
        slots * (int)sizeof(struct Value))
        sub_672130(s, slots);
    if (s->frame->top < s->top + slots)
        s->frame->top = s->top + slots;
    return 1;
}
