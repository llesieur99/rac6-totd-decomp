/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_440B8`
 * Address  : 0x000440B8 (disc)
 * Extent   : 0x000440B8 .. 0x00044128 (112 bytes, 28 instructions)
 * Global   : `g_101AFEF0`, at 0x101AFEF0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A010 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_440B8.cpp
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

extern unsigned char g_101AFEF0[];

extern "C" int sub_440B8(int a, int b)
{
    if (a == b || a <= -1 || b <= -1)
        return 0;
    if (a > b || (b == 3 && a == 0))
        return g_101AFEF0[a] != 0;
    return g_101AFEF0[b] != 0;
}
