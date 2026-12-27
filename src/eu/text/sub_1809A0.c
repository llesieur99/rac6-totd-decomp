/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_1809A0`
 * Address  : 0x001809A0 (disc)
 * Extent   : 0x001809A0 .. 0x00180BE8 (584 bytes, 146 instructions)
 * Callee   : `sub_1807B0`, at 0x001807B0 (disc)
 * Callee   : `sub_117A0`, at 0x000117A0 (disc)
 * Global   : `g_101BA81C`, at 0x101BA81C (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008933EC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */

typedef struct Actor Actor;
typedef struct { float x, y, z; } Triple;
typedef struct {
    char pad_0[0x6c];
    unsigned char *part;
} Model68;
typedef struct {
    char pad_0[0x68];
    int parts;
    unsigned char *bits;
} Model;
typedef struct {
    char pad_0[0x54];
    Model *model;
    char pad_58[0xc0];
    unsigned long long mask;
    char pad_120[0x50];
    _Bool f_170;
} Entry;
typedef struct {
    char pad_0[0x1c4];
    Triple a;
    char pad_1d0[4];
    Triple b;
} Target;
typedef struct {
    char pad_0[0x4c];
    void (*bind)(Actor *, const void *);
    char pad_50[0x24];
    void (*f_74)(Actor *, int);
} ActorTable;
struct Actor {
    const ActorTable *table;
    char pad_4[16];
    Entry *entry;
    char pad_18[0x10];
    int f_28;
    char pad_2c[4];
    int f_30;
    char pad_34[0x550 - 0x34];
    Target *target;
    char pad_554[0x598 - 0x554];
    struct Pair { Triple a, b; } pair;
    int f_5b0;
};

extern const char g_101BA81C[];
extern void sub_1807B0(Actor *) __attribute__((visibility("hidden")));
extern int sub_117A0(void);

static inline void set(Triple *to, float x, float y, float z)
{
    to->x = x;
    to->y = y;
    to->z = z;
}

static inline void show(Entry *e, int i)
{
    e->mask |= 1ULL << e->model->bits[i];
}

void sub_1809A0(Actor *a)
{
    a->table->bind(a, g_101BA81C);
    a->f_30 |= 0x200;
    sub_1807B0(a);
    a->f_5b0 = 1;
    if (a->target) {
        struct Pair *p = &a->pair;
        set(&a->target->a, p->a.x, p->a.y, p->a.z);
        set(&a->target->b, p->b.x, p->b.y, p->b.z);
    }
    a->table->f_74(a, 1);
    a->f_28 = 2;
    Entry *e = a->entry;
    e->mask &= ~(((1ULL << e->model->parts) - 1) << 1);
    if (!sub_117A0()) {
        show(a->entry, 4);
        show(a->entry, 5);
        show(a->entry, 6);
    } else {
        a->entry->f_170 = 1;
        show(a->entry, 0);
        show(a->entry, 1);
        show(a->entry, 2);
        show(a->entry, 3);
    }
}
