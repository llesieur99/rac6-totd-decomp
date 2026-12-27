/*
 * Target   : EU (BCES00052)
 * Address  : 0x0018B2A8 (disc)
 * Extent   : 0x0018B2A8 .. 0x0018B34C (164 bytes, 41 instructions)
 * Callee   : `sub_18B078`, at 0x0018B078 (disc)
 * Callee   : `sub_BFE40`, at 0x000BFE40 (disc)
 * Global   : `g_101BAAF4`, at 0x101BAAF4 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893890 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct Actor Actor;
typedef struct {
    char pad_0[0x4c];
    void (*bind)(Actor *, const void *);
} ActorTable;
typedef struct {
    char pad_0[0x68];
    unsigned int flags;
} Moby;
struct Actor {
    const ActorTable *table;
    char pad_4[0x10];
    Moby *moby;
    char pad_18[0x10];
    int f_28;
    char pad_2c[0x864 - 0x2c];
    float f_864;
    unsigned char f_868;
    char pad_869[3];
    int f_86c;
};

extern const char g_101BAAF4[];
extern void sub_18B078(Actor *) __attribute__((visibility("hidden")));
extern void sub_BFE40(Actor *);

void sub_18B2A8(Actor *a)
{
    a->table->bind(a, g_101BAAF4);
    sub_18B078(a);
    sub_BFE40(a);
    a->f_28 = 9;
    if (a->f_868)
        a->moby->flags |= 0x8000;
    a->f_864 = 30.0f;
    a->f_86c = 0;
}
