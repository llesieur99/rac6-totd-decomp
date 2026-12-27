/*
 * Target   : EU (BCES00052)
 * Address  : 0x00154B30 (disc)
 * Extent   : 0x00154B30 .. 0x00154E20 (752 bytes, 188 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_11F30`, at 0x00011F30 (disc)
 * Callee   : `sub_107C0`, at 0x000107C0 (disc)
 * Callee   : `sub_153C80`, at 0x00153C80 (disc)
 * Callee   : `sub_13100`, at 0x00013100 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008927F0, 0x008927F4, 0x008927FC, 0x00892800, 0x00892814,
 *            0x00892818, 0x0089281C, 0x00892828, 0x0089282C (disc)
 * Uses the scalar square root in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned long long v; } Handle;
typedef struct { unsigned long long shift; } ShiftInfo;
typedef struct Part { char pad[524]; float length; } Part;
typedef struct Object Object;
typedef struct { char pad[36]; Part *(*part)(Object *, int); } ObjectTable;
struct Object { ObjectTable *table; };
typedef struct {
    char pad0[16];
    Vec forward;
    char pad20[16];
    Vec position;
    Object *object;
    char pad44[32];
    unsigned key;
    char pad68[280];
} Entry;
typedef struct { Entry *entries; char pad[12]; unsigned last; } Pool;
typedef struct { char head[600]; Handle target; } Unit;
typedef struct {
    char pad0[16];
    Unit *unit;
    char pad14[60];
    float pitch, goal, velocity;
} Actor;

extern struct { char pad[164]; float step; } g_10731D00;
extern const Handle g_10027BF0;
extern const ShiftInfo g_10027BD0;
extern Pool g_1064FC80;
extern unsigned char sub_11190(Handle *);
extern float sub_11F30(float);
extern float sub_107C0(float, float, float *, float, float, float, float);
extern LOCAL Vec sub_153C80(unsigned long long);
extern float sub_13100(float, float);

static inline unsigned key_of(Handle h)
{
    return (h.v & g_10027BF0.v) >> g_10027BD0.shift;
}

static inline Entry *lookup(unsigned key)
{
    unsigned index = key & 65535;
    if (index > g_1064FC80.last)
        return 0;
    Entry *n = &g_1064FC80.entries[index];
    int mask = (int)((n->key - key) | (key - n->key)) >> 31;
    return (Entry *)((unsigned)n & ~mask);
}

static inline Vec vec_scale(Vec v, float s)
{
    Vec r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    r.w = v.w * s;
    return r;
}

static inline Vec vec_add(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x + b->x;
    r.y = a->y + b->y;
    r.z = a->z + b->z;
    r.w = a->w + b->w;
    return r;
}

static inline Vec vec_make(float x, float y, float z, float w)
{
    Vec r;
    r.x = x;
    r.y = y;
    r.z = z;
    r.w = w;
    return r;
}

static inline float pitch_of(Vec d)
{
    return sub_13100(d.y, ppu_sqrt(d.x * d.x + d.z * d.z));
}

static inline int differs(float from, float to)
{
    return 0.0002f < ppu_fabs(to - from);
}

void sub_154B30(Actor *a)
{
    a->goal = 0.0f;
    Handle *h = &a->unit->target;
    if (h && sub_11190(h)) {
        Entry *n = lookup(key_of(a->unit->target));
        Part *part = n->object->table->part(n->object, 218);
        if (part) {
            Vec back = vec_scale(n->forward, part->length);
            Vec at = vec_sub(&n->position, &back);
            Vec up = vec_make(0.0f, 0.5f, 0.0f, 0.0f);
            at = vec_add(&at, &up);
            Vec from = sub_153C80((unsigned)a);
            Vec d = vec_sub(&at, &from);
            a->goal = pitch_of(d);
        }
    }
    float pitch = a->pitch;
    if (differs(pitch, a->goal)) {
        float step = g_10731D00.step;
        float delta = sub_11F30(a->goal - pitch);
        float move = sub_107C0(0.0f, delta, &a->velocity, 6.28318548f,
                               6.28318548f, 3.14159274f, step);
        a->pitch = sub_11F30(pitch + move);
    }
}
