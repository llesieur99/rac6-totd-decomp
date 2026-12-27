/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017ED68 (disc)
 * Extent   : 0x0017ED68 .. 0x0017EE44 (220 bytes, 55 instructions)
 * Callee   : `sub_17EB60`, at 0x0017EB60 (disc)
 * Callee   : `sub_17E608`, at 0x0017E608 (disc)
 * Callee   : `sub_116D0`, at 0x000116D0 (disc)
 * Callee   : `sub_BFE40`, at 0x000BFE40 (disc)
 * Global   : `g_101BA8FC`, at 0x101BA8FC (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893340, 0x00893344 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Actor;

struct ActorTable {
    char pad[0x4c];
    void (*bind)(struct Actor *, void *);
};

struct Link {
    char pad0[0x54];
    struct Model *model;
    char pad58[0xc0];
    unsigned long long parts;
};

struct Model {
    char pad0[0x68];
    unsigned int count;
};

struct Actor {
    const struct ActorTable *table;
    char pad4[0x10];
    struct Link *link;
    char pad18[0x810];
    float f_828;
    unsigned char f_82c;
};

extern char g_101BA8FC[];
extern void sub_17EB60(struct Actor *) __attribute__((visibility("hidden")));
extern void sub_17E608(struct Actor *) __attribute__((visibility("hidden")));
extern void sub_116D0(struct Link *, unsigned int, unsigned int);
extern void sub_BFE40(struct Actor *);

void sub_17ED68(struct Actor *actor)
{
    actor->table->bind(actor, g_101BA8FC);
    sub_17EB60(actor);
    actor->f_828 *= 0.0174532925f;
    actor->f_82c = 0;
    sub_17E608(actor);
    actor->link->parts &= ~((((unsigned long long)1 << actor->link->model->count) - 1) << 1);
    sub_116D0(actor->link, 0, actor->link->model->count - 1);
    sub_BFE40(actor);
}
