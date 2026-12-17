/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Report the state of a coroutine. The current thread is running. An
 * empty thread with no active frame is dead. Otherwise the coroutine is
 * suspended.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0066DE20
 * Extent   : 0x0066DE20 .. 0x0066DF60 (320 bytes)
 * Package  : not claimed
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A9EA0, 0x008A9EA4, 0x008A9EA8, 0x008A9EAC (disc)
 * Callee   : `sub_66A878`, at 0x0066A878 (disc)
 * Callee   : `sub_6700E8`, at 0x006700E8 (disc)
 * Callee   : `sub_668BF8`, at 0x00668BF8 (disc)
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_66CD70`, at 0x0066CD70 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_66DE20.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern int sub_668680(struct State *);
extern void sub_668BF8(struct State *, const char *, unsigned int);
extern struct State *sub_66A878(struct State *, int);
extern void sub_66CD70(struct State *, int, const char *);
extern int sub_6700E8(struct State *, int, struct DebugRecord *);

int sub_66DE20(struct State *s)
{
    struct DebugRecord record;
    struct State *other = sub_66A878(s, 1);
    if (!other)
        sub_66CD70(s, 1, "coroutine expected");
    if (s == other) {
        sub_668BF8(s, "running", 7);
        return 1;
    }
    if (!sub_6700E8(other, 0, &record) && !sub_668680(other)) {
        sub_668BF8(s, "dead", 4);
        return 1;
    }
    sub_668BF8(s, "suspended", 9);
    return 1;
}
