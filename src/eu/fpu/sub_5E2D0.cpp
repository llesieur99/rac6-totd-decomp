/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_5E2D0`
 * Address  : 0x0005E2D0 (disc)
 * Extent   : 0x0005E2D0 .. 0x0005E930 (1632 bytes, 408 instructions)
 * The retail extent includes the alignment nop at 0x0005E92C.
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_5DDC8`, at 0x0005DDC8 (disc)
 * Callee   : `sub_D2080`, at 0x000D2080 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_133A0`, at 0x000133A0 (disc)
 * Callee   : `sub_104C0`, at 0x000104C0 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_119A0`, at 0x000119A0 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_D10F0`, at 0x000D10F0 (disc)
 * Callee   : `sub_5D1B0`, at 0x0005D1B0 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_D0B28`, at 0x000D0B28 (disc)
 * Callee   : `sub_D1198`, at 0x000D1198 (disc)
 * Callee   : `sub_5DA10`, at 0x0005DA10 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4C8, 0x0088A4CC, 0x0088A4E8, 0x0088A4EC, 0x0088A500,
 *            0x0088A510, 0x0088A518, 0x0088A51C, 0x0088A528, 0x0088A52C,
 *            0x0088A530, 0x0088A534, 0x0088A538, 0x0088A53C, 0x0088A540,
 *            0x0088A544 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "FPU.h"

typedef unsigned int Word;
struct Vec { float x, y, z, w; } __attribute__((aligned(16)));
struct Triple { float x, y, z; };
struct Clip { char data[32]; };
struct ClipInfo { char pad[12]; float f_c; };
struct Model { char pad[64]; Clip *clips; };
struct Node {
    char pad[32];
    Vec forward;
    Vec pos;
    char pad40[20];
    Model *model;
    char pad58[120];
    float f_d0;
};
struct Point {
    char pad[32];
    Vec forward;
    Vec pos;
    char pad40[80];
};
struct Chaser {
    char pad[320];
    Vec up;
    char pad150[116];
    Triple move_rates;
    char pad1d0[4];
    Triple turn_rates;
};
struct Unit {
    char pad[20];
    Node *entry;
    char pad18[216];
    Chaser chaser;
    char pad2d0[880];
    char target[16];
};
struct Target {
    float f_0;
    char pad4[8];
    float f_c;
};
struct Phase { Word index; float start; unsigned char fresh; };
struct Controller {
    char pad[32];
    Vec pos;
    Vec dir;
    float half_speed;
    int clip;
    float speed;
    float blend;
};
struct Object {
    char pad[4];
    Node *node;
    char pad8[8];
    Unit *unit;
    Phase phase;
    Target *f_20;
    char pad24[12];
    Controller controller;
    char pad80[8];
    Point *f_88;
    char pad8c[32];
    Word f_ac;
};

extern "C" {
extern Word g_106755B0;
extern char g_10731DA0[];
extern unsigned char sub_14000(char *, float *, float);
extern void sub_104C0(char *, float *, float);
extern void sub_5DDC8(Object *) __attribute__((visibility("hidden")));
extern void sub_5D1B0(Object *) __attribute__((visibility("hidden")));
extern Point *sub_5DA10(Object *) __attribute__((visibility("hidden")));
extern void sub_D2080(Chaser *);
extern void sub_D2C10(Chaser *, Vec *);
extern Vec sub_13310(void *);
extern void sub_133A0(Vec &, const Vec &, const Vec &);
extern int sub_119A0(Node *);
extern int sub_11840(Node *, int, int);
extern void sub_11230(Node *, Clip *, float, float, float);
extern ClipInfo *sub_13670(Clip *);
extern void sub_D0B28(Controller *, Chaser *, float, float, float);
extern void sub_D1198(Controller *);
extern void sub_D10F0(Controller *);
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

static inline void project_and_normalize(Vec &v, const Vec &axis)
{
    sub_133A0(v, v, axis);
    float x = v.x, y = v.y, z = v.z;
    float s = x * x + y * y + z * z;
    float r = 1.0f / ppu_sqrt(s);
    float test = ppu_fsub(s, 1.0e-30f);
    v.x = ppu_fsel(test, x * r, 1.0f);
    v.y = ppu_fsel(test, y * r, 0.0f);
    v.z = ppu_fsel(test, z * r, 0.0f);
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

static inline void set_rates(Triple *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

extern "C"
void sub_5E2D0(Object *self)
{
    sub_14000(g_10731DA0, &self->f_20->f_0, 1.0f);
    sub_5DDC8(self);

    Phase *p = &self->phase;
    Unit *u = self->unit;
    Chaser *chaser = &u->chaser;
    switch (p->index) {
    case 0: {
        unsigned char fresh = p->fresh;
        p->fresh = 0;
        if (fresh) {
            if (sub_119A0(self->node) != 1) {
                Unit *u2 = self->unit;
                int idx = sub_11840(u2->entry, 1, 0);
                sub_11230(u2->entry, &u2->entry->model->clips[idx], 0.0f, 1.0f, 0.2f);
            }
        }
        sub_D2080(chaser);
        break;
    }
    case 1: {
        Vec axis = chaser->up;
        Vec dir = sub_13310(self->unit->target) - self->node->pos;
        project_and_normalize(dir, axis);
        unsigned char fresh = p->fresh;
        p->fresh = 0;
        if (fresh) {
            Vec fwd = self->node->forward;
            normalize(fwd);
            Vec cross;
            cross.x = fwd.y * dir.z - fwd.z * dir.y;
            cross.y = fwd.z * dir.x - fwd.x * dir.z;
            cross.z = fwd.x * dir.y - fwd.y * dir.x;
            float side = dot(cross, axis);
            set_rates(&u->chaser.turn_rates, 1.919862151145935f, 1.919862151145935f, 0.9817476868629456f);
            Node *entry = self->unit->entry;
            int clip = side > 0.0f ? 6 : 7;
            sub_11230(entry, &entry->model->clips[clip], 0.0f, 1.0f, 0.3f);
        }
        sub_104C0(g_10731DA0, &self->f_20->f_c, 1.0f);
        sub_D2C10(chaser, &dir);
        break;
    }
    case 2: {
        unsigned char fresh = p->fresh;
        p->fresh = 0;
        if (fresh) {
            Target *t = self->f_20;
            Word next = g_106755B0 * 214013u + 2531011u;
            g_106755B0 = next >> 1;
            t->f_0 = (float)(next >> 8) * 5.9604645e-08f * 5.0f + 10.0f;
            int idx = sub_11840(self->node, 4, 0);
            ClipInfo *ci = sub_13670(&self->node->model->clips[idx]);
            float speed = ci->f_c * self->node->f_d0;
            float twice = speed + speed;
            set_rates(&u->chaser.move_rates, twice, twice, speed);
            set_rates(&u->chaser.turn_rates, 18.84955596923828f, 18.84955596923828f, 18.84955596923828f);
            Point *pt;
            if (self->f_ac != 0)
                pt = self->f_88;
            else
                pt = sub_5DA10(self);
            self->f_ac = 0;
            Controller *c = &self->controller;
            sub_D0B28(c, chaser, 0.0f, 1.0f, 0.25f);
            c->speed = speed;
            c->clip = idx;
            c->pos = pt->pos;
            c->dir = pt->forward;
            c->blend = 0.1f;
            c->half_speed = speed * 0.5f;
            sub_D1198(c);
        }
        sub_D10F0(&self->controller);
        sub_5D1B0(self);
        break;
    }
    }
}
