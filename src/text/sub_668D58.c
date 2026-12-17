/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Load a Lua chunk through a reader. The stream carries the reader, its
 * data and the chunk name. The first byte distinguishes binary chunks.
 * A missing name defaults to a question mark.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00668D58
 * Extent   : 0x00668D58 .. 0x00668DF8 (160 bytes)
 * Package  : not claimed
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008A9E20 (disc)
 * Strings  : 0x1002AC60 (disc)
 * Callee   : `sub_68BD08`, at 0x0068BD08 (disc)
 * Callee   : `sub_68BDA0`, at 0x0068BDA0 (disc)
 * Callee   : `sub_671DA8`, at 0x00671DA8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * Verify the complete linked body at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_668D58.c
 *
 * The names are aliases. Types and layout are inferred from the code.
 * See docs/LUA.md for the Lua 5.0.2 reference, licence and controls.
 */

#include "lua_vm.h"

extern void sub_68BD08(struct Stream *, Reader, struct Input *, const char *);
extern int sub_68BDA0(struct Stream *);
extern int sub_671DA8(struct State *, struct Stream *, int);

int sub_668D58(struct State *s, Reader read, struct Input *data,
               const char *name)
{
    struct Stream stream;
    if (!name)
        name = "?";
    sub_68BD08(&stream, read, data, name);
    return sub_671DA8(s, &stream, sub_68BDA0(&stream) == 0x1b);
}
