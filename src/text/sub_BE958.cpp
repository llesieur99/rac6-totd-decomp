/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and ten branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_BE958`
 * Address  : 0x000BE958
 * Extent   : 0x000BE958 .. 0x000BEA20 (200 bytes, 50 instructions)
 * Callee   : `sub_11CC0`, at 0x00011CC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_BE958.cpp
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

extern "C" void *sub_11CC0(char *, unsigned int);

extern "C" void *sub_BE958(char *p0, unsigned int p1)
{
    switch (p1) {
    case 0x6C:
        return p0 + 0x120;
    case 0x6F:
        return p0 + 0x2B0;
    case 0x9D:
        return p0 + 0x228;
    case 0xA1:
        return p0 + 0x214;
    case 0xB3:
        return p0 + 0x30;
    case 0xE3:
        return p0 + 0x1E0;
    case 0x3D6:
        return p0 + 0xC0;
    case 0x422:
        return *(void **)(p0 + 0x550);
    default:
        return sub_11CC0(p0, p1);
    }
}
