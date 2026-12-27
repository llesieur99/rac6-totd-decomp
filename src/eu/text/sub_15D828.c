/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015D828 (disc)
 * Extent   : 0x0015D828 .. 0x0015D9A8 (384 bytes, 96 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008929FC, 0x00892A08, 0x00892A0C, 0x00892A18, 0x00892A1C, 0x00892A20 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "move.h"

typedef struct {
    unsigned int step;
    float time;
    _Bool first;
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
extern float sub_12B60(void *);
extern void sub_137E0(Message *, int);
extern void sub_11070(Reply *, Message *);
extern void sub_11230(Node *, Clip *, float, float, float);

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

void sub_15D828(Owner *self)
{
    State *state = &self->state;
    _Bool first = state->first;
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
