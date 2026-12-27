/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017E3A0 (disc)
 * Extent   : 0x0017E3A0 .. 0x0017E480 (224 bytes, 56 instructions)
 * Callee   : `sub_17DD38`, at 0x0017DD38 (disc)
 * Callee   : `sub_BFE40`, at 0x000BFE40 (disc)
 * Callee   : `sub_116D0`, at 0x000116D0 (disc)
 * Global   : `g_101BA934`, at 0x101BA934 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008932C8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct Actor Actor;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { char pad_0[0x68]; int parts; } Model;
typedef struct {
    char pad_0[0x10];
    Vec turn;
    char pad_20[0x34];
    Model *model;
    char pad_58[0xc0];
    unsigned long long mask;
} Entry;
typedef struct {
    char pad_0[4];
    Entry *entry;
    char pad_8[0xa8];
    Vec turn;
} Grip;
typedef struct {
    char pad_0[0x4c];
    void (*bind)(Actor *, const void *);
} ActorTable;
struct Actor {
    const ActorTable *table;
    char pad_4[16];
    Entry *entry;
    char pad_18[0x290];
    int f_2a8;
    char pad_2ac[0x314];
    Grip grip;
    char pad_680[0x18];
    unsigned char gripping;
};

extern const char g_101BA934[];
extern void sub_17DD38(Actor *) __attribute__((visibility("hidden")));
extern void sub_BFE40(Actor *);
extern void sub_116D0(Entry *, int, int);

void sub_17E3A0(Actor *a)
{
    a->table->bind(a, g_101BA934);
    Grip *g = &a->grip;
    g->entry = a->entry;
    g->turn = a->entry->turn;
    sub_17DD38(a);
    a->gripping = 0;
    sub_BFE40(a);
    Entry *e = a->entry;
    e->mask &= ~(((1ULL << e->model->parts) - 1) << 1);
    sub_116D0(a->entry, 0, 7);
    a->f_2a8 = 16;
}
