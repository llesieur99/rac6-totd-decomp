/*
 * Target   : EU (BCES00052)
 * Address  : 0x001589E0 (disc)
 * Extent   : 0x001589E0 .. 0x00158D40 (864 bytes, 216 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_158190`, at 0x00158190 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008928E0, 0x008928E4, 0x008928F0, 0x008928F4, 0x008928F8,
 *            0x00892900, 0x0089290C, 0x00892910, 0x00892914, 0x00892918 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/move.h"

typedef struct { unsigned state; float start; unsigned char fresh; } Phase;
typedef struct { char gap[16]; Vec turn, forward, position; } Node;
typedef struct Object Object;
typedef struct { char pad[92]; void (*refresh)(Object *, int); } ObjectTable;
struct Object { ObjectTable *table; };
typedef struct {
    char pad[20];
    unsigned int f14;
    float f18;
    char pad1c[28];
    unsigned int f38;
} Setup;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Object *object;
    Phase phase;
    char ref[32];
    unsigned int f40;
    float f44;
    char pad48[4];
    float base;
    unsigned short count;
    char pad_52[6];
    float timer;
    unsigned int f5c;
} Owner;

extern struct { char pad[180]; float time; } g_10731D00;
extern char g_10731DA0[];
extern unsigned g_106755B0;
extern Vec sub_13310(void *);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern unsigned char sub_14000(void *, float *, float);
extern unsigned char sub_11330(Node *);
extern __attribute__((visibility("hidden"))) Setup *sub_158190(unsigned long long);

static inline void change(Phase *p, unsigned state)
{
    p->state = state;
    p->fresh = 1;
    p->start = g_10731D00.time;
}

static inline Vec make_vec(float x, float y, float z, float w)
{
    Vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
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

static inline float rand_unit(void)
{
    unsigned int r = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = r >> 1;
    return (float)(r >> 8) * 5.9604645e-08f;
}

static inline float jitter(float base)
{
    return base * (rand_unit() * 0.4f - 0.2f) + base;
}

static inline Vec rotate(Vec v, Vec axis)
{
    return sub_11AC0(&v, &axis);
}

void sub_1589E0(Owner *a)
{
    Phase *p = &a->phase;
    switch (p->state) {
    case 0: {
        Vec at = sub_13310(a->ref);
        Vec axis, d = vec_sub(&at, &a->node->position);
        axis = make_vec(0.0f, 1.0f, 0.0f, 0.0f);
        d = sub_11AC0(&d, &axis);
        normalize(&d);
        Vec f = a->node->forward;
        _Bool ready = d.x*f.x + d.y*f.y + d.z*f.z > 0.95f
            && sub_14000(g_10731DA0, &a->timer, 1.0f);
        if (ready)
            change(p, 1);
        break;
    }
    case 1:
        if (sub_11330(a->node)) {
            if (--a->count != 0) {
                a->timer = jitter(a->base);
                change(p, 0);
                a->object->table->refresh(a->object, 898);
                Setup *s = sub_158190((unsigned)a);
                a->f40 = s->f14;
                a->f44 = s->f18;
                a->f5c = s->f38;
            } else
                change(p, 2);
        }
        break;
    }
}
