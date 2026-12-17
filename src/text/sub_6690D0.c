/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Push a new Lua table. Check the collection threshold before reading
 * the top. Write the table tag and initialise the payload before
 * advancing the stack.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x006690D0
 * Extent   : 0x006690D0 .. 0x0066915C (140 bytes)
 * Package  : not claimed
 * Callee   : `sub_676910`, at 0x00676910 (disc)
 * Callee   : `sub_6833A8`, at 0x006833A8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_6690D0.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern void sub_676910(struct State *);
extern void *sub_6833A8(struct State *, int, int);

void sub_6690D0(struct State *s)
{
    struct Value *slot;
    if (s->runtime->allocated >= s->runtime->threshold)
        sub_676910(s);
    slot = s->top;
    slot->tag = 5;
    slot->data.pointer = sub_6833A8(s, 0, 0);
    ++s->top;
}
