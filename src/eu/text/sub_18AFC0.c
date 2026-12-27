/*
 * Target   : EU (BCES00052)
 * Address  : 0x0018AFC0 (disc)
 * Extent   : 0x0018AFC0 .. 0x0018B078 (184 bytes, 46 instructions)
 * Callee   : `sub_C0EA8`, at 0x000C0EA8 (disc)
 * Callee   : `sub_18ACA0`, at 0x0018ACA0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893814, 0x00893848 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct Actor Actor;
typedef struct {
    char pad_0[0x70];
    void (*f_70)(Actor *);
} ActorTable;
struct Actor {
    const ActorTable *table;
    char pad_4[0x864 - 4];
    float f_864;
    int f_868;
    int f_86c;
};

extern char g_10731DA0[];
extern void sub_C0EA8(Actor *);
extern void sub_18ACA0(Actor *) __attribute__((visibility("hidden")));
extern _Bool sub_14000(void *, float *, float);

void sub_18AFC0(Actor *a)
{
    sub_C0EA8(a);
    sub_18ACA0(a);
    if (a->f_86c && sub_14000(g_10731DA0, &a->f_864, 1.0f))
        a->table->f_70(a);
}
