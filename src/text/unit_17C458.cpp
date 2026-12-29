/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_17C458`: a routine of six calls and two branches.
 * * `sub_17C648`: a routine of six calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_17C458`
 * Address  : 0x0017C458 (disc)
 * Extent   : 0x0017C458 .. 0x0017C648 (496 bytes, 124 instructions)
 * Symbol   : `sub_17C648`
 * Address  : 0x0017C648 (disc)
 * Extent   : 0x0017C648 .. 0x0017C7A0 (344 bytes, 86 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `_ZN12QueryContextC1Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `_ZN12QueryContextD1Ev`, at 0x00011960 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893118, 0x0089319C, 0x008931D4, 0x008931DC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_17C458.cpp
 *
 * The source of `sub_17C458` and `sub_17C648` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec { float x, y, z, w; } __attribute__((aligned(16)));

struct Matrix { Vec row0, row1, row2, row3; };

struct Transform { Vec row0, row1, row2, row3; };

struct Part {
    char pad_0[0x240];
    int f_240;
    int index;
    char pad_248[8];
};

struct Table {
    Part *parts;
    char pad_4[8];
    unsigned char count;
};

struct Model {
    char pad_0[0x44];
    Table *table;
};

struct Moby {
    Transform transform;
    char pad_40[8];
    unsigned long long handle;
    char pad_50[4];
    Model *model;
    char pad_58[0x38];
    unsigned int id;
    char pad_94[4];
    Matrix *pose;
    char pad_9c[0x34];
    float scale;
};

struct Reaction {
    unsigned long long f_0;
    int f_8[4];
    float f_18;
    int f_1c;
    int f_20;
    unsigned int f_24;
    int f_28;
};

struct QueryContext {
    QueryContext(int, int, int);
    ~QueryContext();
    char pad_0[16];
    Moby *entry;
    unsigned int id;
    char pad_18[16];
};

struct Holder {
    char pad_0[0x14];
    Moby *moby;
};

extern "C" void sub_14250(Moby *);

extern "C" void sub_13F70(Matrix *, const Matrix *, const void *);

extern "C" void sub_BBAE8(Reaction *);

extern "C" void sub_B9DF8(const Vec *, float, QueryContext *, const Reaction *);

static inline bool part_used(const Table *table, unsigned int index)
{
    return table->parts[index].f_240 != -1;
}

static inline Part *find_part(const Table *table, unsigned int index)
{
    if (index < table->count && part_used(table, index))
        return &table->parts[index];
    return 0;
}

extern "C" void sub_17C458(Holder *self, float radius, float damage, unsigned int index)
{
    Moby *m = self->moby;
    Part *part = find_part(m->model->table, index);
    sub_14250(m);
    Matrix matrix = m->pose[part->index];
    float scale = m->scale;
    matrix.row3.x *= scale;
    matrix.row3.y *= scale;
    matrix.row3.z *= scale;
    m->transform.row0.w = 0.0f;
    m->transform.row1.w = 0.0f;
    m->transform.row2.w = 0.0f;
    m->transform.row3.w = 1.0f;
    sub_13F70(&matrix, &matrix, m);

    Vec position;
    position.x = matrix.row3.x;
    position.y = matrix.row3.y;
    position.z = matrix.row3.z;
    position.w = matrix.row3.w;
    Reaction reaction;
    sub_BBAE8(&reaction);
    reaction.f_18 = damage;
    reaction.f_1c = 1;
    reaction.f_0 = self->moby->handle;
    reaction.f_24 |= 2;
    QueryContext context(0, 0, 0);
    context.id = self->moby->id;
    context.entry = self->moby;
    sub_B9DF8(&position, radius, &context, &reaction);
}

struct Actor {
    char pad_0[0x14];
    void *entry;
    char pad_18[0xa58];
    unsigned int flags;
};

struct Key { unsigned int value; };

struct Request {
    void *entry;
    char pad_4[76];
    int f_50;
    char pad_54[8];
    int f_5c;
    char pad_60[4];
    int f_64;
    char pad_68[24];
} __attribute__((aligned(16)));

extern struct Settings { char pad[0xac0]; float speed; } g_101B9EE8;

extern "C" void sub_137E0(struct Request *, int);

extern "C" void sub_11070(struct Key *, struct Request *);

extern "C" void sub_17C648(struct Actor *a, float time)
{
    if (time > 13.5f && !(a->flags & 2)) {
        sub_17C458((Holder *)a, 3.5f, g_101B9EE8.speed, 3);
        sub_17C458((Holder *)a, 3.5f, g_101B9EE8.speed, 4);
        a->flags |= 2;
        struct Key two, one;
        struct Request first;
        sub_137E0(&first, 76);
        first.f_5c = 2;
        first.f_50 = 3;
        first.entry = a->entry;
        first.f_64 = 1;
        sub_11070(&one, &first);
        struct Request second;
        sub_137E0(&second, 76);
        second.f_5c = 1;
        second.f_64 = 1;
        second.f_50 = 4;
        second.entry = a->entry;
        sub_11070(&two, &second);
    }
}
