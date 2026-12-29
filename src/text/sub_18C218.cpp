/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18C218`
 * Address  : 0x0018C218 (disc)
 * Extent   : 0x0018C218 .. 0x0018C298 (128 bytes, 32 instructions)
 * Callee   : `sub_C0258`, at 0x000C0258 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_18C218.cpp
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
extern "C" int sub_C0258(struct Actor *, unsigned);
extern "C" int sub_18C218(struct Actor *a, unsigned id)
{
    switch (id) {
    case 5: return a->state ? 1392 : 661;
    case 8: return 1391;
    default: return sub_C0258(a,id);
    }
}
