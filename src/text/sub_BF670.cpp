/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_BF670`
 * Address  : 0x000BF670
 * Extent   : 0x000BF670 .. 0x000BF7A8 (312 bytes, 78 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_BF670.cpp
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

struct Object;
typedef unsigned char (*Predicate)(struct Object *);
struct Object {
    Predicate *vtable;
    char pad[0xB0];
    unsigned flags;
};

extern "C" int sub_BF670(struct Object *p)
{
    if ((bool)(((p->flags & 2) || p->vtable[15](p)) && p->vtable[25](p)))
        return 1;
    if (p->flags & 4) {
        bool failed = !p->vtable[24](p);
        return !failed;
    }
    return 0;
}
