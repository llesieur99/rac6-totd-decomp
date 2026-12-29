/* A thing that moves along a group of points (a path). */
#ifndef MOVER_H
#define MOVER_H
#include "user.h"
struct Path { Vec *points; unsigned count; char pad_8[8]; };
struct Leader { char pad_0[0x10]; Vec turn; };
struct Mode {
    int kind;
    float since;
    bool fresh;
    void set(int k);
};
struct Clock { char pad_0[0xA4]; float step; char pad_a8[0xC]; float now; };
struct PathCount { int count; };
extern "C" PathCount g_10723AC4;
extern "C" Path *g_10723AC8;
extern "C" Clock g_10731D00;
inline void Mode::set(int k)
{
    kind = k;
    fresh = true;
    since = g_10731D00.now;
}
struct Mover {
    int f_0;
    Leader *leader;
    Handle owner;
    Mode mode;
    char pad_1c[4];
    int f_20;
    char pad_24[0xC];
    Vec from;
    Vec pos;
    Vec last;
    Vec speed;
    float weight;
    int sound;
    char pad_78[0xC];
    int path;
    float rate;
    int f_8c;
    float velocity;
    float along;
    u8 way;
    bool active;
};
static inline Path *path_at(int i)
{
    return i >= 0 && i < g_10723AC4.count ? &g_10723AC8[i] : 0;
}
static inline Vec subtract(const Vec &a, const Vec &b)
{
    Vec d = { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w };
    return d;
}
static inline void add(Vec &a, const Vec &b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    a.w += b.w;
}
extern "C" float sub_107C0(float, float, float *, float, float, float, float);
extern "C" Vec sub_12170(Path *, float);
extern "C" Vec sub_11AC0(const Vec *, const Vec *);
#endif
