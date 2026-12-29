/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_265C8`
 * Address  : 0x000265C8 (disc)
 * Extent   : 0x000265C8 .. 0x00026638 (112 bytes, 28 instructions)
 * Callee   : `sub_119E0`, at 0x000119E0 (disc)
 * Callee   : `sub_13EB0`, at 0x00013EB0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_265C8.cpp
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
extern "C" bool sub_119E0(int);
extern "C" bool sub_13EB0(int);

extern "C" int sub_265C8(int id)
{
    return sub_119E0(id) || sub_13EB0(id);
}
