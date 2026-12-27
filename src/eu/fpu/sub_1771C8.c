/*
 * Target   : EU (BCES00052)
 * Address  : 0x001771C8 (disc)
 * Extent   : 0x001771C8 .. 0x00177518 (848 bytes, 212 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_176C00`, at 0x00176C00 (disc)
 * Callee   : `sub_D2C10`, at 0x000D2C10 (disc)
 * Callee   : `sub_11180`, at 0x00011180 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_13730`, at 0x00013730 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892FC4, 0x00892FCC, 0x00892FD0, 0x00892FD8, 0x00892FE4, 0x00892FE8, 0x00892FEC, 0x00892FF0, 0x00892FF4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "../text/shot.h"
#include "FPU.h"

extern void sub_11230(Node *, char *, float, float, float);
extern void sub_176C00(Shot *) LOCAL;
extern void sub_D2C10(Body *, const Vec *);
extern float sub_11180(float);
extern void *sub_123A0(Node *);
extern int sub_120F0(void *);
extern void sub_13730(void *, float);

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

static inline Vec negate(Vec v)
{
    Vec r = { -v.x, -v.y, -v.z, -v.w };
    return r;
}

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

static inline void set_point(Point *to, float x, float y, float z)
{
    to->x = x;
    to->y = y;
    to->z = z;
}

static inline Point position(Body *b)
{
    return b->position;
}

void sub_1771C8(Shot *s, int step)
{
    if (entered(&s->phase)) {
        Node *node = s->owner->node;
        sub_11230(node, node->model->clips + 0x60, 0.0f, 1.0f, 0.1f);
        sub_176C00(s);
        s->toward = negate(s->node->forward);
        {
            Body *body = s->owner->body;
            s->hit = position(body);
            set_point(&body->position, 6.2831855f, 6.2831855f, 0.78539819f);
        }
    }
    switch (step) {
    case 0: {
        Node *node = s->node;
        s->aim = node->forward;
        normalize(&s->aim);
        if (s->owner->body)
            sub_D2C10(s->owner->body, &s->toward);
        break;
    }
    case 1: {
        Vec forward = s->node->forward;
        float angle;
        void *player;
        normalize(&forward);
        angle = sub_11180(dot(&forward, &s->aim));
        player = sub_123A0(s->node);
        if (player && sub_120F0(player)) {
            float rate = angle / 1.5707964f;
            rate = ppu_fsel(ppu_fsub(rate, 0.5f), rate, 0.5f);
            rate = ppu_fsel(ppu_fsub(rate, 2.0f), 2.0f, rate);
            sub_13730(player, rate);
        }
        break;
    }
    }
}
