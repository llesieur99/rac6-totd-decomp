/*
 * Target   : EU (BCES00052)
 * Address  : 0x001369A0 (disc)
 * Extent   : 0x001369A0 .. 0x00136B1C (380 bytes, 95 instructions)
 * Callee   : `sub_136620`, at 0x00136620 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_136648`, at 0x00136648 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_136510`, at 0x00136510 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008920FC, 0x00892104, 0x00892108 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor_bounds.h"

typedef unsigned int Word;
typedef struct { char data[32]; } Clip;
typedef struct { char pad[0x40]; Clip *clips; } Model;
typedef struct {
    char pad_0[0x30];
    BodyPosition pos;
    char pad_40[0x14];
    Model *model;
} Node;

typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Body *body;
    char pad_14[4];
    Word f_18[3];
    char pad_24[0x40 - 0x24];
    BodyPosition f_40;
    BodyPosition f_50;
    int f_60;
} Owner;

extern void sub_136620(unsigned long long) __attribute__((visibility("hidden")));
extern BodyPosition sub_13310(Word *);
extern BodyPosition sub_136648(unsigned long long, const BodyPosition *) __attribute__((visibility("hidden")));
extern int sub_10DC0(Node *);
extern int sub_136510(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_11230(Node *, Clip *, float, float, float);

static inline void play_index(Body *b, int index)
{
    if (index != -1) {
        Node *e = (Node *)b->moby;
        sub_11230(e, &e->model->clips[index], 0.0f, 1.0f, 0.1f);
    }
}

void sub_1369A0(Owner *o)
{
    Body *body = o->body;
    aim(body, &body->f_598, 1);
    sub_136620((Word)o);
    o->f_40 = o->node->pos;
    BodyPosition at = sub_13310(o->f_18);
    o->f_50 = sub_136648((Word)o, &at);
    o->f_60 = sub_10DC0(o->node);
    int idx = sub_136510((Word)o);
    play_index(o->body, idx);
}
