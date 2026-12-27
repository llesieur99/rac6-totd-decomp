/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_1617F0`
 * Address  : 0x001617F0 (disc)
 * Extent   : 0x001617F0 .. 0x00161BB0 (960 bytes, 240 instructions)
 * Callee   : `_ZN12QueryContextC2Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_1E1F78`, at 0x001E1F78 (disc)
 * Callee   : `sub_BBAB8`, at 0x000BBAB8 (disc)
 * Callee   : `sub_BBB48`, at 0x000BBB48 (disc)
 * Callee   : `sub_BB9A8`, at 0x000BB9A8 (disc)
 * Callee   : `sub_B9EF0`, at 0x000B9EF0 (disc)
 * Callee   : `_ZN12QueryContextD2Ev`, at 0x00011960 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892AE0, 0x00892AE4, 0x00892AE8, 0x00892AEC, 0x00892AF0, 0x00892AF4, 0x00892AF8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "vec4.h"

struct Entry {
    char pad0[16];
    Vec4 side, forward, position;
    inline Vec4 get_side() const { return side; }
    inline Vec4 get_forward() const { return forward; }
};
struct Tuning { char pad[4]; float range; };
struct State { char pad[8]; float range; };
struct Unit;
struct UnitTable { char pad[36]; State *(*get)(Unit *, int); };
struct Unit {
    UnitTable *table;
    char pad4[16];
    Entry *entry;
    char pad18[20];
    Tuning *tuning;
};
struct Action {
    char pad0[4];
    Entry *node;
    char pad8[8];
    Unit *unit;
    char pad14[12];
    float left;
};
struct QueryContext {
    QueryContext(int, int, int);
    ~QueryContext();
    char pad0[16];
    Entry *entry;
    char pad14[20];
};
struct SweepQuery : QueryContext {
    SweepQuery() : QueryContext(7, 0, 0) {}
};
struct Reaction { int words[11]; };

extern "C" {
Unit *sub_1E1F78(int);
void sub_BBAB8(Reaction *);
void sub_BBB48(Reaction *, Entry *, int);
void sub_BB9A8(Reaction *, float, unsigned int, int, int, float);
void sub_B9EF0(const Vec4 *, const Vec4 *, float, QueryContext *, const Reaction *);
void sub_1617F0(Action *);
}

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

void sub_1617F0(Action *a)
{
    SweepQuery context;
    context.entry = a->node;
    float range = a->unit->tuning->range;
    Unit *player = sub_1E1F78(0);
    State *state = player->table->get(player, 108);
    if (state)
        range = state->range * 0.2f;
    Reaction reaction;
    sub_BBAB8(&reaction);
    sub_BBB48(&reaction, a->node, 1);
    sub_BB9A8(&reaction, range, 512, 0, 2, 0.0f);
    Vec4 start = a->unit->entry->position + a->unit->entry->get_side() * 3.4f
               + a->unit->entry->get_forward();
    Vec4 end = start + a->unit->entry->get_side() * -3.0f
             + a->unit->entry->get_forward() * 11.0f;
    end = lerp(start, end, 1.0f - a->left + 0.0f);
    sub_B9EF0(&start, &end, 1.5f, &context, &reaction);
}
