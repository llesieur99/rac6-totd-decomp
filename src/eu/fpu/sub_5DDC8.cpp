/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_5DDC8`
 * Address  : 0x0005DDC8 (disc)
 * Extent   : 0x0005DDC8 .. 0x0005E2D0 (1288 bytes, 322 instructions)
 * Callee   : `sub_133A0`, at 0x000133A0 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_5CA98`, at 0x0005CA98 (disc)
 * Callee   : `sub_5CFB0`, at 0x0005CFB0 (disc)
 * Callee   : `sub_D0E38`, at 0x000D0E38 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4E8, 0x0088A4EC, 0x0088A4FC, 0x0088A500, 0x0088A50C,
 *            0x0088A514, 0x0088A524 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "FPU.h"

typedef unsigned int Word;
struct Vec { float x, y, z, w; } __attribute__((aligned(16)));
struct Point { char pad[48]; Vec pos; char pad40[80]; };
struct Node {
    char pad[32];
    Vec forward;
    Vec pos;
};
struct Sub { int f_0; };
struct Target {
    float f_0;
    char pad4[4];
    Sub *f_8;
    float f_c;
};
struct Phase { Word index; float start; unsigned char fresh; };
struct Object {
    char pad[4];
    Node *node;
    char pad8[8];
    char *owner;
    Phase phase;
    Target *f_20;
    char pad24[12];
    char controller[88];
    Point *f_88;
    char pad8c[32];
    Word f_ac;
};

extern "C" {
extern struct { char pad[180]; float now; } g_10731D00;
extern Vec sub_13310(void *);
extern void sub_133A0(Vec &, const Vec &, const Vec &);
extern Point *sub_5CA98(Object *) __attribute__((visibility("hidden")));
extern Point *sub_5CFB0(Object *) __attribute__((visibility("hidden")));
extern unsigned char sub_D0E38(void *);
}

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
    float x = v.x, y = v.y, z = v.z;
    float s = x * x + y * y + z * z;
    float r = 1.0f / ppu_sqrt(s);
    float test = ppu_fsub(s, 1.0e-30f);
    v.x = ppu_fsel(test, x * r, 1.0f);
    v.y = ppu_fsel(test, y * r, 0.0f);
    v.z = ppu_fsel(test, z * r, 0.0f);
}

static inline float distance(const Vec &a, const Vec &b)
{
    float y = a.y - b.y;
    float x = a.x - b.x;
    float z = a.z - b.z;
    return ppu_sqrt(z * z + (x * x + y * y));
}

static inline void change(Phase *p, Word index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

extern "C"
void sub_5DDC8(Object *self)
{
    Vec fwd = self->node->forward;
    sub_133A0(fwd, fwd, make_vec(0.0f, 1.0f, 0.0f, 0.0f));
    normalize(fwd);

    Vec to_target = sub_13310(self->owner + 1600) - self->node->pos;
    sub_133A0(to_target, to_target, make_vec(0.0f, 1.0f, 0.0f, 0.0f));
    normalize(to_target);

    float dp = dot(fwd, to_target);
    Phase *p = &self->phase;
    switch (p->index) {
    case 1:
        if (dp > 0.9f) {
            change(p, 0);
        } else if (self->f_20->f_c > 2.0f) {
            self->f_88 = sub_5CA98(self);
            if (self->f_88) {
                self->f_ac = 1;
                self->f_20->f_c = 0.0f;
                change(p, 2);
            }
        }
        break;
    case 0:
        if (self->f_20->f_c > 2.0f) {
            self->f_88 = sub_5CA98(self);
            if (!self->f_88 || distance(self->f_88->pos, self->node->pos) < 2.0f)
                self->f_88 = sub_5CFB0(self);
            self->f_ac = 1;
            self->f_20->f_c = 0.0f;
            change(p, 2);
        } else if (self->f_20->f_0 <= 0.0f && self->f_20->f_8->f_0 == 0) {
            change(p, 2);
        } else if (dp < 0.4f) {
            change(p, 1);
        }
        break;
    case 2:
        if (sub_D0E38(self->controller))
            change(p, 0);
        break;
    }
}
