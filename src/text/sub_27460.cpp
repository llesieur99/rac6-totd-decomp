/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_27460`
 * Address  : 0x00027460 (disc)
 * Extent   : 0x00027460 .. 0x0002749C (60 bytes, 15 instructions)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888624 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_27460.cpp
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

struct sub_27460_inner {
    unsigned long long f_0;
    unsigned long long bits[256];
};

struct sub_27460_s0 {
    char pad_0[0x5548];
    struct sub_27460_inner f_5548;
};

extern struct sub_27460_s0 g_101EFB20;

extern "C" void sub_27460(unsigned int p0)
{
    if (p0 > 9999u)
        p0 = 13096u - p0;
    g_101EFB20.f_5548.bits[p0 >> 6] &= ~(1ULL << (p0 & 63));
}
