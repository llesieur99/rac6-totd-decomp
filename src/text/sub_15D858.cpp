/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_15D858`
 * Address  : 0x0015D858 (disc)
 * Extent   : 0x0015D858 .. 0x0015D9D8 (384 bytes, 96 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008929FC, 0x00892A08, 0x00892A0C, 0x00892A18, 0x00892A1C,
 *            0x00892A20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_15D858.cpp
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

#include "move.h"

typedef struct {
    unsigned int step;
    float time;
    bool first;
} State;

typedef struct {
    char pad0[0xB4];
    float f_b4;
} Tuning;

typedef struct { char data[32]; } Clip;
typedef struct { char pad[0x40]; Clip *clips; } Model;
typedef struct {
    char pad0[0x54];
    Model *model;
} Node;
typedef struct {
    char pad0[0x14];
    Node *anim;
} Unit;

typedef struct {
    char pad0[4];
    void *node;
    char pad8[8];
    Unit *unit;
    char pad14[0x38 - 0x14];
    State state;
    char pad44[0xA8 - 0x44];
    int sent;
} Owner;

typedef struct {
    Node *anim;
    char pad4[0x60];
    int on;
    char pad68[0x10];
    short kind;
    char pad7a[6];
} __attribute__((aligned(16))) Message;

typedef struct { int id; } Reply;

extern Tuning g_10731D00[];
extern "C" float sub_12B60(void *);
extern "C" void sub_137E0(Message *, int);
extern "C" void sub_11070(Reply *, Message *);
extern "C" void sub_11230(Node *, Clip *, float, float, float);

static inline void start(State *s, int step)
{
    s->step = step;
    s->first = 1;
    s->time = g_10731D00->f_b4;
}

static inline void send(Owner *self, Message *m, Reply *r, short kind)
{
    sub_137E0(m, 95);
    m->kind = kind;
    m->anim = self->unit->anim;
    m->on = 1;
    sub_11070(r, m);
}

extern "C" void sub_15D858(Owner *self)
{
    State *state = &self->state;
    bool first = state->first;
    state->first = 0;
    if (first) {
        Node *e = self->unit->anim;
        sub_11230(e, &e->model->clips[6], 0.0f, 1.0f, 0.1f);
        self->sent = 0;
    }
    float t = sub_12B60(self->node);
    if (self->sent == 0 && t > 15.0f) {
        Reply rb, ra;
        Message a, b;
        send(self, &a, &ra, 0);
        send(self, &b, &rb, 1);
        self->sent = 1;
    }
    if (sub_12B60(self->node) > 29.0f)
        start(state, 2);
}
