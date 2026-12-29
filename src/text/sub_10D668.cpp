/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_10D668`
 * Address  : 0x0010D668 (disc)
 * Extent   : 0x0010D668 .. 0x0010D708 (160 bytes, 40 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_10D668.cpp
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

typedef struct Unit Unit;
struct Unit { struct { char pad[136]; void (*call)(Unit *); } *vt; };
typedef struct { int pad; void *entry; char unused[8]; Unit *unit; int state; char gap[20]; float low,high; } Actor;
extern "C" float sub_12B60(void *);

extern "C" void sub_10D668(Actor *a)
{
    if (a->state==0) {
        float value=sub_12B60(a->entry);
        if (a->low<=value && a->high>=value)
            a->unit->vt->call(a->unit);
    }
}
