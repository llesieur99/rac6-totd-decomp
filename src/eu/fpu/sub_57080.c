/*
 * Target   : EU (BCES00052)
 * Address  : 0x00057080 (disc)
 * Extent   : 0x00057080 .. 0x000573B0 (816 bytes, 204 instructions)
 * Callee   : `sub_56FD8`, at 0x00056FD8 (disc)
 * Callee   : `sub_4DB18`, at 0x0004DB18 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_13350`, at 0x00013350 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10675410`, at 0x10675410 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A29C, 0x0088A2A0, 0x0088A2A4, 0x0088A2A8, 0x0088A2AC, 0x0088A2B0, 0x0088A2B4, 0x0088A2B8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Not pure C evidence: the square root, the subtraction and the selects are
 * the inline assembly of `FPU.h`.
 * The names of the types and fields are provisional.
 */
#include "FPU.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

struct Item {
    char pad_0[0x30];
    Vec position;
    void *f_40;
    char pad_44[0x20];
    unsigned int key;
    char pad_68[0x118];
};

struct Items {
    struct Item *items;
    char pad_4[0xC];
    unsigned int limit;
};

struct Info {
    char pad_0[0x68];
    unsigned int f_68;
};

struct Moby {
    char pad_0[0x30];
    Vec position;
    char pad_40[0x14];
    struct Info *f_54;
};

struct Actor;
struct Table {
    void (*f[7])(unsigned long long);
};

struct Actor {
    struct Table *table;
    char pad_4[0x10];
    struct Moby *moby;
    char pad_18[8];
    unsigned int target;
    int state;
};

struct Request {
    struct Moby *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x18];
};

extern struct Items g_1064FC80[];
extern Vec g_10675410;
extern void sub_56FD8(unsigned long long, int) __attribute__((visibility("hidden")));
extern void sub_4DB18(void *, struct Moby *);
extern void sub_137E0(struct Request *, int);
extern void sub_11070(int *, struct Request *);
extern void sub_13350(struct Moby *, Vec, float, int, unsigned int, int, long long,
                      long long, float, Vec *);

static inline struct Item *find_item(unsigned int key)
{
    unsigned int index = key & 0xFFFF;
    struct Item *item;

    if (index > g_1064FC80->limit)
        return 0;
    item = g_1064FC80->items + index;
    return (struct Item *)((unsigned int)item
            & ~((int)((item->key - key) | (key - item->key)) >> 31));
}

static inline Vec vec_sub(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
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

void sub_57080(struct Actor *self)
{
    struct Item *item;

    switch (self->state) {
    case 0:
        item = find_item(self->target);
        if (item)
            sub_4DB18(item->f_40, self->moby);
        sub_56FD8((unsigned int)self, 1);
        break;
    case 2: {
        Vec direction = g_10675410;
        struct Request request;
        int result;
        Vec point;

        item = find_item(self->target);
        if (!item) {
            direction.y = 10.0f;
        } else {
            direction = vec_sub(&self->moby->position, &item->position);
            normalize(&direction);
        }
        point = g_10675410;
        sub_137E0(&request, 49);
        request.moby = self->moby;
        request.f_64 = 1;
        sub_11070(&result, &request);
        sub_13350(self->moby, direction, 5.0f, 0, self->moby->f_54->f_68, -1,
                  0, 0, -1.0f, &point);
        self->table->f[6]((unsigned int)self);
        break;
    }
    }
}
