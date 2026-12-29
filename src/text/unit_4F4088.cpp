/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_4F4088`
 * Address  : 0x004F4088
 * Extent   : 0x004F4088 .. 0x004F40A4 (28 bytes, 7 instructions)
 * Global   : `g_100AF740`, at 0x100AF740 (disc)
 * Global   : `g_10617B60`, at 0x10617B60 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A72A4, 0x008A72A8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_4F4088.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_4F4088_s0;

struct sub_4F4088_s1;

struct sub_4F4088_s0 {
    char pad_0[0x10];
    unsigned int f_10;
};

struct sub_4F4088_s1 {
    char pad_0[0x4];
    unsigned char f_4;
};

extern struct sub_4F4088_s0 g_100AF740[];

extern struct sub_4F4088_s1 g_10617B60[];

extern "C" void sub_4F4088(void)
{
    g_10617B60->f_4 = 1;
    g_100AF740->f_10 = -1;
}
