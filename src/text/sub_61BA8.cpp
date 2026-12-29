/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_61BA8`
 * Address  : 0x00061BA8 (disc)
 * Extent   : 0x00061BA8 .. 0x00061C00 (88 bytes, 22 instructions)
 * Callee   : `sub_11CC0`, at 0x00011CC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_61BA8.cpp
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

extern "C" char *sub_11CC0(char *, unsigned int);

extern "C" char *sub_61BA8(char *p0, unsigned int p1)
{
    switch (p1) {
    case 161:
        return p0 + 72;
    case 179:
        return p0 + 36;
    case 108:
        return p0 + 96;
    default:
        return sub_11CC0(p0, p1);
    }
}
