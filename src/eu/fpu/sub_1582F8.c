/*
 * Target   : EU (BCES00052)
 * Address  : 0x001582F8 (disc)
 * Extent   : 0x001582F8 .. 0x00158728 (1072 bytes, 268 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008928D4, 0x008928D8, 0x008928DC, 0x008928E0, 0x008928E4,
 *            0x008928E8, 0x008928EC, 0x008928F0 (disc)
 * Uses the scalar square root, subtraction and selects in FPU.h.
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
typedef struct {
    char pad0[16];
    Vec turn;
    Vec forward;
    Vec position;
} Node;
typedef struct {
    char pad0[4];
    Node *node;
    char pad8[24];
    Handle handle;
    char pad28[8];
    Vec position;
} Actor;

extern const Handle g_10027BF0;
extern const ShiftInfo g_10027BD0;
extern Pool g_1064FC80;
extern unsigned char sub_11190(Handle *);
extern Vec sub_11AC0(const Vec *, const Vec *);

static inline unsigned key_of(const Handle *h)
{
    return (h->v & g_10027BF0.v) >> g_10027BD0.shift;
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

static inline Vec along(const Vec *from, const Vec *d, float t)
{
    Vec r;
    r.x = d->x * t + from->x;
    r.y = d->y * t + from->y;
    r.z = d->z * t + from->z;
    r.w = d->w * t + from->w;
    return r;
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

void sub_1582F8(Actor *a)
{
    Handle *h = &a->handle;
    if (!sub_11190(h))
        return;
    Entry *n = lookup(key_of(h));
    if (!n)
        return;
    a->position = n->position;
    Vec *pos = &a->position;
    Vec turn, d = vec_sub(pos, &a->node->position);
    turn = a->node->turn;
    d = sub_11AC0(&d, &turn);
    normalize(&d);
    Part *part = n->object->table->part(n->object, 218);
    if (part) {
        Vec back = vec_scale(n->forward, part->length);
        pos->x -= back.x;
        pos->y -= back.y;
        pos->z -= back.z;
        pos->w -= back.w;
    }
    d = vec_sub(pos, &a->node->position);
    if (d.x * d.x + d.y * d.y + d.z * d.z > 10000.0f) {
        normalize(&d);
        a->position = along(&a->node->position, &d, 100.0f);
    }
}
