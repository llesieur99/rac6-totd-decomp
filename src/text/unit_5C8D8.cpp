/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_5C8D8`: a leaf routine and four branches.
 * * `sub_5C998`: a leaf routine and one branch.
 * * `sub_5CA28`: a routine of two calls and two branches.
 * * `sub_5D8C8`: a routine of five calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5C8D8`
 * Address  : 0x0005C8D8 (disc)
 * Extent   : 0x0005C8D8 .. 0x0005C998 (192 bytes, 48 instructions)
 * Symbol   : `sub_5C998`
 * Address  : 0x0005C998
 * Extent   : 0x0005C998 .. 0x0005C9C0 (40 bytes, 10 instructions)
 * Symbol   : `sub_5CA28`
 * Address  : 0x0005CA28
 * Extent   : 0x0005CA28 .. 0x0005CAC8 (160 bytes, 40 instructions)
 * Symbol   : `sub_5D8C8`
 * Address  : 0x0005D8C8 (disc)
 * Extent   : 0x0005D8C8 .. 0x0005DA40 (376 bytes, 94 instructions)
 * Callee   : `sub_3AC08`, at 0x0003AC08 (disc)
 * Callee   : `sub_3AD80`, at 0x0003AD80 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4C8, 0x0088A4CC, 0x0088A4E8, 0x0088A500, 0x0088A514,
 *            0x0088A51C, 0x0088A520 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_5C8D8.cpp
 *
 * The source of `sub_5C8D8` and `sub_5D8C8` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Entry { unsigned id; float limit; };

struct S { char pad[36]; struct Entry *entries; char gap[120]; unsigned count; };

extern unsigned g_106755B0;

extern "C" unsigned sub_5C8D8(struct S *s)
{
    unsigned r = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = r >> 1;
    float x = (r >> 8) * 0x1p-24f;
    unsigned i;
    for (i=0;i<s->count;i++) {
        struct Entry *entry = &s->entries[i];
        if (x <= entry->limit) return entry->id;
    }
    return 7;
}

extern "C" void *sub_5C998(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x38;

    if (*(const int *)(entry + 0x8) == 1342)
        return *(void *const *)entry;
    return 0;
}

struct sub_5CA28_s0;

struct sub_5CA28_s1;

struct sub_5CA28_s0 {
    unsigned int f_0;
};

struct sub_5CA28_s1 {
    char pad_0[0x10];
    unsigned int f_10;
    char pad_14[0x6C];
    unsigned int f_80;
};

extern "C" unsigned char sub_3AC08(unsigned int);

extern "C" void sub_3AD80(void *, void *, int, int);

extern "C" void sub_5CA28(struct sub_5CA28_s1 *p0)
{
    if (p0->f_80 == 6 && sub_3AC08(p0->f_10) == 0) {
        unsigned int t3 = p0->f_10;
        unsigned int t2 = ((struct sub_5CA28_s0 *)&g_106755B0)->f_0;
        ((struct sub_5CA28_s0 *)&g_106755B0)->f_0 =
            ((((((struct sub_5CA28_s0 *)&g_106755B0)->f_0 * 0x343FD) + 0x270000) - 0x613D) >> 1);
        sub_3AD80((void *)t3, (void *)(0xBA
                - ((1 & ((((t2 * 0x343FD) + 0x270000) - 0x613D) >> 1))
                        ^ 1)), 0, 0);
    }
}

typedef unsigned int Word;

typedef struct { char data[32]; } Clip;

typedef struct { char pad[64]; Clip *clips; } Model;

typedef struct { char pad[84]; Model *model; } Entry_5D8C8;

typedef struct {
    char pad[20];
    Entry_5D8C8 *entry;
    char pad18[148];
    unsigned int f_ac;
    char padb0[1808];
    unsigned char f_7c0;
} Unit;

typedef struct { char pad[12]; float f_c; } Target;

typedef struct {
    Target *f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    float f_10;
} Info;

typedef struct { Word index; float start; unsigned char fresh; } Phase;

typedef struct {
    char pad[16];
    Unit *unit;
    Phase phase;
    Target *f_20;
    unsigned int f_24;
    char pad28[88];
    unsigned int f_80;
    unsigned int f_84;
    char pad88[24];
    unsigned int f_a0;
    float f_a4;
    float f_a8;
    unsigned int f_ac;
} Object;

extern struct { char pad[180]; float now; } g_10731D00;

extern "C" int sub_11840(Entry_5D8C8 *, int, int);

extern "C" void sub_11230(Entry_5D8C8 *, Clip *, float, float, float);

static inline void change(Phase *p, Word index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

extern "C" void sub_5D8C8(Object *self)
{
    Info *info = ((Info *)sub_5C998((const char *)self));
    self->f_24 = info->f_4;
    self->f_a0 = info->f_8;
    self->f_84 = info->f_c;
    self->f_20 = info->f_0;
    self->f_a8 = info->f_10;
    self->unit->f_7c0 = 1;
    Unit *u = self->unit;
    int idx = sub_11840(u->entry, 1, 0);
    sub_11230(u->entry, &u->entry->model->clips[idx], 0.0f, 0.5f, 0.05f);
    Word next = (*(Word *)&g_106755B0) * 214013u + 2531011u;
    (*(Word *)&g_106755B0) = next >> 1;
    self->f_ac = 0;
    self->f_a4 = (float)(next >> 8) * 5.9604645e-08f + 1.0f;
    if (self->unit->f_ac != 5 && self->unit->f_ac != 6)
        self->f_20->f_c = 0.0f;
    self->f_80 = ((unsigned int)sub_5C8D8((struct S *)self));
    sub_5CA28((struct sub_5CA28_s1 *)self);
    change(&self->phase, 0);
}
