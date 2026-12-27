/*
 * Target   : EU (BCES00052)
 * Address  : 0x0001A680 (disc)
 * Extent   : 0x0001A680 .. 0x0001AA10 (912 bytes, 228 instructions)
 * Callee   : `sub_104C0`, at 0x000104C0 (disc)
 * Callee   : `sub_10B60`, at 0x00010B60 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_1B7A0`, at 0x0001B7A0 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_22708`, at 0x00022708 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11650`, at 0x00011650 (disc)
 * Callee   : `sub_10740`, at 0x00010740 (disc)
 * Callee   : `sub_102C0`, at 0x000102C0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008881A8, 0x008881AC, 0x008881B0, 0x008881B4, 0x008881B8, 0x008881BC, 0x008881C0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "../text/actor_transform.h"
#include "FPU.h"

typedef struct {
    Moby *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x16];
    unsigned char f_7e;
    char pad_7f;
} __attribute__((aligned(16))) Effect;

extern char g_10731DA0[];
extern unsigned int g_106755B0;

extern void sub_104C0(void *, float *, float);
extern int sub_10B60(Vec *, Moby *);
extern void sub_137E0(Effect *, int);
extern void sub_11070(EffectKey *, Effect *);
extern void sub_1B7A0(Controller *);
extern int sub_10DC0(Moby *);
extern unsigned char sub_22708(Actor *);
extern void sub_11230(Moby *, char *, float, float, float);
extern void *sub_11650(int);
extern void *sub_10740(void *, int, void *, int, int, int, int, int, int, int);
extern void sub_102C0(void *);

static inline float larger(float x, float z)
{
    return ppu_fsel(ppu_fsub(x, z), x, z);
}

static inline int close_xz(const Vec *a, const Vec *b)
{
    float x = ppu_fabs(b->x - a->x);
    float z = ppu_fabs(b->z - a->z);
    return larger(x, z) < 0.001f;
}

static inline void set_pos(Vec *dst, const Vec *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

void sub_1A680(Controller *self)
{
    Moby *target, *m;
    EffectKey key;
    sub_104C0(g_10731DA0, &self->actor->timer, 1.0f);
    target = self->actor->target;
    m = self->actor->moby;
    if (target && close_xz(&m->pos, &target->pos))
        self->methods->f_24(self);

    if (self->actor->timer > 4.0f && target && !sub_10B60(&m->pos, target)) {
        Effect request;
        EffectKey discarded;
        Actor *actor;
        self->actor->timer = 0.0f;
        set_pos(&self->actor->moby->pos, &target->pos);
        actor = self->actor;
        sub_137E0(&request, 133);
        request.moby = actor->moby;
        request.f_64 = 1;
        sub_11070(&discarded, &request);
        return;
    }
    if (target && sub_10B60(&m->pos, target)) {
        if (sub_10DC0(m) != 10) {
            Effect request;
            Actor *actor;
            int id;
            sub_137E0(&request, 22);
            actor = self->actor;
            request.f_7e = 1;
            request.moby = actor->moby;
            request.f_64 = 1;
            sub_11070(&key, &request);
            actor->effect = key;
            self->actor->timer = 0.0f;
            g_106755B0 = (214013u * g_106755B0 + 2531011u) >> 1;
            id = self->actor->state == 108 ? 79 : 80;
            if (sub_22708(self->actor)) {
                sub_102C0(sub_10740(sub_11650(2), id, self->f_4,
                                   0, 0, 0, 0, 0, 0, 255));
                self->actor->f_60c = 1;
            }
            sub_11230(m, m->model->table + 0x140, 0.0f, 1.0f, 0.05f);
        }
    } else {
        sub_1B7A0(self);
    }
}
