/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011CF98 (disc)
 * Extent   : 0x0011CF98 .. 0x0011D058 (192 bytes, 48 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_11CC50`, at 0x0011CC50 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00891984 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Item {
    char pad_0[0x40];
    char *unit;
    char pad_44[0x20];
    unsigned int id;
    char pad_68[0x118];
};

struct Table {
    struct Item *items;
    char pad_4[0xC];
    unsigned int last;
};

extern struct Table g_1064FC80[];
extern void *sub_10550(char *);
extern int sub_113F0(void *);
extern void sub_11CC50(void *) __attribute__((visibility("hidden")));

static inline struct Item *find_item(unsigned int id)
{
    unsigned int i = id & 0xFFFF;
    struct Item *item;

    if (i > g_1064FC80->last)
        return 0;
    item = g_1064FC80->items + i;
    return (struct Item *)((unsigned int)item
            & ~((int)((item->id - id) | (id - item->id)) >> 31));
}

void sub_11CF98(unsigned int p0)
{
    struct Item *e = find_item(p0);
    if (e != 0) {
        void *v = sub_10550(e->unit + 0x54);
        if (sub_113F0(v) == 0x388)
            sub_11CC50(v);
    }
}
