/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Check the Lua assertion argument. Use a default message if needed.
 * The successful path keeps only the first argument.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0066E7C8
 * Extent   : 0x0066E7C8 .. 0x0066E878 (176 bytes)
 * Package  : not claimed
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A9EF0, 0x008A9EF4 (disc)
 * Callee   : `sub_66CE78`, at 0x0066CE78 (disc)
 * Callee   : `sub_66B228`, at 0x0066B228 (disc)
 * Callee   : `sub_66DCB0`, at 0x0066DCB0 (disc)
 * Callee   : `sub_66CBF8`, at 0x0066CBF8 (disc)
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * The extent includes four bytes of section alignment after the body.
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_66E7C8.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern void sub_668698(struct State *, int);
extern int sub_66B228(struct State *, int);
extern int sub_66CBF8(struct State *, const char *, ...);
extern void sub_66CE78(struct State *, int);
extern const char *sub_66DCB0(struct State *, int, const char *,
                              unsigned int *);

int sub_66E7C8(struct State *s)
{
    sub_66CE78(s, 1);
    if (!sub_66B228(s, 1)) {
        const char *message = sub_66DCB0(s, 2, "assertion failed!", 0);
        return sub_66CBF8(s, "%s", message);
    }
    sub_668698(s, 1);
    return 1;
}
