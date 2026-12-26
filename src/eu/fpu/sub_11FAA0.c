/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011FAA0 (disc)
 * Extent   : 0x0011FAA0 .. 0x0011FE30 (912 bytes, 228 instructions)
 * Callee   : `sub_11F728`, at 0x0011F728 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_12DA0`, at 0x00012DA0 (disc)
 * Callee   : `sub_199BF0`, at 0x00199BF0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891A78, 0x00891A7C, 0x00891A88, 0x00891A8C,
 *            0x00891A90, 0x00891A94, 0x00891A98, 0x00891A9C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Not pure C evidence: the square roots, the subtractions and the selects are
 * the inline assembly of `FPU.h`.
 * `sub_11F728` is a two-instruction same-unit getter returning the pointer at
 * offset 0x10 of its argument.  It is declared `pure`, which reproduces the
 * compiler's intra-unit `ipa-pure-const` inference in a single-function build.
 */

#include "FPU.h"
#include "../text/move.h"

typedef struct { char data[32]; } Clip;
typedef struct {
    char pad_0[0x40];
    Clip *clips;
} Model;
typedef struct {
    char pad_0[0x10];
    Vec turn;
    Vec forward;
    Vec position;
    char pad_40[0x14];
    Model *model;
} Node;
typedef struct { unsigned long long v; } Reference;
typedef struct {
    char pad_0[0x14];
    Node *moby;
    char pad_18[0x240];
    Reference target;
} Unit;
typedef struct {
    unsigned int index;
    float start;
    unsigned char fresh;
} Phase;
typedef struct {
    char pad_0[0x5D0];
    Vec dir;
    char pad_5e0[0x178];
    unsigned int keys[3];
    int channel;
} Obj;
typedef struct {
    void *table;
    Node *node;
    char pad_8[8];
    Unit *unit;
    Phase phase;
    Vec target_pos;
    char pad_30[4];
    float threshold;
    int channel;
    unsigned char fired;
    unsigned char pending;
} Action;
typedef struct {
    Node *moby;
    char pad_4[0x58];
    int f_5c;
    char pad_60[4];
    int f_64;
    char pad_68[0x16];
    unsigned char f_7e;
    char pad_7f[1];
} __attribute__((aligned(16))) Effect;

extern struct { char pad_0[0xB4]; float now; } g_10731D00;
extern Obj *sub_11F728(Action *) __attribute__((visibility("hidden"), pure));
extern int sub_11840(Node *, int, int);
extern void sub_12DA0(Node *, Clip *, float, float, float);
extern unsigned char sub_199BF0(Obj *, unsigned int);
extern void sub_137E0(Effect *, int);
extern void sub_11070(unsigned int *, Effect *);
extern Vec sub_13310(unsigned long long);
extern Vec sub_11AC0(const Vec *, const Vec *);

static inline Vec normalize_vec(Vec v)
{
    float square = v.x * v.x + v.y * v.y + v.z * v.z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    Vec r;
    r.x = ppu_fsel(valid, v.x * scale, 1.0f);
    r.y = ppu_fsel(valid, v.y * scale, 0.0f);
    r.z = ppu_fsel(valid, v.z * scale, 0.0f);
    r.w = v.w;
    return r;
}

static inline void change(Phase *p, unsigned int index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

void sub_11FAA0(Action *a)
{
    Obj *obj = sub_11F728(a);
    _Bool ch = (obj->channel == 0);
    int clip;
    Vec turn, d, v;
    float len, t;

    obj->channel = ch;
    a->channel = ch;
    if (!ch)
        clip = sub_11840(a->node, 7, 0);
    else
        clip = sub_11840(a->node, 8, 0);

    sub_12DA0(a->node, &a->node->model->clips[clip], 0.0f, 1.0f, 0.05f);
    if (sub_199BF0(obj, a->channel)) {
        Effect fx;
        unsigned int key;
        sub_137E0(&fx, 1);
        fx.f_7e = 1;
        fx.f_5c = (a->channel == 0) ? 1 : 2;
        fx.moby = a->unit->moby;
        fx.f_64 = 1;
        sub_11070(&key, &fx);
        obj->keys[a->channel] = key;
    }

    a->fired = 0;
    a->pending = 0;
    a->target_pos = sub_13310((unsigned)&a->unit->target);
    d = vec_sub(&a->target_pos, &a->node->position);
    len = ppu_sqrt(d.x * d.x + d.y * d.y + d.z * d.z);
    t = (len - 1.0f) / 7.0f;
    t = ppu_fsel(ppu_fsub(t, 0.0f), t, 0.0f);
    t = ppu_fsel(ppu_fsub(t, 1.0f), 1.0f, t);
    a->threshold = t * 1.25f + 16.25f;
    turn = a->node->turn;
    v = sub_11AC0(&d, &turn);
    obj->dir = normalize_vec(v);
    change(&a->phase, 1);
}
