/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015FC60 (disc)
 * Extent   : 0x0015FC60 .. 0x00160020 (960 bytes, 240 instructions)
 * Callee   : `sub_CFB18`, at 0x000CFB18 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEAF8`, at 0x000BEAF8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892A5C, 0x00892A68, 0x00892A6C, 0x00892A7C, 0x00892A80, 0x00892A84, 0x00892A88, 0x00892A8C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned state; float start; unsigned char fresh; } Phase;
typedef struct { char gap[16]; Vec turn, forward, position; } Node;
typedef struct { char pad_0[600]; unsigned long long target; char pad_260[0x550 - 0x260]; int f_550; } Unit;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Unit *unit;
    char pad_14[12];
    char motion[128];
    Phase phase;
    int f_ac, f_b0;
    char pad_b4[16];
    float f_c4;
    char pad_c8[12];
    float f_d4;
    char pad_d8[16];
    int f_e8;
} Owner;

extern struct { char pad[180]; float time; } g_10731D00;
extern unsigned char sub_CFB18(void *);
extern Vec sub_13310(unsigned long long *);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern unsigned char sub_11190(unsigned long long *);
extern unsigned char sub_BEAF8(Unit *);

static inline void change(Phase *p, unsigned state)
{
    p->state = state;
    p->fresh = 1;
    p->start = g_10731D00.time;
}

static inline void next(Owner *a, Phase *p)
{
    change(p, a->f_b0 ? 4 : 6);
}

static inline void attack(Owner *a, Phase *p)
{
    change(p, a->f_e8 == 1 ? 3 : 5);
}

static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    v->x = ppu_fsel(valid, v->x * scale, 1.0f);
    v->y = ppu_fsel(valid, v->y * scale, 0.0f);
    v->z = ppu_fsel(valid, v->z * scale, 0.0f);
}

void sub_15FC60(Owner *a)
{
    Phase *p = &a->phase;
    switch (p->state) {
    case 0:
        change(p, 1);
        break;
    case 1: {
        unsigned long long *target = &a->unit->target;
        if (target && sub_11190(target))
            change(p, 2);
        if (sub_BEAF8(a->unit))
            attack(a, p);
        break;
    }
    case 2: {
        Vec at = sub_13310(&a->unit->target);
        Vec turn, d = vec_sub(&at, &a->node->position);
        turn = a->node->turn;
        d = sub_11AC0(&d, &turn);
        normalize(&d);
        Vec f = a->node->forward;
        if (d.x*f.x + d.y*f.y + d.z*f.z > 0.95f)
            attack(a, p);
        break;
    }
    case 3:
        if (ppu_fabs(a->f_c4 - a->f_d4) < 0.01f) {
            a->unit->f_550 = a->f_ac;
            next(a, p);
        }
        break;
    case 5:
        if (g_10731D00.time - p->start > 0.75f)
            next(a, p);
        break;
    case 4:
        if (sub_CFB18(a->motion))
            change(p, 6);
        break;
    }
}
