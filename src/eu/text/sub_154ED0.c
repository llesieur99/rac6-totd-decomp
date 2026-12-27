/*
 * Target   : EU (BCES00052)
 * Address  : 0x00154ED0 (disc)
 * Extent   : 0x00154ED0 .. 0x00155140 (624 bytes, 156 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_153DC8`, at 0x00153DC8 (disc)
 * Callee   : `sub_13F50`, at 0x00013F50 (disc)
 * Callee   : `sub_153C78`, at 0x00153C78 (disc)
 * Callee   : `sub_1BED70`, at 0x001BED70 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_154108`, at 0x00154108 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008927E8, 0x008927F4, 0x00892808, 0x00892834, 0x00892838,
 *            0x0089283C, 0x00892840, 0x00892844, 0x00892848 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "move.h"
typedef struct { unsigned long long v; } Reference;
typedef struct {
    char head[600];
    Reference target;
} Unit;
typedef struct {
    char pad0[16];
    Vec turn;
    Vec forward;
    Vec position;
} Node;
typedef struct { unsigned state; float start; unsigned char fresh; } Phase;
typedef struct {
    void *table;
    Node *node;
    char pad8[8];
    Unit *unit;
    Phase phase;
    char ref[16];
    Vec direction;
    char pad40[32];
    float timer, rate;
} Actor;

extern struct { char pad[180]; float time; } g_10731D00;
extern void sub_13F50(float *, float *, float);
extern unsigned char sub_14000(void *, float *, float);
extern char g_10731DA0[];
extern LOCAL void sub_153DC8(unsigned long long);
extern LOCAL unsigned long long sub_153C78(unsigned long long);
extern void sub_1BED70(unsigned long long);
extern void sub_103E0(void *, int);
extern LOCAL void sub_154108(unsigned long long, float, float, float);

/* Normalize xyz only. */
static inline Vec turn_about(Vec axis, float angle)
{
    float s, c;
    Vec q;
    sub_13F50(&s, &c, angle * 0.5f);
    q.x = axis.x * s;
    q.y = axis.y * s;
    q.z = axis.z * s;
    q.w = c;
    return q;
}

static inline Vec rotate(const Vec *v, const Vec *q)
{
    Vec r;
    float x = (q->y * v->z - q->z * v->y) + q->w * v->x;
    float y = (q->z * v->x - q->x * v->z) + q->w * v->y;
    float z = (q->x * v->y - q->y * v->x) + q->w * v->z;
    r.x = v->x + 2.0f * (q->y * z - q->z * y);
    r.y = v->y + 2.0f * (q->z * x - q->x * z);
    r.z = v->z + 2.0f * (q->x * y - q->y * x);
    r.w = v->w;
    return r;
}

static inline float dot(const Vec *a, Vec b)
{
    return a->x * b.x + a->y * b.y + a->z * b.z;
}

static inline void change(Phase *p, unsigned state)
{
    p->state = state;
    p->fresh = 1;
    p->start = g_10731D00.time;
}

void sub_154ED0(Actor *a)
{
    Phase *p = &a->phase;
    _Bool fresh = p->fresh;
    p->fresh = 0;
    if (fresh) {
        Vec q = turn_about(a->node->turn, 2.09439516f);
        a->direction = rotate(&a->direction, &q);
    }
    if (sub_14000(g_10731DA0, &a->timer, 1.0f)) {
        sub_153DC8((unsigned)a);
        a->timer = 0.0667f;
    }
    if (dot(&a->direction, a->node->forward) > 0.95f) {
        sub_1BED70(sub_153C78((unsigned)a));
        sub_103E0(a->ref, 0);
        change(p, 3);
    }
    sub_154108((unsigned)a, a->rate * 0.34906584f, 0.610865235f, 0.2617994f);
}
