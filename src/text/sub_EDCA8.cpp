/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_EDCA8`
 * Address  : 0x000EDCA8 (disc)
 * Extent   : 0x000EDCA8 .. 0x000EDE30 (392 bytes, 98 instructions)
 * Callee   : `sub_13F10`, at 0x00013F10 (disc)
 * Callee   : `sub_12170`, at 0x00012170 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890C38, 0x00890C3C (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_EDCA8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "actor_bounds.h"

struct Path { char data[16]; };
struct PathCount { int count; };
struct Object {
    char pad_0[0x10];
    Body *body;
    char pad_14[0xA8 - 0x14];
    float f_a8;
    AimTarget *target;
};

extern "C" {
extern PathCount g_10723AC4;
extern Path *g_10723AC8;
float sub_13F10(Path *, const BodyPosition &, int, int);
BodyPosition sub_12170(Path *, float);
void sub_EDCA8(Object *);
}

static inline int path_count()
{
    return g_10723AC4.count;
}

static inline Path *path_at(int i)
{
    return i >= 0 && i < path_count() ? &g_10723AC8[i] : 0;
}

void sub_EDCA8(Object *self)
{
    Body *body = self->body;
    aim(body, &body->f_598, 1);
    self->f_a8 = 0.0f;
    Body *current = self->body;
    self->target = current->target;
    current->target = 0;
    current = self->body;
    Path *path = path_at(current->path);
    if (path) {
        self->f_a8 = sub_13F10(path, current->moby->position, 0, 0);
        self->body->moby->position = sub_12170(path, self->f_a8);
    }
    current = self->body;
    current->f_80f = 0;
    current->f_80e = 1;
}
