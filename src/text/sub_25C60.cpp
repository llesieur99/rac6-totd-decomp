/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_25C60`
 * Address  : 0x00025C60 (disc)
 * Extent   : 0x00025C60 .. 0x00025CF0 (144 bytes, 36 instructions)
 * Callee   : `sub_10D70`, at 0x00010D70 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_25C60.cpp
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

/* Extent includes the verified trailing four-byte alignment nop. */
extern "C" int sub_10D70(unsigned);

extern "C" int sub_25C60(int id)
{
    if (id == 19) {
        unsigned i;
        unsigned total = 0;
        for (i = 0; i < 19; ++i)
            total += sub_10D70(i);
        return total;
    }
    return sub_10D70(id);
}
