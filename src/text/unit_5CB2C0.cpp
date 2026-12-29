/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5CB2C0`
 * Address  : 0x005CB2C0
 * Extent   : 0x005CB2C0 .. 0x005CB2D0 (16 bytes, 4 instructions)
 * Global   : `g_1064F64C`, at 0x1064F64C (disc)
 * Global   : `g_106D1580`, at 0x106D1580 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A85BC, 0x008A85C0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_5CB2C0.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_5CB2C0_s0;

struct sub_5CB2C0_s0 {
    char pad_0[0x54];
    unsigned int f_54;
};

extern char g_1064F64C[];

extern struct sub_5CB2C0_s0 g_106D1580[];

extern "C" void sub_5CB2C0(void)
{
    g_106D1580->f_54 = (unsigned int)g_1064F64C;
}
