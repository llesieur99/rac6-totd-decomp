/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Six functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_1393C0`: a leaf routine.
 * * `sub_139548`: a routine of one call and one branch.
 * * `sub_139600`: a routine of two calls and four branches.
 * * `sub_139768`: a routine of five calls and three branches.
 * * `sub_1398A8`: a routine of two calls and two branches.
 * * `sub_139980`: a leaf routine and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1393C0`
 * Address  : 0x001393C0 (disc)
 * Extent   : 0x001393C0 .. 0x001393CC (12 bytes, 3 instructions)
 * Symbol   : `sub_139548`
 * Address  : 0x00139548 (disc)
 * Extent   : 0x00139548 .. 0x001395FC (180 bytes, 45 instructions)
 * Symbol   : `sub_139600`
 * Address  : 0x00139600 (disc)
 * Extent   : 0x00139600 .. 0x00139768 (360 bytes, 90 instructions)
 * Symbol   : `sub_139768`
 * Address  : 0x00139768 (disc)
 * Extent   : 0x00139768 .. 0x001398A8 (320 bytes, 80 instructions)
 * Symbol   : `sub_1398A8`
 * Address  : 0x001398A8 (disc)
 * Extent   : 0x001398A8 .. 0x00139980 (216 bytes, 54 instructions)
 * Symbol   : `sub_139980`
 * Address  : 0x00139980 (disc)
 * Extent   : 0x00139980 .. 0x001399D0 (80 bytes, 20 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_DBE10`, at 0x000DBE10 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089219C, 0x008921A8, 0x008921AC, 0x008921B0, 0x008921B4,
 *            0x008921B8, 0x008921BC, 0x008921C0, 0x008921C4,
 *            0x008921C8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_1393C0.cpp
 *
 * The source of `sub_139600` and `sub_139980` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Model {
    char pad_0[0x40];
    char *clips;
};

struct Entry {
    char pad_0[0x54];
    Model *model;
};

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Unit {
    char pad_0[0x14];
    Entry *entry;
};

struct Phase {
    unsigned int index;
    float start;
    bool fresh;
};

struct Action {
    char pad_0[0x10];
    Unit *unit;
    char pad_14[0x10];
    Phase phase;
    float delay;
    bool taken;
    bool turned;
    bool finished;
};

struct Clock {
    char pad_0[0xB4];
    float now;
};

extern unsigned int g_106755B0;
extern Clock g_10731D00;
extern char g_10731DA0[];

extern "C" {
void sub_11230(Entry *, char *, float, float, float);
bool sub_11330(Entry *);
bool sub_14000(char *, float *, float);
Vec sub_13310(const void *handle);
void sub_DBE10(Action *);
}

static inline void play(Entry *entry, int clip)
{
    sub_11230(entry, entry->model->clips + 32 * clip, 0.0f, 1.0f, 0.1f);
}

static inline bool entered(Phase *p)
{
    bool fresh = p->fresh;
    p->fresh = false;
    return fresh;
}

static inline void change(Phase *p, unsigned int index)
{
    p->index = index;
    p->fresh = true;
    p->start = g_10731D00.now;
}

static inline unsigned int next_random()
{
    unsigned int random = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = random >> 1;
    return random;
}

static inline float random_between(float low, float high)
{
    float unit = (next_random() >> 8) * (1.f / 16777216.f);
    return unit * (high - low) + low;
}

extern "C" void sub_1393C0(Action *a)
{
    a->finished = true;
}

extern "C" bool sub_139548(Action *a)
{
    Vec target = sub_13310((char *)a->unit + 600);
    Vec *position = (Vec *)((char *)a->unit->entry + 48);
    float x = target.x - position->x;
    float y = target.y - position->y;
    float z = target.z - position->z;
    return x * x + y * y + z * z < 70.0f;
}

extern "C" void sub_139600(Action *a)
{
    Phase *p = &a->phase;
    if (entered(p)) {
        play(a->unit->entry, 4);
        a->delay = 0.25f;
    } else if (sub_14000(g_10731DA0, &a->delay, 1.0f)) {
        float chance = random_between(0.0f, 1.0f);
        if (!a->taken && chance < 0.45f)
            change(p, 1);
        else
            change(p, 2);
    }
}

extern "C" void sub_139768(Action *a)
{
    Phase *p = &a->phase;
    if (entered(p)) {
        a->turned = true;
        if (sub_139548(a))
            play(a->unit->entry, 9);
        else
            play(a->unit->entry, 10);
    } else {
        sub_DBE10(a);
        if (sub_11330(a->unit->entry))
            change(p, 3);
    }
}

extern "C" void sub_1398A8(Action *a)
{
    Phase *p = &a->phase;
    if (entered(p)) {
        a->taken = true;
        play(a->unit->entry, 7);
    } else if (sub_11330(a->unit->entry)) {
        change(p, 0);
    }
}

extern "C" void sub_139980(Action *a)
{
    switch (a->phase.index) {
    case 0:
        sub_139600(a);
        break;
    case 1:
        sub_1398A8(a);
        break;
    case 2:
        sub_139768(a);
        break;
    case 3:
        sub_1393C0(a);
        break;
    }
}
