/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Call a Lua function with arguments already on the stack. The function
 * slot precedes the arguments. The third argument gives the requested
 * number of results.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00669090
 * Extent   : 0x00669090 .. 0x006690D0 (64 bytes)
 * Package  : not claimed
 * Callee   : `sub_6733A0`, at 0x006733A0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_669090.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern void sub_6733A0(struct State *, struct Value *, int);

void sub_669090(struct State *s, int arguments, int results)
{
    sub_6733A0(s, s->top - (arguments + 1), results);
}
