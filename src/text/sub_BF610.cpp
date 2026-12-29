/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_BF610`
 * Address  : 0x000BF610
 * Extent   : 0x000BF610 .. 0x000BF66C (92 bytes, 23 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_BF610.cpp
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

struct Sub {
    char pad[0x34];
    float f_34;
};

struct Obj {
    void (**vtable)(struct Obj *);
    char pad_04[0x10];
    struct Sub *f_14;
    char pad_18[0x55C];
    float f_574;
};

extern "C" void sub_BF610(struct Obj *p0, float p1)
{
    if (p0->f_574 - p0->f_14->f_34 > p1) {
        p0->vtable[0x70 / 4](p0);
    }
}
