/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_5DA10`
 * Address  : 0x0005DA10 (disc)
 * Extent   : 0x0005DA10 .. 0x0005DDC8 (952 bytes, 238 instructions)
 * The retail extent includes the alignment nop at 0x0005DDC4.
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_133A0`, at 0x000133A0 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4E8, 0x0088A4EC, 0x0088A4F0, 0x0088A4F4, 0x0088A500 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "FPU.h"

struct Vec { float x, y, z, w; } __attribute__((aligned(16)));
struct Point { char pad[48]; Vec pos; char pad40[80]; };
struct List {
    unsigned pad;
    unsigned short *indices;
    unsigned short pad8, count;
    unsigned rest;
};
struct Node { char pad[48]; Vec pos; };
struct Object {
    char pad[4];
    Node *node;
    char pad8[8];
    char *owner;
    char pad14[112];
    List *list;
};

extern "C" Point *g_10723AC0;
extern "C" Vec sub_13310(void *);
extern "C" void sub_133A0(Vec &, const Vec &, const Vec &);

static inline Vec make_vec(float x, float y, float z, float w)
{
    Vec v = { x, y, z, w };
    return v;
}

static inline Vec operator-(const Vec &a, const Vec &b)
{
    Vec d = { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w };
    return d;
}

static inline float dot(const Vec &a, const Vec &b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline void normalize(Vec &v)
{
    float s = dot(v, v);
    float r = 1.0f / ppu_sqrt(s);
    float test = ppu_fsub(s, 1.0e-30f);
    v.x = ppu_fsel(test, v.x * r, 1.0f);
    v.y = ppu_fsel(test, v.y * r, 0.0f);
    v.z = ppu_fsel(test, v.z * r, 0.0f);
}

static inline Point *point_at(int index)
{
    return index == -1 ? 0 : &g_10723AC0[index];
}

extern "C"
Point *sub_5DA10(Object *self)
{
    Vec dir = sub_13310(self->owner + 1600) - self->node->pos;
    sub_133A0(dir, dir, make_vec(0.0f, 1.0f, 0.0f, 0.0f));
    normalize(dir);
    Point *best = 0;
    if (self->list) {
        float best_dot = -1.0f;
        for (unsigned int i = 0; i < self->list->count; ++i) {
            Point *pt = point_at(self->list->indices[i]);
            Vec v = pt->pos - self->node->pos;
            sub_133A0(v, v, make_vec(0.0f, 1.0f, 0.0f, 0.0f));
            normalize(v);
            float dp = dot(v, dir);
            if (dp >= best_dot) {
                best_dot = dp;
                best = pt;
            }
        }
    }
    return best;
}
