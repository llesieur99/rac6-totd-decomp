/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_10F2B8`
 * Address  : 0x0010F2B8 (disc)
 * Extent   : 0x0010F2B8 .. 0x0010F2FC (68 bytes, 17 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only sub_10F2B8.cpp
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

typedef struct { vector float x,y,z; } Basis;
typedef struct { char pad[180]; unsigned flags; } Unit;
typedef struct {
    char pad[4]; Basis *dest; char pad8[8]; Unit *unit;
    char pad20[12]; Basis basis;
} Action;

extern "C" void sub_10F2B8(Action *a)
{
    *a->dest = a->basis;
    a->unit->flags |= 16;
}
