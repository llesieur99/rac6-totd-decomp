/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_3A308`
 * Address  : 0x0003A308 (disc)
 * Extent   : 0x0003A308 .. 0x0003A398 (144 bytes, 36 instructions)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_12880`, at 0x00012880 (disc)
 * Callee   : `sub_3A268`, at 0x0003A268 (disc)
 * Global   : `g_10006120`, at 0x10006120 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00889E2C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_3A308.cpp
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

extern const char g_10006120[];
extern "C" void sub_11280(int, const char *, unsigned *);
extern "C" int sub_12880(int, int, unsigned *);
extern "C" void sub_3A268(void);

extern "C" int sub_3A308(int state)
{
    unsigned error;
    if (sub_12880(state, 1, &error))
        sub_3A268();
    else
        sub_11280(state, g_10006120, &error);
    return 0;
}
