/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The final branch is followed by a matching alignment nop before 0x66720.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_666D8`
 * Address  : 0x000666D8 (disc)
 * Extent   : 0x000666D8 .. 0x00066750 (120 bytes, 30 instructions)
 * Callee   : `sub_122E0`, at 0x000122E0 (disc)
 * Callee   : `sub_13750`, at 0x00013750 (disc)
 * Callee   : `sub_64FC8`, at 0x00064FC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A8D4, 0x0088A8D8 (disc)
 * Global   : `g_101B0018`, at 0x101B0018 (disc)
 * Global   : `g_101F5048`, at 0x101F5048 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_666D8.cpp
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

extern struct { char gap[8]; int count; } g_101B0018[];
extern char g_101F5048[];
extern "C" int sub_13750(void);
extern "C" void sub_122E0(void *,int);
extern "C" void sub_64FC8(void *);

extern "C" void sub_666D8(void *p)
{
    if (++g_101B0018->count == 3 && sub_13750() == 14)
        sub_122E0(g_101F5048,27);
    sub_64FC8(p);
}
