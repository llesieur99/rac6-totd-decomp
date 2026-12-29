/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * 19 functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_B9BC0`: a routine of one call and three branches.
 * * `sub_B9C40`: a leaf routine.
 * * `sub_B9C50`: a routine of one call.
 * * `sub_B9CA8`: a routine of one call and one branch.
 * * `sub_B9D08`: a routine of two calls.
 * * `sub_B9DF8`: a routine of three calls and one branch.
 * * `sub_B9F20`: a routine of three calls and one branch.
 * * `sub_BA028`: a routine of two calls.
 * * `sub_BA108`: a routine of 15 calls and 21 branches.
 * * `sub_BA568`: a routine of two calls.
 * * `sub_BA5B8`: a routine of two calls and one branch.
 * * `sub_BA620`: a routine of two calls and one branch.
 * * `sub_BA688`: a routine of two calls and one branch.
 * * `sub_BA6F0`: a routine of nine calls and three branches.
 * * `sub_BA900`: a routine of eight calls and three branches.
 * * `sub_BAAE8`: a routine of seven calls and 12 branches.
 * * `sub_BAD10`: a routine of three calls and two branches.
 * * `sub_BADC0`: a routine of three calls and one branch.
 * * `sub_BAE48`: a routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x000B9BC0
 * Extent   : 0x000B9BC0 .. 0x000B9C40 (128 bytes)
 * Symbol   : `_GLOBAL__I_g_101CC3B0`
 * Address  : 0x000B9C40
 * Extent   : 0x000B9C40 .. 0x000B9C50 (16 bytes)
 * Symbol   : `sub_B9C50`
 * Address  : 0x000B9C50
 * Extent   : 0x000B9C50 .. 0x000B9CA4 (84 bytes)
 * Symbol   : `sub_B9CA8`
 * Address  : 0x000B9CA8
 * Extent   : 0x000B9CA8 .. 0x000B9D04 (92 bytes, 23 instructions)
 * Symbol   : `sub_B9D08`
 * Address  : 0x000B9D08
 * Extent   : 0x000B9D08 .. 0x000B9DF4 (236 bytes, 59 instructions)
 * Symbol   : `sub_B9DF8`
 * Address  : 0x000B9DF8
 * Extent   : 0x000B9DF8 .. 0x000B9F20 (296 bytes, 74 instructions)
 * Symbol   : `sub_B9F20`
 * Address  : 0x000B9F20
 * Extent   : 0x000B9F20 .. 0x000BA028 (264 bytes, 66 instructions)
 * Symbol   : `sub_BA028`
 * Address  : 0x000BA028
 * Extent   : 0x000BA028 .. 0x000BA108 (224 bytes, 56 instructions)
 * Symbol   : `sub_BA108`
 * Address  : 0x000BA108
 * Extent   : 0x000BA108 .. 0x000BA568 (1120 bytes, 280 instructions)
 * Symbol   : `sub_BA568`
 * Address  : 0x000BA568
 * Extent   : 0x000BA568 .. 0x000BA5B4 (76 bytes, 19 instructions)
 * Symbol   : `sub_BA5B8`
 * Address  : 0x000BA5B8 (disc)
 * Extent   : 0x000BA5B8 .. 0x000BA61C (100 bytes, 25 instructions)
 * Symbol   : `sub_BA620`
 * Address  : 0x000BA620 (disc)
 * Extent   : 0x000BA620 .. 0x000BA684 (100 bytes, 25 instructions)
 * Symbol   : `sub_BA688`
 * Address  : 0x000BA688 (disc)
 * Extent   : 0x000BA688 .. 0x000BA6EC (100 bytes, 25 instructions)
 * Symbol   : `sub_BA6F0`
 * Address  : 0x000BA6F0
 * Extent   : 0x000BA6F0 .. 0x000BA900 (528 bytes, 132 instructions)
 * Symbol   : `sub_BA900`
 * Address  : 0x000BA900
 * Extent   : 0x000BA900 .. 0x000BAAE8 (488 bytes, 122 instructions)
 * Symbol   : `sub_BAAE8`
 * Address  : 0x000BAAE8
 * Extent   : 0x000BAAE8 .. 0x000BAD10 (552 bytes, 138 instructions)
 * Symbol   : `sub_BAD10`
 * Address  : 0x000BAD10
 * Extent   : 0x000BAD10 .. 0x000BADBC (172 bytes, 43 instructions)
 * Symbol   : `sub_BADC0`
 * Address  : 0x000BADC0
 * Extent   : 0x000BADC0 .. 0x000BAE44 (132 bytes, 33 instructions)
 * Symbol   : `sub_BAE48`
 * Address  : 0x000BAE48
 * Extent   : 0x000BAE48 .. 0x000BAED8 (144 bytes, 36 instructions)
 * Callee   : `_ZN6ParamsC1Ev`, at 0x000BBAE8 (disc)
 * Callee   : `sub_827F38`, at 0x00827F38 (disc)
 * Callee   : `sub_13040`, at 0x00013040 (disc)
 * Callee   : `sub_12190`, at 0x00012190 (disc)
 * Callee   : `sub_13EF0`, at 0x00013EF0 (disc)
 * Callee   : `sub_10F90`, at 0x00010F90 (disc)
 * Callee   : `sub_13160`, at 0x00013160 (disc)
 * Callee   : `sub_11A50`, at 0x00011A50 (disc)
 * Callee   : `sub_BC750`, at 0x000BC750 (disc)
 * Callee   : `sub_10710`, at 0x00010710 (disc)
 * Callee   : `memcpy`, at 0x00012BB0 (disc)
 * Callee   : `sub_13560`, at 0x00013560 (disc)
 * Callee   : `sub_12710`, at 0x00012710 (disc)
 * Callee   : `sub_BB6D8`, at 0x000BB6D8 (disc)
 * Callee   : `sub_112F0`, at 0x000112F0 (disc)
 * Callee   : `sub_113B0`, at 0x000113B0 (disc)
 * Callee   : `sub_11DE0`, at 0x00011DE0 (disc)
 * Callee   : `sub_10460`, at 0x00010460 (disc)
 * Callee   : `sub_11870`, at 0x00011870 (disc)
 * Callee   : `sub_11CD0`, at 0x00011CD0 (disc)
 * Callee   : `sub_121B0`, at 0x000121B0 (disc)
 * Callee   : `sub_13710`, at 0x00013710 (disc)
 * Callee   : `sub_13DC0`, at 0x00013DC0 (disc)
 * Callee   : `sub_14220`, at 0x00014220 (disc)
 * Callee   : `sub_BB1F8`, at 0x000BB1F8 (disc)
 * Callee   : `sub_11A00`, at 0x00011A00 (disc)
 * Callee   : `sub_13720`, at 0x00013720 (disc)
 * Callee   : `sub_14040`, at 0x00014040 (disc)
 * Callee   : `sub_12BB0`, at 0x00012BB0 (disc)
 * Global   : `g_100607F8`, at 0x100607F8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10063C68`, at 0x10063C68 (disc)
 * Global   : `g_10475380`, at 0x10475380 (disc)
 * Global   : `g_104E5480`, at 0x104E5480 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890098, 0x0089009C, 0x008900A0, 0x008900A4,
 *            0x008900A8, 0x008900AC, 0x008900B0, 0x008900B4,
 *            0x008900B8 (disc)
 * BSS      : `g_101CC3B0`, at 0x101CC3B0 (disc), 28688 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_B9BC0.cpp
 *
 * The source of `sub_B9BC0`, `sub_B9C40`, `sub_B9C50`, `sub_B9CA8`,
 * `sub_B9D08`, `sub_B9DF8`, `sub_B9F20`, `sub_BA028`, `sub_BA108`,
 * `sub_BA568`, `sub_BA5B8`, `sub_BA620`, `sub_BA688`, `sub_BA6F0`,
 * `sub_BA900`, `sub_BAAE8`, `sub_BAD10`, `sub_BADC0` and `sub_BAE48` is by
 * cadelass, who wrote it from the European build, BCES00052 v01.00, and
 * matched it there.  Here it has the disc's addresses, and callers and
 * callees stand in one file and share their types.  The names, the types
 * and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

typedef unsigned long long Handle;

/* What the caller asks for.  It has a constructor, so a copy leaves out the
 * four bytes after its last field: 44 are copied, not 48. */
struct Params {
    Handle owner;
    unsigned int flags;
    Handle others[3];
    float amount;

    Params();
};

struct Key {
    unsigned int value;
};

/* A query under way: where it was asked, how, and what it found. */
struct Item {
    Params params;
    Key key;
    Vec a;
    Vec b;
    float radius;
    int type;
};

struct Pool {
    Item items[256];
    unsigned int count;
};

struct Clock {
    char pad_0[0xD0];
    unsigned int frame;
};

struct Result {
    void *first;
};

/* What a query takes: the objects to leave out and where the hits go. */
struct Source {
    int f_0;
    Result *result;
};

extern unsigned int g_100607F8;
extern Clock g_10731D00;

extern "C" void sub_827F38(unsigned long long, int, int);
extern "C" Key sub_13040(const Vec *, const Vec *, float, Source *);
extern "C" Result *sub_12190(void);
extern "C" Key sub_13EF0(const Vec *, float, Source *);
extern "C" Key sub_10F90(const Vec *, const Vec *, float, Source *);
extern "C" Key sub_13160(const Vec *, const Vec *, Source *);

Pool g_101CC3B0;

extern "C" void sub_B9C50(void)
{
    sub_827F38((unsigned int)&g_101CC3B0, 0, 0x7000);
    g_101CC3B0.count = 0;
    g_100607F8 = g_10731D00.frame;
}

extern "C" Item *sub_B9CA8(void)
{
    if (g_10731D00.frame < g_100607F8)
        sub_B9C50();
    return &g_101CC3B0.items[g_101CC3B0.count++];
}

static inline Vec make_vec(float x, float y, float z, float w)
{
    Vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

extern "C" void sub_B9D08(const Vec *a, const Vec *b, float radius, Source *source,
                          const Params *params)
{
    Item *item = sub_B9CA8();
    item->params = *params;
    item->a = *a;
    item->b = *b;
    item->radius = radius;
    item->type = 4;
    item->key = sub_13040(a, b, radius, source);
}

extern "C" void sub_B9DF8(const Vec *a, float radius, Source *source, const Params *params)
{
    if (source->result == 0)
        source->result = sub_12190();
    Item *item = sub_B9CA8();
    item->params = *params;
    item->a = *a;
    item->b = make_vec(0.0f, 0.0f, 0.0f, 0.0f);
    item->radius = radius;
    item->type = 2;
    item->key = sub_13EF0(a, radius, source);
}

extern "C" void sub_B9F20(const Vec *a, const Vec *b, float radius, Source *source,
                          const Params *params)
{
    if (source->result == 0)
        source->result = sub_12190();
    Item *item = sub_B9CA8();
    item->params = *params;
    item->a = *a;
    item->b = *b;
    item->radius = radius;
    item->type = 3;
    item->key = sub_10F90(a, b, radius, source);
}

extern "C" void sub_BA028(const Vec *a, const Vec *b, Source *source, const Params *params)
{
    Item *item = sub_B9CA8();
    item->params = *params;
    item->a = *a;
    item->b = *b;
    item->radius = 0.0f;
    item->type = 1;
    item->key = sub_13160(a, b, source);
}

struct Unit;

struct Model;

union Matrix;

struct Entry {
    Vec f_0, f_10;
    Vec f_20;
    Vec f_30;
    Unit *unit;
    char pad_44[0x10];
    Model *model;
    unsigned int parent;
    char pad_5c[4];
    float f_60;
    unsigned int f_64;
    unsigned int flags;
    char pad_6c[4];
    Vec f_70;
    char pad_80[0x18];
    Matrix *matrices;
    char pad_9c[0x34];
    float scale;
    char pad_d4[0x3C];
    float f_110;
    char pad_114[0x38];
    float f_14c;
    char pad_150[0x30];
};

struct Unit {
    char *vtable;
    char pad_4[4];
    char queue[12];
    Entry *moby;
};

struct Request {
    Handle owner;
    unsigned int flags;
    char pad_c[4];
    Handle others[3];
    float amount;
    unsigned int kind;
    int level;
    unsigned int options;
    float duration;
    char pad_3c[4];
    Vec f_40, f_50, f_60, f_70;
};

struct Message {
    unsigned int pad_0;
    Message *next;
    char pad_8[8];
    Request request;
    float value;
};

struct Target;

struct ShiftInfo {
    int pad;
    int shift;
};

struct EntryPool {
    Entry *entries;
    char pad_4[12];
    unsigned int last;
};

extern const Handle g_10027BE0;

extern const ShiftInfo g_10027BC0;

extern EntryPool g_1064FC80;

extern "C" Target *sub_11A50(Unit *, int);

extern "C" void sub_BC750(Target *, Request *);

extern "C" Message *sub_10710(int);

extern "C" void sub_13560(char *, Message *);

extern "C" float sub_12710(Request *, int, int);

static inline unsigned int extract_bits(Handle h, int shift, Handle mask)
{
    return (h & mask) >> shift;
}

static inline Entry *lookup(Handle h)
{
    unsigned int id = extract_bits(h, g_10027BC0.shift, g_10027BE0);
    unsigned int index = id & 0xFFFF;
    if (index <= g_1064FC80.last) {
        Entry *e = &g_1064FC80.entries[index];
        unsigned int v = e->f_64;
        int different = (int)((v - id) | (id - v)) >> 31;
        return (Entry *)((unsigned int)e & ~different);
    }
    return 0;
}

static inline Unit *resolve(Handle h)
{
    Entry *e = lookup(h);
    return e ? e->unit : 0;
}

static inline void deliver(Unit *u, Message *m)
{
    u->moby->flags |= 0x04000000;
    sub_13560(u->queue, m);
}

static inline void send_value(Unit *u, Request *p, float value)
{
    Message *m = sub_10710(106);
    m->request = *p;
    m->value = value;
    deliver(u, m);
}

extern "C" bool sub_BA108(Request *p)
{
    Unit *a, *b, *c, *owner;
    float value;

    if (!p->kind)
        return false;

    a = resolve(p->others[0]);
    b = resolve(p->others[1]);
    c = resolve(p->others[2]);
    owner = resolve(p->owner);
    if (owner) {
        Target *target = sub_11A50(owner, 108);
        if (target)
            sub_BC750(target, p);
        if (!p->kind)
            return false;
        if (!(p->flags & 0x7E)) {
            Message *m = sub_10710(105);
            m->request = *p;
            deliver(owner, m);
        }
    }
    if (a == b)
        b = 0;
    else if (a == c || b == c)
        c = 0;

    value = sub_12710(p, 0, 0);
    if (a)
        send_value(a, p, value);
    if (b)
        send_value(b, p, value);
    if (c)
        send_value(c, p, value);
    return true;
}

struct Iterator {
    unsigned int words[4];
};

extern "C" void sub_BB6D8(Request *, void *, const Params *);
extern "C" bool sub_112F0(void *, void *, float, Result *);
extern "C" bool sub_113B0(void *, void *, float, Result *);
extern "C" bool sub_11DE0(void *, void *, Result *);
extern "C" void sub_11CD0(Iterator *);
extern "C" void sub_10460(Iterator *, void *);
extern "C" void sub_13710(Iterator *, int, int);
extern "C" Entry *sub_14220(Iterator *);
extern "C" Entry *sub_11870(Iterator *);
extern "C" void sub_13DC0(Iterator *);
extern "C" void sub_BB1F8(Request *, Entry *, const Vec *, const Params *);
extern "C" void sub_121B0(Vec *, const Vec *, const Vec *, const Vec *);

extern "C" bool sub_BA568(void *hit, const Params *params)
{
    Request request;
    sub_BB6D8(&request, hit, params);
    return sub_BA108(&request);
}

extern "C" bool sub_BA5B8(void *a, void *b, float radius, Result *result, const Params *params)
{
    bool found = false;
    if (sub_112F0(a, b, radius, result))
        found = sub_BA568(result->first, params);
    return found;
}

extern "C" bool sub_BA620(void *a, void *b, float radius, Result *result, const Params *params)
{
    bool found = false;
    if (sub_113B0(a, b, radius, result))
        found = sub_BA568(result->first, params);
    return found;
}

extern "C" bool sub_BA688(void *a, void *b, Result *result, const Params *params)
{
    bool found = false;
    if (sub_11DE0(a, b, result))
        found = sub_BA568(result->first, params);
    return found;
}

static inline Vec subtract(const Vec *a, const Vec *b)
{
    Vec v = { a->x - b->x, a->y - b->y, a->z - b->z, a->w - b->w };
    return v;
}

extern "C" bool sub_BA6F0(void *hit, Vec start, Vec end, float radius, const Params *params)
{
    Iterator it;
    bool found = false;
    sub_11CD0(&it);
    sub_10460(&it, hit);
    sub_13710(&it, 488, 0);
    for (Entry *e = sub_14220(&it); e; e = sub_11870(&it)) {
        Vec delta, origin;
        sub_121B0(&origin, &start, &end, &e->f_70);
        delta = subtract(&e->f_70, &origin);
        Request request;
        sub_BB1F8(&request, e, &delta, params);
        found |= sub_BA108(&request);
    }
    sub_13DC0(&it);
    return found;
}

extern "C" bool sub_BA900(void *hit, Vec origin, float radius, const Params *params)
{
    Iterator it;
    bool found = false;
    sub_11CD0(&it);
    sub_10460(&it, hit);
    sub_13710(&it, 488, 0);
    for (Entry *e = sub_14220(&it); e; e = sub_11870(&it)) {
        Vec delta = subtract(&e->f_70, &origin);
        Request request;
        sub_BB1F8(&request, e, &delta, params);
        found |= sub_BA108(&request);
    }
    sub_13DC0(&it);
    return found;
}

struct Record {
    char pad[56];
    unsigned int key;
    char rest[100];
};

extern unsigned int g_10063C68;

extern Record g_10475380[];

extern Record g_104E5480[];

extern "C" void *sub_11A00(Key);
extern "C" void *sub_13720(Key);

static inline bool stamp_valid(unsigned int key)
{
    unsigned int stamp = key & 0x7FFFF;
    unsigned int current = g_10063C68 & 0x7FFFF;
    if (stamp != current) {
        unsigned int next = (stamp + 1) & 0x7FFFF;
        long long delta = (long long)next - 4;
        next -= delta & (delta >> 63);
        if (next != current)
            return false;
    }
    return true;
}

static inline bool valid(unsigned int key)
{
    if (!stamp_valid(key))
        return false;
    unsigned int idx = (key >> 19) & 0x7FF;
    unsigned long long mask = -(unsigned long long)(key >> 31);
    unsigned int base = (unsigned int)&g_10475380[idx];
    unsigned int alt = (unsigned int)&g_104E5480[idx];
    unsigned int addr = base - ((base - alt) & mask);
    return ((Record *)addr)->key == key;
}

extern "C" void sub_BAAE8(void)
{
    if (g_10731D00.frame < g_100607F8)
        sub_B9C50();
    for (unsigned int i = 0; i < 256; ++i) {
        int type = g_101CC3B0.items[i].type;
        if (!type)
            continue;
        Key key = g_101CC3B0.items[i].key;
        if (!valid(key.value))
            continue;
        if (type == 2) {
            void *hit = sub_13720(key);
            if (hit)
                sub_BA900(hit, g_101CC3B0.items[i].a, g_101CC3B0.items[i].radius,
                          &g_101CC3B0.items[i].params);
        } else if (type == 3) {
            void *hit = sub_13720(key);
            if (hit)
                sub_BA6F0(hit, g_101CC3B0.items[i].a, g_101CC3B0.items[i].b,
                          g_101CC3B0.items[i].radius, &g_101CC3B0.items[i].params);
        } else {
            void *hit = sub_11A00(key);
            if (hit)
                sub_BA568(hit, &g_101CC3B0.items[i].params);
        }
    }
    sub_B9C50();
}

extern "C" int sub_14040(const Vec *, float, Source *);
extern "C" void sub_12BB0(Request *, const Request *, int);

extern "C" bool sub_BAD10(const Vec *origin, float radius, Source *source, const Params *params)
{
    if (source->result == 0)
        source->result = sub_12190();
    if (sub_14040(origin, radius, source))
        return sub_BA900(source->result->first, *origin, radius, params);
    return false;
}

extern "C" bool sub_BADC0(void *hit, const Params *params, Request *out)
{
    Request request;
    sub_BB6D8(&request, hit, params);
    bool found = sub_BA108(&request);
    if (out)
        sub_12BB0(out, &request, sizeof(Request));
    return found;
}

extern "C" bool sub_BAE48(Entry *e, const Params *params, Vec delta, Request *out)
{
    Request request;
    sub_BB1F8(&request, e, &delta, params);
    bool found = sub_BA108(&request);
    if (out)
        sub_12BB0(out, &request, sizeof(Request));
    return found;
}
