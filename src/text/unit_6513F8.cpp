/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_6513F8`
 * Address  : 0x006513F8
 * Extent   : 0x006513F8 .. 0x00651414 (28 bytes, 7 instructions)
 * Global   : `g_1064F420`, at 0x1064F420 (disc)
 * Global   : `g_1064F424`, at 0x1064F424 (disc)
 * Function : `sub_651368`, at 0x00651368 (disc), its descriptor at 0x0087CF38
 * Function : `sub_651660`, at 0x00651660 (disc), its descriptor at 0x0087CF78
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A9B6C, 0x008A9B70, 0x008A9B74, 0x008A9B78 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_6513F8.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef void (*Handler)();

extern Handler g_1064F420, g_1064F424;

extern "C" void sub_651368();
extern "C" void sub_651660();

extern "C" void sub_6513F8()
{
    g_1064F424 = sub_651660;
    g_1064F420 = sub_651368;
}
