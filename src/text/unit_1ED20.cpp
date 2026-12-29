/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_1ED20`: a routine of seven calls and four branches.
 * * `sub_1EED8`: a routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1ED20`
 * Address  : 0x0001ED20
 * Extent   : 0x0001ED20 .. 0x0001EED8 (440 bytes, 110 instructions)
 * Symbol   : `sub_1EED8`
 * Address  : 0x0001EED8
 * Extent   : 0x0001EED8 .. 0x0001EF7C (164 bytes, 41 instructions)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Callee   : `sub_10630`, at 0x00010630 (disc)
 * Callee   : `sub_16188`, at 0x00016188 (disc)
 * Callee   : `sub_115D0`, at 0x000115D0 (disc)
 * Callee   : `sub_11A70`, at 0x00011A70 (disc)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_106752F0`, at 0x106752F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888350, 0x00888354, 0x00888358, 0x0088835C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_1ED20.cpp
 *
 * The source of `sub_1ED20` and `sub_1EED8` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Handle {
    unsigned long long v;
};

struct Clip {
    char data[32];
};

struct Model {
    char pad_0[0x40];
    Clip *clips;
    char pad_44[4];
    unsigned int f_48, f_4c;
};

struct Effect;

struct Moby {
    char pad_0[0x30];
    Vec pos;
    Effect *effect;
    char pad_44[4];
    Handle handle;
    unsigned short key;
    char pad_52[2];
    Model *model;
    char pad_58[0x28];
    unsigned int f_80, f_84, f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float scale;
};

/* The effects an owner keeps, and the time and state of each one. */
struct Item {
    Handle handle;
    char pad_8[4];
    float time;
    int f_10;
    unsigned char f_14, f_15;
};

struct List {
    char pad_0[4];
};

struct Holder {
    char pad_0[0x2C];
    List list;
};

struct Actor {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0xE0];
    unsigned int flags;
    char pad_fc[0x28C];
    Holder *holder;
};

struct Phase {
    char pad_0[0x10];
    Actor *actor;
    char pad_14[4];
    Handle effect;
};

extern char g_106752F0[];

extern "C" Moby *sub_11B70(int, int, Vec *, void *, float);
extern "C" void sub_10770(unsigned int, unsigned int, unsigned int);
extern "C" void sub_12980(unsigned int, unsigned int, unsigned int, unsigned int,
                          Moby *, Vec *, float, unsigned int);
extern "C" void sub_10630(Moby *, int);
extern "C" void sub_16188(Effect *);
extern "C" bool sub_115D0(List *, Handle *);
extern "C" Item *sub_11A70(List *);

static inline Vec zero()
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

extern "C" Handle sub_1ED20(Phase *p)
{
    Handle handle;
    Vec pos = zero();
    Moby *moby = sub_11B70(196, 1723, &pos, g_106752F0, 1.0f);

    if (moby->key != 0xFFFF) {
        sub_10770(moby->f_80, moby->f_84, moby->f_88);
        Model *model = moby->model;
        sub_12980(moby->f_80, model->f_48, moby->f_88, model->f_4c, moby, &moby->pos,
                  moby->scale, moby->f_98);
    }
    sub_10630(moby, 0);
    sub_16188(moby->effect);

    Holder *holder = p->actor->holder;
    List *list = &holder->list;
    if (holder) {
        handle = moby->handle;
        if (!sub_115D0(list, &handle)) {
            Item *item = sub_11A70(list);
            if (item) {
                item->handle = handle;
                item->f_10 = 0;
                item->f_14 = 2;
                item->f_15 = 0;
                item->time = 0.0f;
            }
        }
    }
    return moby->handle;
}

extern "C" int sub_14A48(Actor *, int);
extern "C" void sub_11230(Moby *, Clip *, float, float, float);

extern "C" void sub_1EED8(Phase *p)
{
    Actor *actor = p->actor;
    int clip = sub_14A48(actor, 90);
    if (clip != -1) {
        Moby *moby = actor->moby;
        sub_11230(moby, &moby->model->clips[clip], 0.0f, 1.0f, 0.05f);
    }
    p->actor->flags &= ~6u;
    p->effect = sub_1ED20(p);
}
