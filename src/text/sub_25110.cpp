/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_25110`
 * Address  : 0x00025110 (disc)
 * Extent   : 0x00025110 .. 0x00025198 (136 bytes, 34 instructions)
 * Callee   : `sub_10E10`, at 0x00010E10 (disc)
 * Callee   : `sub_13520`, at 0x00013520 (disc)
 * Global   : `g_100000B8`, at 0x100000B8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888660 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_25110.cpp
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

extern char g_100000B8[];
extern "C" int sub_10E10(void);
extern "C" char *sub_13520(unsigned);

extern "C" char *sub_25110(unsigned id)
{
    if (sub_10E10() != 1 && (int)id > 4)
        ++id;
    if (id <= 13)
        return sub_13520(id);
    return g_100000B8;
}
