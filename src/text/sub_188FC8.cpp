/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_188FC8`
 * Address  : 0x00188FC8 (disc)
 * Extent   : 0x00188FC8 .. 0x00189058 (144 bytes, 36 instructions)
 * Callee   : `sub_187138`, at 0x00187138 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_188FC8.cpp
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

struct Actor { char pad[2032]; int state; };
extern "C" int sub_187138(struct Actor *, unsigned);
extern "C" int sub_188FC8(struct Actor *a, unsigned id)
{
    switch (id) {
    case 5: return a->state ? 1392 : 661;
    case 8: return 1391;
    case 21: return 1742;
    default: return sub_187138(a,id);
    }
}
