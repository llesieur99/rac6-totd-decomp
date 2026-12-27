/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_150B98`
 * Address  : 0x00150B98 (disc)
 * Extent   : 0x00150B98 .. 0x00150F68 (976 bytes, 244 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_13F50`, at 0x00013F50 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892734, 0x00892740, 0x00892744, 0x00892748, 0x0089274C, 0x00892750, 0x00892754, 0x00892758, 0x0089275C, 0x00892760, 0x00892764, 0x00892768, 0x0089276C, 0x00892770, 0x00892774 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -ffunction-sections -fno-exceptions
 */

extern "C" {
#include "../text/motion_destination.h"
void sub_13F50(float *, float *, float);
}

#include "FPU.h"

static inline float root(float x)
{
    return ppu_sqrt(x);
}

/* Minus one for zero too. */
static inline float sign(float x)
{
    return ppu_fsel(ppu_fneg(x), -1.0f, 1.0f);
}

/* `a` when `square` is long enough to divide by, `b` when it is not. */
static inline float guard(float square, float a, float b)
{
    return ppu_fsel(ppu_fsub(square, 1e-30f), a, b);
}

/* The next random number, from 0 up to 1. */
static inline float random_unit()
{
    unsigned v = g_106755B0 * 0x343FD + 0x269EC3;
    g_106755B0 = v >> 1;
    return (float)(v >> 8) * 5.9604645e-08f;
}

static inline float mix(float low, float high, float t)
{
    return t * (high - low) + low;
}

static inline float dot(const Vec &a, const Vec &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline Vec subtract(const Vec &a, const Vec &b)
{
    Vec d = { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w };
    return d;
}

static inline Vec add(const Vec &a, Vec b)
{
    Vec r = { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w };
    return r;
}

/* The fourth component is left alone. */
static inline Vec scale(const Vec &v, float s)
{
    Vec r = { v.x * s, v.y * s, v.z * s, v.w };
    return r;
}

/* The quaternion of a turn of `angle` about a unit axis. */
static inline Vec turn_about(Vec axis, float angle)
{
    float s, c;
    Vec q;
    sub_13F50(&s, &c, angle * 0.5f);
    q.x = axis.x * s;
    q.y = axis.y * s;
    q.z = axis.z * s;
    q.w = c;
    return q;
}

/* Turns the first three components by a unit quaternion. */
static inline void rotate(Vec &v, const Vec &q)
{
    float x = (q.y * v.z - q.z * v.y) + q.w * v.x;
    float y = (q.z * v.x - q.x * v.z) + q.w * v.y;
    float z = (q.x * v.y - q.y * v.x) + q.w * v.z;
    v.x += 2.0f * (q.y * z - q.z * y);
    v.y += 2.0f * (q.z * x - q.x * z);
    v.z += 2.0f * (q.x * y - q.y * x);
}

/* A vector too short to divide becomes the x axis. */
static inline Vec normalize(const Vec &v)
{
    float square = dot(v, v);
    float inverse = 1.0f / root(square);
    Vec r;
    r.x = guard(square, v.x * inverse, 1.0f);
    r.y = guard(square, v.y * inverse, 0.0f);
    r.z = guard(square, v.z * inverse, 0.0f);
    r.w = guard(square, v.w * inverse, 0.0f);
    return r;
}


static inline float lower(float a, float b)
{
    return ppu_fsel(ppu_fsub(a, b), b, a);
}

static inline float higher(float a, float b)
{
    return ppu_fsel(ppu_fsub(a, b), a, b);
}

extern "C" Vec sub_150B98(Action *a);
Vec sub_150B98(Action *a)
{
    Vec from = sub_13310(&a->unit->handle);
    Vec d = subtract(a->node->position, from);
    float distance = root(dot(d, d));
    float offset = mix(5.0f, 20.0f, random_unit());
    float rate = mix(0.8f, 1.1f, random_unit());
    float goal = (distance * rate + offset) * 0.5f;
    goal = lower(higher(goal, 5.0f), 20.0f);
    float delta = goal - distance;
    float direction = sign(delta);
    distance += direction * lower(delta * direction, 1.5f);

    float t = 2.0f * (random_unit() - 0.5f);
    float side = sign(t);
    float angle = side * mix(0.17453292f, 0.5235988f, t * side);
    rotate(d, turn_about(a->node->up, angle));
    return add(from, scale(normalize(d), distance));
}
