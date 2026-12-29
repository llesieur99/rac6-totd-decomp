/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_161820`
 * Address  : 0x00161820 (disc)
 * Extent   : 0x00161820 .. 0x00161BE0 (960 bytes, 240 instructions)
 * Callee   : `_ZN12QueryContextC2Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_1E1FA8`, at 0x001E1FA8 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_B9F20`, at 0x000B9F20 (disc)
 * Callee   : `_ZN12QueryContextD2Ev`, at 0x00011960 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892AE0, 0x00892AE4, 0x00892AE8, 0x00892AEC, 0x00892AF0,
 *            0x00892AF4, 0x00892AF8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_161820.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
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
Unit *sub_1E1FA8(int);
void sub_BBAE8(Reaction *);
void sub_BBB78(Reaction *, Entry *, int);
void sub_BB9D8(Reaction *, float, unsigned int, int, int, float);
void sub_B9F20(const Vec4 *, const Vec4 *, float, QueryContext *, const Reaction *);
void sub_161820(Action *);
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

void sub_161820(Action *a)
{
    SweepQuery context;
    context.entry = a->node;
    float range = a->unit->tuning->range;
    Unit *player = sub_1E1FA8(0);
    State *state = player->table->get(player, 108);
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
