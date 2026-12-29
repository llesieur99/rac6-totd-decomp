/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_181950`
 * Address  : 0x00181950 (disc)
 * Extent   : 0x00181950 .. 0x001819D8 (136 bytes, 34 instructions)
 * Callee   : `sub_C0258`, at 0x000C0258 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_181950.cpp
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

extern "C" int sub_C0258(unsigned long long, unsigned long long);

extern "C" int sub_181950(unsigned int self, int kind)
{
    switch (kind) {
    case 1:
    case 2:
    case 4:
        return 930;
    case 12:
        return 1071;
    default:
        return sub_C0258(self, (unsigned int)kind);
    }
}
