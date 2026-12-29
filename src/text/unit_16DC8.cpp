/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_16DC8`: a routine of two calls and one branch.
 * * `sub_16FC0`: a routine of five calls and one branch.
 * * `sub_17198`: a routine of three calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_16DC8`
 * Address  : 0x00016DC8
 * Extent   : 0x00016DC8 .. 0x00016E38 (112 bytes, 28 instructions)
 * Symbol   : `sub_17198`
 * Address  : 0x00017198
 * Extent   : 0x00017198 .. 0x00017238 (160 bytes, 40 instructions)
 * Symbol   : `sub_16FC0`
 * Address  : 0x00016FC0
 * Extent   : 0x00016FC0 .. 0x00017114 (340 bytes, 85 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_15870`, at 0x00015870 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888044, 0x00888048, 0x0088804C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_16DC8.cpp
 *
 * The source of `sub_16FC0` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file.  The names, the
 * types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "state.h"

struct sub_17198_s0;

struct sub_17198_s1;

extern "C" void sub_11230(void *, void *, float, float, float);

extern "C" int sub_14A48(void *, int);

extern "C" void sub_16DC8(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x10);
    int r0 = sub_14A48(v0, 7);
    if (r0 != -1) {
        char *v1 = *(char *const *)(v0 + 0x14);
        char *v2 = *(char *const *)(v1 + 0x54);
        sub_11230(v1,
                  (void *)((r0 << 5) + *(const unsigned int *)(v2 + 0x40)),
                  0.0f,
                  1.0f,
                  0.05f);
    }
}

struct sub_17198_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_17198_l0 {
    unsigned long long f_0;
    unsigned int f_8;
};

struct sub_17198_s0 {
    unsigned long long f_0;
    unsigned int f_8;
};

struct sub_17198_s1 {
    char pad_0[0x10];
    char *f_10;
    char pad_14[0x1C];
    struct sub_17198_ivec4 f_30;
    unsigned char f_40;
    unsigned char f_41;
};

extern "C" void sub_13310(struct sub_17198_ivec4 *, void *);

extern "C" void sub_15870(struct sub_17198_l0 *, void *);

extern "C" void sub_17198(struct sub_17198_s1 *p0)
{
    struct sub_17198_l0 l0;
    struct sub_17198_ivec4 l1;
    sub_16DC8((char *)p0);
    char *v0 = p0->f_10;
    struct sub_17198_s0 *q0 = (struct sub_17198_s0 *)((char *)p0 + 0x18);
    char *q1 = v0 + 0x70;
    sub_15870(&l0, q1);
    q0->f_0 = l0.f_0;
    q0->f_8 = l0.f_8;
    sub_13310(&l1, q0);
    p0->f_30 = l1;
    p0->f_40 = 0;
    p0->f_41 = 0;
}

extern "C" unsigned char sub_11330(Node *);

extern "C" float sub_12B60(Node *);

static inline Vec subtract(const Vec *a, const Vec *b)
{
    Vec delta = {a->x - b->x, a->y - b->y, a->z - b->z, a->w - b->w};
    return delta;
}

extern "C" void sub_16FC0(State *self)
{
    if (sub_11330(self->node)) {
        sub_16DC8((char *)self);
        ++self->count;
    }
    Vec delta = subtract(&self->position, &self->node->position);
    self->owner->table->delta(self->owner, &delta);
    float value = sub_12B60(self->node);
    self->owner->table->update(self->owner, value, &self->position);
}
