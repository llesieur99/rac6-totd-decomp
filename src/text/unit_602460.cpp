/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_602460`
 * Address  : 0x00602460
 * Extent   : 0x00602460 .. 0x00602480 (32 bytes, 8 instructions)
 * Global   : `g_10675600`, at 0x10675600 (disc)
 * Global   : `g_10701180`, at 0x10701180 (disc)
 * Global   : `g_10701184`, at 0x10701184 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A8F34, 0x008A8F38, 0x008A8F3C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_602460.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Holder {
    char pad_0[8];
    unsigned int value;
};

extern Holder g_10675600;
extern unsigned int g_10701180, g_10701184;

extern "C" void sub_602460(unsigned int value)
{
    g_10675600.value = value;
    g_10701180 = 0;
    g_10701184 = 0;
}
