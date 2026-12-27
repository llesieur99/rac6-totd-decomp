/*
 * Target   : EU (BCES00052)
 * Address  : 0x00176910 (disc)
 * Extent   : 0x00176910 .. 0x00176C00 (752 bytes, 188 instructions)
 * Callee   : `sub_176908`, at 0x00176908 (disc)
 * Callee   : `sub_12800`, at 0x00012800 (disc)
 * Callee   : `sub_10850`, at 0x00010850 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_CFB18`, at 0x000CFB18 (disc)
 * Callee   : `sub_CFC58`, at 0x000CFC58 (disc)
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892FC0, 0x00892FC4, 0x00892FC8, 0x00892FCC, 0x00892FD0, 0x00892FD4, 0x00892FD8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "../text/shot.h"
#include "FPU.h"

/* A getter of the same file, `return s->owner;`, which the compiler sees is pure. */
extern Owner *sub_176908(Shot *) __attribute__((visibility("hidden"), pure));
extern float sub_12800(void *, float, float, _Bool, _Bool);
extern float sub_CFC58(unsigned long long, void *, float, float, _Bool);
extern unsigned char sub_10850(void *, float, float);
extern unsigned char sub_134F0(void *, float, float);
extern unsigned char sub_CFB18(Flight *);
extern Vec sub_11AC0(const Vec *, const Vec *);
extern Clock g_10731D00;

static inline void set_phase(Phase *p, unsigned int state)
{
    p->state = state;
    p->fresh = 1;
    p->since = g_10731D00.now;
}

static inline void copy_point(Point *to, const Point *from)
{
    float x = from->x, y = from->y, z = from->z;
    to->x = x;
    to->y = y;
    to->z = z;
}

static inline void normalize(Vec *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale = 1.0f / ppu_sqrt(square);
    float valid = ppu_fsub(square, 1.0e-30f);
    float x = v->x, y = v->y, z = v->z;
    v->x = ppu_fsel(valid, x * scale, 1.0f);
    v->y = ppu_fsel(valid, y * scale, 0.0f);
    v->z = ppu_fsel(valid, z * scale, 0.0f);
}

static inline float dot(const Vec *a, const Vec *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

void sub_176910(Shot *s)
{
    Phase *p = &s->phase;
    switch (p->state) {
    case 1:
    case 2: {
        Owner *o = sub_176908(s);
        unsigned char done;
        if (o->moving) {
            Flight *f = &s->flight;
            float time = f->time;
            if (p->state == 1) {
                float t = sub_CFC58((unsigned)f, s->target, time, 7.5f, 0);
                done = sub_134F0(s->target, t, 0.5f);
            } else {
                float t = sub_12800(s->target, time, 7.5f, 0, 0);
                done = sub_10850(s->target, t, 0.5f);
            }
        } else {
            done = sub_CFB18(&s->flight);
        }
        if (done)
            set_phase(p, 3);
        break;
    }
    case 3: {
        Vec up2;
        Vec up;
        Vec d;
        Vec e;
        d = s->node->forward;
        up = s->node->up;
        d = sub_11AC0(&d, &up);
        normalize(&d);
        e = s->toward;
        up2 = s->node->up;
        e = sub_11AC0(&e, &up2);
        normalize(&e);
        if (dot(&d, &e) > 0.98f) {
            Flight *f = &s->flight;
            unsigned int turned = f->turned;
            unsigned int state = 2;
            f->turned = turned ^ 1;
            state -= turned != 0;
            set_phase(p, state);
            copy_point(&s->owner->body->position, &s->hit);
        }
        break;
    }
    }
}
