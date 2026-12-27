/*
 * Target   : EU (BCES00052)
 * Address  : 0x00178080 (disc)
 * Extent   : 0x00178080 .. 0x0017813C (188 bytes, 47 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089304C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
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

void sub_178080(Shot *s)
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
