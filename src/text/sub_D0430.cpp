/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D0430`
 * Address  : 0x000D0430 (disc)
 * Extent   : 0x000D0430 .. 0x000D04AC (124 bytes, 31 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_CC8A0`, at 0x000CC8A0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D0430.cpp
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

typedef struct { float x, y, z; } Point;
typedef struct {
    char pad[452];
    Point position;
} Actor;

typedef struct {
    Actor *actor;
    unsigned handle;
    char pad8[20];
    int voice;
    Point from __attribute__((aligned(16)));
} Shot;

extern "C" int sub_10DC0(unsigned);
extern "C" void sub_CC8A0(unsigned long long, int);

static inline Point position(Actor *a) { return a->position; }

extern "C" void sub_D0430(Shot *s)
{
    if (sub_10DC0(s->handle) != s->voice && s->voice != -1)
        sub_CC8A0((unsigned)s, s->voice);
    s->from = position(s->actor);
}
