/*
 * Target   : EU (BCES00052)
 * Address  : 0x00180018 (disc)
 * Extent   : 0x00180018 .. 0x001800F4 (220 bytes, 55 instructions)
 * Callee   : `sub_17FE80`, at 0x0017FE80 (disc)
 * Callee   : `sub_BFE40`, at 0x000BFE40 (disc)
 * Callee   : `sub_116D0`, at 0x000116D0 (disc)
 * Global   : `g_101BAABC`, at 0x101BAABC (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893384 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Actor;

struct ActorTable {
    char pad[0x4c];
    void (*bind)(struct Actor *, void *);
};

struct Model {
    char pad0[0x68];
    unsigned int count;
};

struct Link {
    char pad0[0x54];
    struct Model *model;
    char pad58[0xc0];
    unsigned long long parts;
};

struct Mode {
    char pad0[0x78];
    unsigned int flags;
};

struct Actor {
    const struct ActorTable *table;
    char pad4[0x10];
    struct Link *link;
    char pad18[0x210];
    struct Mode mode;
    char pad2a4[0x21c];
    unsigned char f_4c0;
};

extern char g_101BAABC[];
extern void sub_17FE80(struct Actor *) __attribute__((visibility("hidden")));
extern void sub_BFE40(struct Actor *);
extern void sub_116D0(struct Link *, unsigned int, unsigned int);

static inline void clear(struct Mode *mode)
{
    mode->flags &= ~2u;
}

void sub_180018(struct Actor *actor)
{
    actor->table->bind(actor, g_101BAABC);
    sub_17FE80(actor);
    sub_BFE40(actor);
    clear(&actor->mode);
    actor->link->parts &= ~((((unsigned long long)1 << actor->link->model->count) - 1) << 1);
    sub_116D0(actor->link, 0, actor->link->model->count - 1);
    actor->f_4c0 = 0;
}
