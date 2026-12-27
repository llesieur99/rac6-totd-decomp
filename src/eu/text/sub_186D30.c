/*
 * Target   : EU (BCES00052)
 * Address  : 0x00186D30 (disc)
 * Extent   : 0x00186D30 .. 0x00186DB8 (136 bytes, 34 instructions)
 * Callee   : `sub_186868`, at 0x00186868 (disc)
 * Callee   : `sub_186AE8`, at 0x00186AE8 (disc)
 * Global   : `g_101BAD24`, at 0x101BAD24 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008936D0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Actor;
struct Table { char pad[76]; void (*bind)(struct Actor *, const void *); };
struct Actor {
    struct Table *table;
    char pad[36];
    int mode;
    char gap[628];
    int f_2a0;
    char gap2[12];
    int f_2b0;
    char gap3[1340];
    unsigned state;
};
extern const char g_101BAD24[];
extern void sub_186868(struct Actor *) __attribute__((visibility("hidden")));
extern void sub_186AE8(struct Actor *, unsigned) __attribute__((visibility("hidden")));
void sub_186D30(struct Actor *a)
{
    a->table->bind(a,g_101BAD24);
    sub_186868(a);
    a->f_2b0 = 4;
    a->f_2a0 = 0;
    sub_186AE8(a,a->state);
    a->mode = 6;
}
