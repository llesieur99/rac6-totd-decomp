/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1780B0`
 * Address  : 0x001780B0 (disc)
 * Extent   : 0x001780B0 .. 0x0017816C (188 bytes, 47 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089304C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1780B0.cpp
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

typedef struct {
    char pad0[0x28];
    unsigned int flags;
} State;

typedef struct {
    char pad0[36];
    State *(*get)(Unit *, int);
} UnitTable;

struct Unit {
    UnitTable *table;
    char pad4[0xB0];
    unsigned int flags;
    char padB8[0x498];
    void *body;
};

typedef struct {
    char pad0[0xD0];
    float rate;
} Node;

typedef struct {
    char pad0[4];
    Node *node;
    char pad8[8];
    Unit *owner;
    char pad14[0x8C];
    void *body;
    char padA4[0x30];
    float step;
    unsigned char state;
} Shot;

extern "C" void sub_1780B0(Shot *s)
{
    State *state;
    s->owner->flags &= ~0x200;
    s->owner->flags &= ~0x100;
    s->body = s->owner->body;
    s->owner->body = 0;
    state = s->owner->table->get(s->owner, 227);
    state->flags |= 0x1D;
    s->node->rate = 1.0f;
    s->step = 0.0f;
    s->state = 3;
}
