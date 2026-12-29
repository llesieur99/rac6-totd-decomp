/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_20EC8`
 * Address  : 0x00020EC8 (disc)
 * Extent   : 0x00020EC8 .. 0x00020F38 (112 bytes, 28 instructions)
 * Callee   : `sub_14868`, at 0x00014868 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888434, 0x00888438 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_20EC8.cpp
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

extern "C" float sub_14868(unsigned long long, unsigned long long);

extern "C" float sub_20EC8(unsigned int self, unsigned int kind)
{
    switch (kind) {
    case 2:
        return 1.25f;
    case 4:
        return 9.0f;
    default:
        return sub_14868(self, kind);
    }
}
