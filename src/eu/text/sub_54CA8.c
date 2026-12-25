/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_54CA8`
 * Address  : 0x00054CA8 (disc)
 * Extent   : 0x00054CA8 .. 0x00054E88 (480 bytes, 120 instructions)
 * Callee   : `sub_13100`, at 0x00013100 (disc)
 * Callee   : `sub_11F30`, at 0x00011F30 (disc)
 * Callee   : `sub_53460`, at 0x00053460 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A144 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -ffunction-sections
 *
 * Turns towards the unit at 0x360: when the unit lies further than the limit
 * to one side of the facing, enters the state given for that side and
 * returns 1.  Names are provisional.
 */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

struct Node {
    char pad_0[0x30];
    Vec pos;
    char pad_40[0x24];
    unsigned int key;
    char pad_68[0x118];
};
struct Pool {
    struct Node *nodes;
    char pad_4[12];
    unsigned int last;
};
extern struct Pool g_1064FC80;

struct Body {
    char pad_0[0x30];
    Vec pos;
    char pad_40[0xa4];
    float yaw;
};
struct Self {
    char pad_0[0x14];
    struct Body *moby;
    char pad_18[0x348];
    unsigned int target;
    char pad_364[0x3fe];
    unsigned char state;
};

extern float sub_13100(float, float);
extern float sub_11F30(float);
extern void sub_53460(struct Self *, int) __attribute__((visibility("hidden")));

static inline struct Node *lookup(unsigned int key)
{
    unsigned int index = key & 0xFFFF;
    struct Node *node;
    if (index > g_1064FC80.last)
        return 0;
    node = &g_1064FC80.nodes[index];
    return (struct Node *)((unsigned int)node
        & ~((int)((node->key - key) | (key - node->key)) >> 31));
}

static inline Vec subtract(Vec a, const Vec *b)
{
    Vec d = { a.x - b->x, a.y - b->y, a.z - b->z, a.w - b->w };
    return d;
}

static inline float heading(Vec v)
{
    return sub_13100(v.x, v.z);
}

int sub_54CA8(struct Self *self, float limit, int one, int other)
{
    if (self->state != one && self->state != other) {
        struct Node *node = lookup(self->target);
        if (node) {
            Vec to = subtract(node->pos, &self->moby->pos);
            float turn = sub_11F30(heading(to) - self->moby->yaw);
            if (turn > limit) {
                sub_53460(self, other);
                return 1;
            }
            if (turn < -limit) {
                sub_53460(self, one);
                return 1;
            }
        }
    }
    return 0;
}
