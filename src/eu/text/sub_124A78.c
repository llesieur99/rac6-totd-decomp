/*
 * Target   : EU (BCES00052)
 * Address  : 0x00124A78 (disc)
 * Extent   : 0x00124A78 .. 0x00124BA8 (304 bytes, 76 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891C10, 0x00891C14, 0x00891C18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "move.h"

typedef struct { unsigned long long v; } Reference;
typedef struct Unit Unit;
typedef struct {
    char pad0[132];
    void (*reset)(Unit *);
} UnitTable;
struct Unit {
    UnitTable *table;
    char pad4[16];
    Body *body;
    char pad18[576];
    Reference target;
    char pad260[3004];
    float near, far;
};
typedef struct {
    char pad0[16];
    Unit *unit;
    char pad14[12];
    Vec goal;
    float range, height;
    unsigned char active;
} Action;

extern unsigned char sub_11190(unsigned long long);
extern Vec sub_13310(unsigned long long);



void sub_124A78(Action *a)
{
    a->active = 0;
    a->unit->table->reset(a->unit);
    a->range = 5.0f;
    Unit *u = a->unit;
    Reference *r = &u->target;
    if (u && sub_11190((unsigned)r)) {
        a->height = u->body->position.y;
        u->near = 20.0f;
        a->goal = sub_13310((unsigned)r);
        u->far = 200.0f;
    } else {
        a->height = 0.0f;
        a->goal = u->body->position;
    }
}
