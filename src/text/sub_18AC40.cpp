/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18AC40`
 * Address  : 0x0018AC40 (disc)
 * Extent   : 0x0018AC40 .. 0x0018AC68 (40 bytes, 10 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_18AC40.cpp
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

struct Pair {
    unsigned long long a;
    unsigned int b;
};

extern "C" void sub_18AC40(char *p0, int p1, struct Pair p2)
{
    *(unsigned int *)(p0 + 0x608) = p2.b;
    *(unsigned short *)(p0 + 0x5f8) = 1;
    *(unsigned short *)(p0 + 0x5fa) = 1;
    *(unsigned long long *)(p0 + 0x600) = p2.a;
    *(unsigned int *)(p0 + 0x5f4) = p1;
}
