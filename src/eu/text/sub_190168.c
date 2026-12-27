/*
 * Target   : EU (BCES00052)
 * Address  : 0x00190168 (disc)
 * Extent   : 0x00190168 .. 0x00190248 (224 bytes, 56 instructions)
 * Callee   : `sub_13C40`, at 0x00013C40 (disc)
 * Callee   : `sub_10A40`, at 0x00010A40 (disc)
 * Callee   : `sub_18FA98`, at 0x0018FA98 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893A54 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

/* The 220-byte function is followed by a four-byte section alignment nop. */

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;

struct Unit {
    char pad_0[1472];
    Vec a[2];
    Vec b[2];
};

struct Entry {
    char pad_0[0x40];
    struct Unit *unit;
    char pad_44[0x20];
    unsigned int id;
    char pad_68[0x118];
};

struct EntryPool {
    struct Entry *entries;
    char pad_4[12];
    unsigned int last;
};

extern struct EntryPool g_1064FC80;
extern void sub_13C40(void);
extern void sub_10A40(int);
static inline struct Entry *find_entry(unsigned int id)
{
    unsigned int index = id & 0xFFFF;
    if (index <= g_1064FC80.last) {
        struct Entry *e = &g_1064FC80.entries[index];
        unsigned int v = e->id;
        int diff = (int)((v - id) | (id - v)) >> 31;
        return (struct Entry *)((unsigned int)e & ~diff);
    }
    return 0;
}
extern void sub_18FA98(Vec,Vec,struct Unit *) __attribute__((visibility("hidden")));
void sub_190168(unsigned id)
{
    struct Entry *e=find_entry(id);
    if (!e || !e->unit) return;
    struct Unit *u=e->unit;
    sub_13C40();
    sub_10A40(9);
    sub_18FA98(u->a[0],u->b[0],u);
    sub_18FA98(u->a[1],u->b[1],u);
}
