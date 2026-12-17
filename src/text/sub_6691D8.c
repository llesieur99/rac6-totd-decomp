/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Format a string on the Lua stack. Check the collection threshold,
 * then pass the format and the variable arguments to the formatter.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x006691D8
 * Extent   : 0x006691D8 .. 0x00669264 (140 bytes)
 * Package  : not claimed
 * Callee   : `sub_676910`, at 0x00676910 (disc)
 * Callee   : `sub_678CB0`, at 0x00678CB0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_6691D8.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern void sub_676910(struct State *);
extern const char *sub_678CB0(struct State *, const char *, __builtin_va_list);

const char *sub_6691D8(struct State *s, const char *format, ...)
{
    __builtin_va_list args;
    const char *result;
    if (s->runtime->allocated >= s->runtime->threshold)
        sub_676910(s);
    __builtin_va_start(args, format);
    result = sub_678CB0(s, format, args);
    __builtin_va_end(args);
    return result;
}
