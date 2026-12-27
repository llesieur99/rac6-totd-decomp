/*
 * Target   : EU (BCES00052)
 * Address  : 0x001824D0 (disc)
 * Extent   : 0x001824D0 .. 0x00182584 (180 bytes, 45 instructions)
 * Callee   : `sub_1822D8`, at 0x001822D8 (disc)
 * Callee   : `sub_BFE40`, at 0x000BFE40 (disc)
 * Callee   : `sub_10300`, at 0x00010300 (disc)
 * Global   : `g_101BA50C`, at 0x101BA50C (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893520 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct Actor Actor;
typedef struct {
    char pad_0[0x4c];
    void (*bind)(Actor *, const void *);
} ActorTable;
struct Actor {
    const ActorTable *table;
    char pad_4[36];
    int f_28;
    char pad_2c[0x28];
    char f_54[0x208 - 0x54];
    char pad_208[0x250 - 0x208];
    int f_250;
    char pad_254[0x55c - 0x254];
    int f_55c;
    char pad_560[0x5c0 - 0x560];
    char f_5c0[0x880 - 0x5c0];
    _Bool f_880;
    char pad_881[0x894 - 0x881];
    int f_894;
};

extern const char g_101BA50C[];
extern void sub_1822D8(Actor *) __attribute__((visibility("hidden")));
extern void sub_BFE40(Actor *);
extern void sub_10300(char *, char *);

void sub_1824D0(Actor *a)
{
    a->table->bind(a, g_101BA50C);
    sub_1822D8(a);
    a->f_880 = a->f_894 == 1 || a->f_894 == 2;
    sub_BFE40(a);
    a->f_250 = a->f_55c;
    sub_10300(a->f_54, a->f_5c0);
    a->f_28 = 4;
}
