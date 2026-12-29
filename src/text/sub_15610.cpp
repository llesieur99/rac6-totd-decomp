/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and 16 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_15610`
 * Address  : 0x00015610
 * Extent   : 0x00015610 .. 0x00015728 (280 bytes, 70 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_15610.cpp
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

extern "C" void *sub_10550(void *);
extern "C" unsigned sub_113F0(void *);

extern "C" unsigned sub_15610(char *self)
{
    unsigned char result;
    switch (sub_113F0(sub_10550(self + 152))) {
    case 1144: result = 1; break;
    case 1145: result = 2; break;
    case 1147: result = 4; break;
    case 1148: result = 7; break;
    case 1235: result = 10; break;
    case 1236: result = 5; break;
    case 1238: result = 11; break;
    case 1239: result = 8; break;
    case 1241: result = 6; break;
    case 1497: result = 9; break;
    case 1498: result = 13; break;
    case 1500: result = 12; break;
    case 1722: result = 14; break;
    default: result = 0;
    }
    return result;
}
