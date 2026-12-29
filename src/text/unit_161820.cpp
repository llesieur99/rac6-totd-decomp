/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_161820`: a routine of eight calls and one branch.
 * * `sub_161CF0`: a routine of seven calls and nine branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_161820`
 * Address  : 0x00161820 (disc)
 * Extent   : 0x00161820 .. 0x00161BE0 (960 bytes, 240 instructions)
 * Symbol   : `sub_161CF0`
 * Address  : 0x00161CF0 (disc)
 * Extent   : 0x00161CF0 .. 0x00161F90 (672 bytes, 168 instructions)
 * Callee   : `_ZN12QueryContextC2Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_1E1FA8`, at 0x001E1FA8 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_B9F20`, at 0x000B9F20 (disc)
 * Callee   : `_ZN12QueryContextD2Ev`, at 0x00011960 (disc)
 * Callee   : `sub_133E0`, at 0x000133E0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892AE0, 0x00892AE4, 0x00892AE8, 0x00892AEC, 0x00892AF0,
 *            0x00892AF4, 0x00892AF8, 0x00892AFC, 0x00892B00, 0x00892B04,
 *            0x00892B08, 0x00892B0C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_161820.cpp
 *
 * The source of `sub_161820` and `sub_161CF0` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "vec4.h"
#include "actor.h"

struct Entry_161820 {
    char pad0[16];
    Vec4 side, forward, position;
    inline Vec4 get_side() const { return side; }
    inline Vec4 get_forward() const { return forward; }
};

struct Tuning { char pad[4]; float range; };

struct State_161820 { char pad[8]; float range; };

struct Unit_161820;

struct UnitTable_161820 { char pad[36]; State_161820 *(*get)(Unit_161820 *, int); };

struct Unit_161820 {
    UnitTable_161820 *table;
    char pad4[16];
    Entry_161820 *entry;
    char pad18[20];
    Tuning *tuning;
};

struct Action {
    char pad0[4];
    Entry_161820 *node;
    char pad8[8];
    Unit_161820 *unit;
    char pad14[12];
    float left;
};

struct QueryContext {
    QueryContext(int, int, int);
    ~QueryContext();
    char pad0[16];
    Entry_161820 *entry;
    char pad14[20];
};

struct SweepQuery : QueryContext {
    SweepQuery() : QueryContext(7, 0, 0) {}
}

;

struct Reaction { int words[11]; };

extern "C" Unit_161820 *sub_1E1FA8(int);

extern "C" void sub_BBAE8(Reaction *);

extern "C" void sub_BBB78(Reaction *, Entry_161820 *, int);

extern "C" void sub_BB9D8(Reaction *, float, unsigned int, int, int, float);

extern "C" void sub_B9F20(const Vec4 *, const Vec4 *, float, QueryContext *, const Reaction *);

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    r.w = a.w + b.w;
    return r;
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.w = a.w - b.w;
    return r;
}

static inline Vec4 operator*(const Vec4 &a, float f)
{
    Vec4 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    r.w = a.w * f;
    return r;
}

static inline Vec4 lerp(const Vec4 &a, const Vec4 &b, float t)
{
    return (b - a) * t + a;
}

extern "C" void sub_161820(Action *a)
{
    SweepQuery context;
    context.entry = a->node;
    float range = a->unit->tuning->range;
    Unit_161820 *player = sub_1E1FA8(0);
    State_161820 *state = player->table->get(player, 108);
    if (state)
        range = state->range * 0.2f;
    Reaction reaction;
    sub_BBAE8(&reaction);
    sub_BBB78(&reaction, a->node, 1);
    sub_BB9D8(&reaction, range, 512, 0, 2, 0.0f);
    Vec4 start = a->unit->entry->position + a->unit->entry->get_side() * 3.4f
               + a->unit->entry->get_forward();
    Vec4 end = start + a->unit->entry->get_side() * -3.0f
             + a->unit->entry->get_forward() * 11.0f;
    end = lerp(start, end, 1.0f - a->left + 0.0f);
    sub_B9F20(&start, &end, 1.5f, &context, &reaction);
}

typedef struct {
    char pad[16];
    Unit *unit;
    Phase phase;
    float timer;
    Word handle;
} Action_161CF0;

typedef struct {
    Entry *entry;
    char pad4[96];
    int f_64;
    char pad68[16];
    short f_78;
    char pad7a[4];
    unsigned char f_7e;
    char pad7f;
} __attribute__((aligned(16))) Request;

typedef struct { char pad[0x54]; float x, y; } Look;

extern char g_10731DA0[];

extern "C" void sub_133E0(Action_161CF0 *);

extern "C" unsigned char sub_14000(void *, float *, float);

extern "C" void sub_103E0(void *, bool);

extern "C" void sub_137E0(Request *, int);

extern "C" void sub_11070(Word *, Request *);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

extern "C" void sub_161CF0(Action_161CF0 *a)
{
    sub_133E0(a);
    Entry *e = lookup(a->unit->ref);
    Look *look = (Look *)((char *)a->unit + 0x228);
    Phase *p = &a->phase;
    look->y = look->x = 0.0f;
    switch (p->index) {
    case 0:
        if (entered(p))
            a->timer = *(float *)((char *)a->unit + 0x5c0) - 1.0f;
        sub_14000(g_10731DA0, &a->timer, 1.0f);
        if (e && a->timer <= 0.0f)
            change(p, 1);
        break;
    case 1:
        if (entered(p)) {
            Request req;
            Word result;
            sub_137E0(&req, 56);
            req.f_7e = 1;
            req.f_78 = 1;
            req.entry = a->unit->entry;
            req.f_64 = 1;
            sub_11070(&result, &req);
            a->handle = result;
            a->timer = 1.0f;
        }
        sub_161820((Action *)a);
        sub_14000(g_10731DA0, &a->timer, 1.0f);
        if (!e || a->timer <= 0.0f) {
            sub_103E0(&a->handle, 0);
            change(p, 0);
        }
        break;
    }
}
