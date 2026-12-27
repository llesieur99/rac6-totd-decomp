/*
 * Target   : EU (BCES00052)
 * Address  : 0x00157418 (disc)
 * Extent   : 0x00157418 .. 0x00157628 (528 bytes, 132 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_D2818`, at 0x000D2818 (disc)
 * Callee   : `sub_1571D8`, at 0x001571D8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892894, 0x00892898, 0x0089289C, 0x008928A0, 0x008928A4 (disc)
 * Uses the scalar square root, subtraction and selects in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "FPU.h"
#include "../text/move.h"

typedef struct { char gap[16]; Vec turn, forward, position; } Node;
typedef struct { char gap[272]; Node *node; } Mover;
typedef struct {
    char pad0[1360];
    Mover *body;
    char pad554[28];
    Vec point;
} Unit;
typedef struct { unsigned state; float start; unsigned char fresh; } Phase;
typedef struct {
    char gap[4];
    Node *node;
    char pad[8];
    Unit *unit;
    Phase phase;
} Owner;
extern struct { char pad[180]; float time; } g_10731D00;
extern Vec sub_11AC0(const Vec *, const Vec *);
extern void sub_D2818(unsigned int, Vec *, const Vec *, int);
extern LOCAL void sub_1571D8(unsigned long long);

static inline void change(Phase *p, unsigned state)
{
    p->state = state;
    p->fresh = 1;
    p->start = g_10731D00.time;
}

/* Normalize xyz only. */
static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    v->x = ppu_fsel(valid, v->x * scale, 1.0f);
    v->y = ppu_fsel(valid, v->y * scale, 0.0f);
    v->z = ppu_fsel(valid, v->z * scale, 0.0f);
}

static inline float distance_squared(const Vec *a, Vec b)
{
    float x = a->x - b.x, y = a->y - b.y, z = a->z - b.z;
    return x * x + y * y + z * z;
}

void sub_157418(Owner *a)
{
    Vec turn;
    Unit *u = a->unit;
    Vec point = u->point;
    Mover *body = u->body;
    if (body) {
        Node *node = body->node;
        Vec d = vec_sub(&point, &node->position);
        turn = node->turn;
        d = sub_11AC0(&d, &turn);
        normalize(&d);
        sub_D2818((unsigned)body, &point, &d, 1);
    }
    if (distance_squared(&a->node->position, a->unit->point) < 4.0f)
        change(&a->phase, 1);
    sub_1571D8((unsigned)a);
}
