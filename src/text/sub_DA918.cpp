/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_DA918`
 * Address  : 0x000DA918 (disc)
 * Extent   : 0x000DA918 .. 0x000DA9B8 (160 bytes, 40 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_DA918.cpp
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
    void (**vtable)(Actor *);
    char pad4[16];
    unsigned handle;
};

typedef struct {
    char pad[4];
    void *entry;
    char pad8[8];
    Actor *actor;
    char pad14[4];
    int id;
} State;

extern "C" int sub_10DC0(unsigned);
extern "C" unsigned char sub_11330(unsigned);
extern "C" float sub_12B60(void *);

extern "C" void sub_DA918(State *s)
{
    bool active = sub_10DC0(s->actor->handle) == s->id && !sub_11330(s->actor->handle);
    if (active) {
        sub_12B60(s->entry);
        s->actor->vtable[34](s->actor);
    }
}
