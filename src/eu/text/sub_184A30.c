/*
 * Target   : EU (BCES00052)
 * Address  : 0x00184A30 (disc)
 * Extent   : 0x00184A30 .. 0x00184ADC (172 bytes, 43 instructions)
 * Callee   : `sub_184830`, at 0x00184830 (disc)
 * Callee   : `sub_184338`, at 0x00184338 (disc)
 * Callee   : `sub_BFE40`, at 0x000BFE40 (disc)
 * Callee   : `sub_10300`, at 0x00010300 (disc)
 * Global   : `g_101BA384`, at 0x101BA384 (disc)
 * Global   : `g_101D3AC0`, at 0x101D3AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008935A0, 0x00893614 (disc)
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
    char f_54[0x640 - 0x54];
    char f_640[0x921 - 0x640];
    _Bool f_921;
};
struct Shared {
    char pad_0[0xbc];
    int f_bc;
};

extern const char g_101BA384[];
extern struct Shared g_101D3AC0;
extern void sub_184830(Actor *) __attribute__((visibility("hidden")));
extern void sub_184338(Actor *) __attribute__((visibility("hidden")));
extern void sub_BFE40(Actor *);
extern void sub_10300(char *, char *);

void sub_184A30(Actor *a)
{
    a->table->bind(a, g_101BA384);
    sub_184830(a);
    sub_184338(a);
    a->f_921 = 1;
    sub_BFE40(a);
    sub_10300(a->f_54, a->f_640);
    g_101D3AC0.f_bc = 0;
    a->f_28 = 5;
}
