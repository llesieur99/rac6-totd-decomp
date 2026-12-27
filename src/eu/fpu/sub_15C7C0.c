/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015C7C0 (disc)
 * Extent   : 0x0015C7C0 .. 0x0015CAB0 (752 bytes, 188 instructions)
 * Callee   : `sub_15C5A8`, at 0x0015C5A8 (disc)
 * Callee   : `sub_15BC88`, at 0x0015BC88 (disc)
 * Callee   : `sub_15C088`, at 0x0015C088 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_D2818`, at 0x000D2818 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008929B4, 0x008929B8, 0x008929C0, 0x008929E0,
 *            0x008929E4 (disc)
 * Uses the scalar square root, subtraction and selects in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Names and layouts are provisional.
 */
#include "FPU.h"
#include "../text/move.h"

typedef struct { char data[32]; } Clip;
typedef struct { char pad[0x40]; Clip *clips; } Model;
typedef struct { char pad[0x54]; Model *model; } Entry;
typedef struct { char pad[0x14]; Entry *entry; char pad18[0x538]; void *target; } Unit;
typedef struct { char pad[16]; Vec turn, forward, position; } Node;
typedef struct { unsigned state; float start; _Bool fresh; } Phase;
typedef struct {
    char pad0[4];
    Node *node;
    char pad8[8];
    Unit *unit;
    char pad14[4];
    char handle[16];
    Phase phase;
    char pad34[12];
    Vec point;
    int clip;
} Action;

extern LOCAL void sub_15C5A8(unsigned long long);
extern LOCAL int sub_15BC88(unsigned long long);
extern LOCAL int sub_15C088(unsigned long long);
extern Vec sub_13310(unsigned long long);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern void sub_D2818(unsigned int, Vec *, const Vec *, int);
extern void sub_11230(Entry *, Clip *, float, float, float);

static inline _Bool take_fresh(Phase *p)
{
    _Bool fresh = p->fresh;
    p->fresh = 0;
    return fresh;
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

static inline void play(Unit *u, int clip, float blend)
{
    if (clip != -1)
        sub_11230(u->entry, &u->entry->model->clips[clip], 0.0f, 1.0f, blend);
}

void sub_15C7C0(Action *a)
{
    Phase *p;
    sub_15C5A8((unsigned int)a);
    p = &a->phase;
    switch (p->state) {
    case 0:
        if (take_fresh(p)) {
            int clip = sub_15BC88((unsigned int)a);
            if (clip != a->clip) {
                play(a->unit, clip, 0.25f);
                a->clip = clip;
            }
        }
        break;
    case 1:
        if (take_fresh(p)) {
            int clip = sub_15C088((unsigned int)a);
            if (clip != a->clip) {
                play(a->unit, clip, 0.1f);
                a->clip = clip;
            }
        }
        break;
    }
    {
        Vec aim;
        Vec at = sub_13310((unsigned int)a->handle);
        Vec turn, d = vec_sub(&at, &a->node->position);
        turn = a->node->turn;
        d = sub_11AC0(&d, &turn);
        normalize(&d);
        {
            void *target = a->unit->target;
            if (p->state == 1)
                aim = d;
            else
                aim = a->node->forward;
            sub_D2818((unsigned int)target, &a->point, &aim, 0);
        }
    }
}
