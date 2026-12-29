/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_69B68`
 * Address  : 0x00069B68 (disc)
 * Extent   : 0x00069B68 .. 0x00069BD8 (112 bytes, 28 instructions)
 * Callee   : `sub_13750`, at 0x00013750 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088AAA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_69B68.cpp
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

extern "C" int sub_13750(void *);
extern struct { char pad[70844]; int mode; } g_101EFB20;

extern "C" int sub_69B68(void *self)
{
    int kind = sub_13750(self);
    if (kind == 4 || kind == 8 || kind == 13)
        return 13;
    return g_101EFB20.mode == 1 ? 26 : 3;
}
