/*
 * Target   : EU (BCES00052)
 * Address  : 0x00115A58 (disc)
 * Extent   : 0x00115A58 .. 0x00115D10 (696 bytes, 174 instructions)
 * Callee   : `sub_115210`, at 0x00115210 (disc)
 * Callee   : `sub_CC910`, at 0x000CC910 (disc)
 * Callee   : `sub_CC960`, at 0x000CC960 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891764, 0x00891768, 0x0089176C, 0x00891770, 0x00891774, 0x00891778, 0x0089177C, 0x00891780, 0x00891784, 0x00891788, 0x0089178C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { float x, y, z; } Triple;
typedef struct { char pad[452]; Triple first; char gap[4]; Triple second; } Mover;
typedef struct Unit Unit;
struct Table {
    char pad[116];
    void (*set)(Unit *, unsigned);
    int (*query78)(Unit *);
    int (*query7c)(Unit *);
};
struct Pair { Triple first, second; };
struct Unit {
    struct Table *table;
    char pad4[596]; unsigned long long target;
    char pad608[752]; Mover *mover;
    char pad1364[44]; struct Pair bounds[1];
    char pad1432[24]; int clip;
};
typedef struct {
    char pad[24]; float blend;
    char pad1c[12]; unsigned long long target;
    int anim; float time, rate, f3c, turn;
} Track;
typedef struct {
    char pad[16]; Unit *unit; int state; Track track;
    char pad60[8]; float time;
} Action;

extern unsigned g_106755B0;
extern int sub_115210(Unit *, int) __attribute__((visibility("hidden")));
extern void sub_CC910(Track *, Mover *, float, float, float);
extern void sub_CC960(Track *);

static inline void set(Triple *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}

static inline unsigned next_random(void)
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return g_106755B0;
}

static inline float fraction(void)
{
    return (next_random() >> 7) * (1.f / 16777216.f);
}

void sub_115A58(Action *a, int state)
{
    int clip = a->unit->table->query7c(a->unit);
    if (state == 1)
        clip = a->unit->table->query78(a->unit);
    _Bool same = a->state && a->unit->clip == clip;
    if (!same) {
        Unit *u = a->unit;
        Track *t;
        float turn;
        int anim;
        u->clip = clip;
        if (u->mover) {
            struct Pair *v = &u->bounds[clip];
            set(&u->mover->first, v->first.x, v->first.y, v->first.z);
            set(&u->mover->second, v->second.x, v->second.y, v->second.z);
        }
        u->table->set(u, clip);
        if (clip == 1)
            anim = sub_115210(a->unit, 4);
        else
            anim = sub_115210(a->unit, 2);
        if (next_random() & 1)
            turn = fraction() * 20.f - 30.f;
        else
            turn = fraction() * 20.f + 10.f;
        t = &a->track;
        sub_CC910(t, a->unit->mover, 0.f, 1.f, .05f);
        t->anim = anim;
        t->target = a->unit->target;
        t->time = a->time;
        t->rate = .1f;
        t->turn = turn * .017453292f;
        t->blend = .2f;
        sub_CC960(t);
        a->state = state;
    }
}
