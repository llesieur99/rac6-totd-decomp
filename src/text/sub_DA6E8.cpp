/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_DA6E8`
 * Address  : 0x000DA6E8 (disc)
 * Extent   : 0x000DA6E8 .. 0x000DA800 (280 bytes, 70 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_DA6E8.cpp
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

typedef struct Actor Actor;
struct Actor {
    int (**vtable)(Actor *, int);
    char pad4[16];
    unsigned handle;
};

typedef struct State State;
struct State {
    void (**vtable)(State *);
    char pad4[12];
    Actor *actor;
    int count, id;
    unsigned char flag;
};

extern "C" int sub_10DC0(unsigned);
extern "C" unsigned char sub_11330(unsigned);
extern "C" unsigned char sub_BEE48(Actor *, int, int);

extern "C" int sub_DA6E8(State *s)
{
    bool active = sub_10DC0(s->actor->handle) != s->id ||
        (sub_11330(s->actor->handle) && !s->flag);
    if (!active)
        return 0;
    if (--s->count == 0) {
        int id = s->actor->vtable[22](s->actor, 16);
        return sub_BEE48(s->actor, id, 1);
    }
    s->vtable[9](s);
    return 0;
}
