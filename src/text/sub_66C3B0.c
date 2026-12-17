/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Push the source location of a Lua frame. A successful stack query
 * supplies the line and short source. The fallback pushes a zero-length
 * string.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0066C3B0
 * Extent   : 0x0066C3B0 .. 0x0066C468 (184 bytes)
 * Package  : not claimed
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A9E50, 0x008A9E54, 0x008A9E58 (disc)
 * Callee   : `sub_6700E8`, at 0x006700E8 (disc)
 * Callee   : `sub_6715B8`, at 0x006715B8 (disc)
 * Callee   : `sub_6691D8`, at 0x006691D8 (disc)
 * Callee   : `sub_668BF8`, at 0x00668BF8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * The extent includes four bytes of section alignment after the body.
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_66C3B0.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern int sub_6700E8(struct State *, int, struct DebugRecord *);
extern int sub_6715B8(struct State *, const char *, struct DebugRecord *);
extern const char *sub_6691D8(struct State *, const char *, ...);
extern void sub_668BF8(struct State *, const char *, unsigned int);

void sub_66C3B0(struct State *s, int level)
{
    struct DebugRecord record;
    if (sub_6700E8(s, level, &record)) {
        sub_6715B8(s, "Snl", &record);
        if (record.line > 0) {
            sub_6691D8(s, "%s:%d: ", record.source, record.line);
            return;
        }
    }
    sub_668BF8(s, "", 0);
}
