/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The setter of the variable `IsBoss`, the byte at 0 of the object.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_B6A00`
 * Address  : 0x000B6A00
 * Extent   : 0x000B6A00 .. 0x000B6ADC (220 bytes, 55 instructions)
 * Callee   : `sub_10E90`, at 0x00010E90 (disc)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `sub_11F50`, at 0x00011F50 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088FAF8, 0x00890084 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_B6A00.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

/* The record the argument check fills; its size is not known beyond the
   16 bytes the frame keeps for it. */
struct lua_check {
    int a[3];
};

extern "C" int sub_10E90(int, int, int);
extern "C" void sub_11280(int, const char *, struct lua_check *);
extern "C" unsigned char *sub_11F20(int, int, int);
extern "C" int sub_11F50(int, int, int, struct lua_check *);

extern "C" int sub_B6A00(int state)
{
    struct lua_check err;
    unsigned char *self = sub_11F20(state, 1, 0);
    if (self == 0) {
        sub_11280(state, "invalid 'self' in accessing variable 'IsBoss'", 0);
    }
    if (!sub_11F50(state, 2, 0, &err)) {
        sub_11280(state, "#vinvalid type in variable assignment.", &err);
    }
    *self = (bool)sub_10E90(state, 2, 0);
    return 0;
}
