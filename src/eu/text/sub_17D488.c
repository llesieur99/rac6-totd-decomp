/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017D488 (disc)
 * Extent   : 0x0017D488 .. 0x0017D508 (128 bytes, 32 instructions)
 * Callee   : `sub_17CFB8`, at 0x0017CFB8 (disc)
 * Callee   : `sub_BFE40`, at 0x000BFE40 (disc)
 * Global   : `g_101BA464`, at 0x101BA464 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893258 (disc)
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
    char pad_2c[0x7cc];
    unsigned char f_7f8;
};

extern const char g_101BA464[];
extern void sub_17CFB8(Actor *) __attribute__((visibility("hidden")));
extern void sub_BFE40(Actor *);

void sub_17D488(Actor *a)
{
    a->table->bind(a, g_101BA464);
    sub_17CFB8(a);
    sub_BFE40(a);
    a->f_28 = 1;
    a->f_7f8 = 0;
}
