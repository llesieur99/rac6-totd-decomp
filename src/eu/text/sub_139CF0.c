/*
 * Target   : EU (BCES00052)
 * Address  : 0x00139CF0 (disc)
 * Extent   : 0x00139CF0 .. 0x00139EE0 (496 bytes, 124 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008921DC, 0x008921E4, 0x008921E8, 0x008921EC, 0x008921F0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "vec4.h"

typedef struct Owner Owner;
typedef struct {
    char pad[88];
    int (*select)(Owner *, int);
} Table;
struct Owner {
    Table *table;
};
typedef struct {
    char pad[16];
    Vec4 turn;
    char pad20[16];
    Vec4 position;
} Node;
typedef struct {
    char pad[4];
    Node *node;
    char pad8[8];
    Owner *owner;
    char pad14[0x80 - 0x14];
    Vec4 goal;
} State;

extern unsigned int g_106755B0;
extern Vec4 sub_11AC0(const Vec4 *, const Vec4 *);
extern _Bool sub_BEE18(Owner *, int, int);

static inline Vec4 subtract(const Vec4 *a, const Vec4 *b)
{
    return (Vec4){a->x - b->x, a->y - b->y, a->z - b->z, a->w - b->w};
}

static inline float rand_float(float lo, float hi)
{
    unsigned int next = g_106755B0 * 0x343FD + 0x269EC3;
    g_106755B0 = next >> 1;
    return (float)(next >> 8) * 5.9604645e-08f * (hi - lo) + lo;
}

int sub_139CF0(State *s)
{
    Vec4 turn, d;
    d = subtract(&s->goal, &s->node->position);
    turn = s->node->turn;
    d = sub_11AC0(&d, &turn);
    float sq = d.x * d.x + d.y * d.y + d.z * d.z;
    float r = rand_float(0.0f, 1.0f);
    if (sq < 0.01f) {
        int action = s->owner->table->select(s->owner, 18);
        if (r < 0.15f) {
            _Bool fail = 0;
            if (!sub_BEE18(s->owner, action, 1))
                fail = 1;
            return !fail;
        }
    }
    return 0;
}
