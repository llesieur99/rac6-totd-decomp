/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_17E6E8`
 * Address  : 0x0017E6E8 (disc)
 * Extent   : 0x0017E6E8 .. 0x0017E788 (160 bytes, 40 instructions)
 * Callee   : `sub_C0258`, at 0x000C0258 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_17E6E8.cpp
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

extern "C" int sub_C0258(char *, unsigned int);

extern "C" int sub_17E6E8(char *p0, int p1)
{
    switch (p1) {
    case 1:
        if (*(int *)(p0 + 0x814) == 1)
            return 0x678;
        return 0x677;
    case 3:
        return 0x677;
    case 4:
        return 0x678;
    case 8:
        return 0x3B0;
    default:
        return sub_C0258(p0, p1);
    }
}
