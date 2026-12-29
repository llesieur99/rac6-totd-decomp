/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_F8310`: a leaf routine and one branch.
 * * `sub_F83E0`: a routine of two calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_F8310`
 * Address  : 0x000F8310
 * Extent   : 0x000F8310 .. 0x000F8338 (40 bytes, 10 instructions)
 * Symbol   : `sub_F83E0`
 * Address  : 0x000F83E0 (disc)
 * Extent   : 0x000F83E0 .. 0x000F8570 (400 bytes, 100 instructions)
 * Callee   : `sub_D0AE0`, at 0x000D0AE0 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890EB4, 0x00890EB8, 0x00890EBC, 0x00890EC0, 0x00890EC4,
 *            0x00890EC8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_F8310.cpp
 *
 * The source of `sub_F83E0` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file.  The names, the
 * types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor_bounds.h"

extern "C" void *sub_F8310(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 758)
        return *(void *const *)entry;
    return 0;
}

struct sub_F83E0_path { char data[16]; };

struct sub_F83E0_count { int count; };

struct sub_F83E0_up { float x, y, z, w; } __attribute__((aligned(16)));

struct sub_F83E0_config {
    char pad_0[0x10];
    int f_10;
    char pad_14[4];
    void *f_18;
    char pad_1c[0x28 - 0x1c];
    int f_28;
    Point point;
};

struct sub_F83E0_motion {
    char pad_0[0x40];
    sub_F83E0_path *path;
    char pad_44[0x50 - 0x44];
    sub_F83E0_up up;
    char pad_60[0x70 - 0x60];
    unsigned char f_70;
    unsigned char f_71;
};

struct sub_F83E0_state {
    unsigned int step;
    float time;
    unsigned char first;
};

struct sub_F83E0_node {
    char pad_0[0x68];
    unsigned int flags;
};

struct sub_F83E0_object {
    char pad_0[4];
    sub_F83E0_node *node;
    char pad_8[8];
    Body *body;
    char pad_14[0x20 - 0x14];
    sub_F83E0_motion motion;
    char pad_94[0xA0 - 0x20 - sizeof(sub_F83E0_motion)];
    sub_F83E0_state state;
    AimTarget *target;
    void *f_b0;
    char pad_b4[0xE4 - 0xB4];
    int f_e4;
    int f_e8;
};

struct sub_F83E0_tuning {
    char pad_0[0xB4];
    float f_b4;
};

extern sub_F83E0_count g_10723AC4;

extern sub_F83E0_path *g_10723AC8;

extern sub_F83E0_tuning g_10731D00[];

extern "C" void sub_D0AE0(sub_F83E0_motion *, AimTarget *, float, float, float);

static inline sub_F83E0_path *path_at(int i)
{
    return i >= 0 && i < g_10723AC4.count ? &g_10723AC8[i] : 0;
}

static inline sub_F83E0_up make_up(float x, float y, float z, float w)
{
    sub_F83E0_up v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

static inline void set_point(Point *to, float x, float y, float z)
{
    to->x = x;
    to->y = y;
    to->z = z;
}

extern "C" void sub_F83E0(sub_F83E0_object *self)
{
    sub_F83E0_config *config = ((sub_F83E0_config *)sub_F8310((const char *)((unsigned int)self)));
    self->f_b0 = config->f_18;
    self->f_e4 = config->f_10;
    self->f_e8 = config->f_28;
    set_point(&self->body->target->a, config->point.x, config->point.y, config->point.z);
    if (self->f_b0) {
        sub_F83E0_motion *motion = &self->motion;
        sub_D0AE0(motion, self->body->target, 0.0f, 1.0f, 0.05f);
        motion->path = path_at(self->body->path);
        motion->f_70 = 1;
        motion->up = make_up(0.0f, 1.0f, 0.0f, 0.0f);
        motion->f_71 = 0;
    }
    sub_F83E0_state *state = &self->state;
    int step = self->f_e8 == 1 ? 0 : 4;
    Body *current = self->body;
    self->target = current->target;
    state->step = step;
    state->first = 1;
    state->time = g_10731D00->f_b4;
    self->node->flags |= 0x04000000;
}
