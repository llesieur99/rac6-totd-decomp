/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_181C10`
 * Address  : 0x00181C10 (disc)
 * Extent   : 0x00181C10 .. 0x00181DC8 (440 bytes, 110 instructions)
 * Callee   : `sub_181A10`, at 0x00181A10 (disc)
 * Callee   : `sub_105F0`, at 0x000105F0 (disc)
 * Callee   : `sub_11FE0`, at 0x00011FE0 (disc)
 * Callee   : `sub_12620`, at 0x00012620 (disc)
 * Callee   : `sub_12610`, at 0x00012610 (disc)
 * Callee   : `sub_CB490`, at 0x000CB490 (disc)
 * Callee   : `sub_117A0`, at 0x000117A0 (disc)
 * Global   : `g_101BAA14`, at 0x101BAA14 (disc)
 * Global   : `g_101D3978`, at 0x101D3978 (disc)
 * Global   : `g_1002AAA8`, at 0x1002AAA8 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893430, 0x00893434, 0x0089348C, 0x00893490, 0x00893494 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections -fno-rtti -fno-exceptions
 */

struct Actor;
struct Owner;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct {
    char pad_0[0x40];
    unsigned int f_40;
    char pad_44[4];
    unsigned long long handle;
} Effect;
typedef struct {
    char pad_0[0x68];
    int parts;
} Model;
typedef struct {
    char pad_0[0x54];
    Model *model;
    char pad_58[0xc];
    unsigned int f_64;
    char pad_68[0xb0];
    unsigned long long mask;
} Entry;
typedef struct {
    char pad_0[0x4c];
    void (*bind)(Owner *, const void *);
} ActorTable;
struct Owner {
    const ActorTable *table;
    char pad_4[16];
    Entry *entry;
    char pad_18[0x10];
    int f_28;
    char pad_2c[4];
    int f_30;
    char pad_34[0x540 - 0x34];
    int f_540;
};
struct Actor : Owner {};
struct Cache {
    unsigned short group;
    Effect *effect;
};

extern "C" {
extern const char g_101BAA14[];
extern struct Cache g_101D3978;
extern unsigned short g_1002AAA8;
extern const unsigned long long g_10027BF0;
extern const unsigned long long g_10027BD0;
extern void sub_181A10(Owner *) __attribute__((visibility("hidden")));
extern int sub_105F0(unsigned short);
extern unsigned short sub_11FE0(int);
extern void sub_12620(unsigned short, unsigned int);
extern Effect *sub_12610(Vec *, Vec *, int, int, int);
extern void sub_CB490(unsigned int, unsigned short);
extern void sub_117A0(void);

void sub_181C10(Actor *);
}

static inline unsigned long long kind(unsigned long long mask, unsigned long long shift, unsigned long long h)
{
    return (mask & h) >> shift;
}

void sub_181C10(Actor *a)
{
    Owner *owner = a;
    owner->table->bind(owner, g_101BAA14);
    a->f_30 |= 0x200;
    sub_181A10(owner);
    if (g_101D3978.group == g_1002AAA8 || !sub_105F0(g_101D3978.group)) {
        g_101D3978.group = sub_11FE0(32);
        g_101D3978.effect = 0;
    }
    sub_12620(g_101D3978.group, a->entry->f_64);
    if (!g_101D3978.effect) {
        Vec position, rotation[3];
        g_101D3978.effect = sub_12610(rotation, &position, 815, 0, 0);
        sub_CB490(g_101D3978.effect->f_40, g_101D3978.group);
    }
    owner->f_540 = kind(g_10027BF0, g_10027BD0, g_101D3978.effect->handle);
    Entry *e = a->entry;
    e->mask &= ~(((1ULL << e->model->parts) - 1) << 1);
    a->f_28 = 3;
    sub_117A0();
}
