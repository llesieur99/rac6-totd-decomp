/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Push the upvalues of a Lua C closure. Read the count before growing
 * the stack. Copy each tag and payload from its closure slot and
 * advance the top.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x006687E8
 * Extent   : 0x006687E8 .. 0x006688D0 (232 bytes)
 * Package  : not claimed
 * Callee   : `sub_672130`, at 0x00672130 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_6687E8.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern void sub_672130(struct State *, int);

int sub_6687E8(struct State *s)
{
    struct Closure *c = s->base[-1].data.pointer;
    int i;
    int count = c->count;
    if ((char *)s->limit - (char *)s->top <=
        (count + 20) * (int)sizeof(struct Value))
        sub_672130(s, count + 20);
    for (i = 0; i < count; ++i) {
        const struct Value *from = &c->values[i];
        struct Value *to = s->top;
        to->tag = from->tag;
        to->data = from->data;
        ++s->top;
    }
    return count;
}
