/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_15F998`: a leaf routine and one branch.
 * * `sub_15FB48`: a routine of two calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_15F998`
 * Address  : 0x0015F998
 * Extent   : 0x0015F998 .. 0x0015F9C0 (40 bytes, 10 instructions)
 * Symbol   : `sub_15FB48`
 * Address  : 0x0015FB48 (disc)
 * Extent   : 0x0015FB48 .. 0x0015FC90 (328 bytes, 82 instructions)
 * Callee   : `sub_D0AE0`, at 0x000D0AE0 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892A5C, 0x00892A68, 0x00892A6C, 0x00892A70, 0x00892A74,
 *            0x00892A78 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_15F998.cpp
 *
 * The source of `sub_15FB48` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor_bounds.h"

extern "C" void *sub_15F998(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 758)
        return *(void *const *)entry;
    return 0;
}

struct Path { char data[16]; };

struct PathCount { int count; };

struct Config {
    char pad_0[0x10];
    int f_10;
    char pad_14[4];
    void *f_18;
    char pad_1c[0x28 - 0x1c];
    int f_28;
    Point point;
};

struct Motion {
    char pad_0[0x40];
    Path *path;
    char pad_44[0x71 - 0x44];
    unsigned char f_71;
};

struct State {
    unsigned int step;
    float time;
    unsigned char first;
};

struct Node {
    char pad_0[0x68];
    unsigned int flags;
};

struct Object {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Body *body;
    char pad_14[0x20 - 0x14];
    Motion motion;
    char pad_92[0xA0 - 0x20 - sizeof(Motion)];
    State state;
    AimTarget *target;
    void *f_b0;
    char pad_b4[0xE4 - 0xB4];
    int f_e4;
    int f_e8;
};

struct Tuning {
    char pad_0[0xB4];
    float f_b4;
};

extern PathCount g_10723AC4;

extern Path *g_10723AC8;

extern Tuning g_10731D00[];

extern "C" void sub_D0AE0(Motion *, AimTarget *, float, float, float);

static inline Path *path_at(int i)
{
    return i >= 0 && i < g_10723AC4.count ? &g_10723AC8[i] : 0;
}

static inline void set_point(Point *to, float x, float y, float z)
{
    to->x = x;
    to->y = y;
    to->z = z;
}

extern "C" void sub_15FB48(Object *self)
{
    Config *config = ((Config *)sub_15F998((const char *)((unsigned int)self)));
    self->f_b0 = config->f_18;
    self->f_e4 = config->f_10;
    self->f_e8 = config->f_28;
    set_point(&self->body->target->a, config->point.x, config->point.y, config->point.z);
    if (self->f_b0) {
        Motion *motion = &self->motion;
        sub_D0AE0(motion, self->body->target, 0.0f, 1.0f, 0.05f);
        motion->path = path_at(self->body->path);
        motion->f_71 = 0;
    }
    State *state = &self->state;
    self->target = self->body->target;
    state->step = self->f_e8 == 1 || self->f_e8 == 2 ? 0 : 4;
    state->first = 1;
    state->time = g_10731D00->f_b4;
    self->node->flags |= 0x04000000;
}
