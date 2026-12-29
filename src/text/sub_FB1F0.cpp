/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_FB1F0`
 * Address  : 0x000FB1F0 (disc)
 * Extent   : 0x000FB1F0 .. 0x000FB278 (136 bytes, 34 instructions)
 * Callee   : `sub_CCF38`, at 0x000CCF38 (disc)
 * Callee   : `sub_CF468`, at 0x000CF468 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_FB1F0.cpp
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

extern "C" void sub_CCF38(void *);
extern "C" void sub_CF468(void *);
typedef struct { char pad[20]; int state; char gap[8], first[80], second[1]; } Action;

extern "C" void sub_FB1F0(Action *a)
{
    switch (a->state) {
    case 0:
    case 1:
    case 3:
        sub_CCF38(a->first);
        break;
    case 2:
        sub_CF468(a->second);
        break;
    }
}
