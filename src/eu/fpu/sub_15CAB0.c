/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015CAB0 (disc)
 * Extent   : 0x0015CAB0 .. 0x0015CD10 (608 bytes, 152 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008929B4, 0x008929B8, 0x008929C0, 0x008929C8, 0x008929D0,
 *            0x008929E8, 0x008929EC, 0x008929F0 (disc)
 * Uses the scalar square root, subtraction and selects in FPU.h.
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Names and layouts are provisional.
 */
#include "FPU.h"
#include "../text/actor.h"

typedef struct { char pad[8]; Handle handle; } Source;
typedef struct { char pad[0x1c8]; float gravity; char pad1cc[4]; float speed; } Thrower;
typedef struct { char pad[0x550]; Thrower *thrower; } Body;
typedef struct { char pad[16]; HandleRef link; } Held;
typedef struct { char pad[48]; Vec pos; } Node;
typedef struct { unsigned state; float start; _Bool fresh; } Stage;
typedef struct {
    char pad0[4];
    Node *node;
    char pad8[8];
    char *unit;
    char pad14[0x14];
    Stage stage;
    char pad34[12];
    Vec point;
    char pad50[4];
    unsigned short thrown;
} Action;

extern Held *sub_12960(unsigned long long, int);
extern _Bool sub_13C10(unsigned long long, int);

static inline void change_stage(Stage *p, unsigned state)
{
    if (p->state != state) {
        p->state = state;
        p->fresh = 1;
        p->start = g_10731D00.now;
    }
}

static inline Vec subtract(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}

static inline Vec scale_by(const Vec *d, float t)
{
    Vec r;
    r.x = d->x * t;
    r.y = d->y * t;
    r.z = d->z * t;
    r.w = d->w * t;
    return r;
}

static inline Vec add(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x + b->x;
    r.y = a->y + b->y;
    r.z = a->z + b->z;
    r.w = a->w + b->w;
    return r;
}

static inline void limit(Action *a, const Thrower *thrower)
{
    Vec d = subtract(&a->point, &a->node->pos);
    float square = d.x * d.x + d.y * d.y + d.z * d.z;
    float length = ppu_sqrt(square);
    float scale = 1.0f / length;
    float valid = ppu_fsub(square, 1.0e-30f);
    d.x = ppu_fsel(valid, d.x * scale, 1.0f);
    d.y = ppu_fsel(valid, d.y * scale, 0.0f);
    d.z = ppu_fsel(valid, d.z * scale, 0.0f);
    float g = thrower->gravity, speed = thrower->speed;
    float t = speed / g;
    float range = -g * (t * t) * 0.5f + speed;
    if (length > range) {
        Vec step = scale_by(&d, range);
        a->point = add(&step, &a->node->pos);
    }
}

static inline Entry *find_entry(const Handle *h)
{
    Word id = (*h & g_10027BF0) >> g_10027BD0;
    Word index = id & 0xffff;
    if (index <= g_1064FC80.last) {
        Entry *entry = &g_1064FC80.entries[index];
        int different = (int)((entry->id - id) | (id - entry->id)) >> 31;
        return (Entry *)((Word)entry & ~different);
    }
    return 0;
}

static inline int usable(Held *held)
{
    Entry *entry = find_entry(&held->link.v);
    return entry && entry->unit && sub_13C10((unsigned int)entry->unit, 185);
}

void sub_15CAB0(Action *a)
{
    Held *held = sub_12960((unsigned int)(a->unit + 8), 106);
    if (held && !a->thrown && usable(held)) {
        a->thrown = 1;
        limit(a, ((Body *)a->unit)->thrower);
        change_stage(&a->stage, 1);
    }
}
