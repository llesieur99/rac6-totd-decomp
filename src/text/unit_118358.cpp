/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_118358`: a routine of two calls.
 * * `sub_1183C8`: a routine of five calls and two branches.
 * * `sub_1185D0`: a routine of three calls and two branches.
 * * `sub_118688`: a routine of four calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_118358`
 * Address  : 0x00118358
 * Extent   : 0x00118358 .. 0x001183C4 (108 bytes, 27 instructions)
 * Symbol   : `sub_1183C8`
 * Address  : 0x001183C8 (disc)
 * Extent   : 0x001183C8 .. 0x001185D0 (520 bytes, 130 instructions)
 * Symbol   : `sub_1185D0`
 * Address  : 0x001185D0
 * Extent   : 0x001185D0 .. 0x00118688 (184 bytes, 46 instructions)
 * Symbol   : `sub_118688`
 * Address  : 0x00118688 (disc)
 * Extent   : 0x00118688 .. 0x00118738 (176 bytes, 44 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_C9A38`, at 0x000C9A38 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_CCBF8`, at 0x000CCBF8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_118358.cpp
 *
 * The source of `sub_1183C8` and `sub_118688` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "move.h"

struct sub_118358_s0;

struct sub_118358_s1;

struct sub_118358_s2;

struct sub_118358_s0 {
    char pad_0[0x58];
    char *f_58;
};

struct sub_118358_s1 {
    struct sub_118358_s0 *f_0;
};

struct sub_118358_s2 {
    char pad_0[0x10];
    struct sub_118358_s1 *f_10;
};

extern "C" unsigned char sub_BEE48(void *, int, int);

extern "C" unsigned char sub_118358(struct sub_118358_s2 *p0)
{
    int r0 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 0xC);
    unsigned char r1 = sub_BEE48(p0->f_10, (int)r0, 1);
    return r1;
}

typedef struct Owner Owner;

typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;

struct Owner { Table *table; char pad[596], ref[744], field540[1]; };

typedef struct { char pad[16]; Vec turn, axis, position; } Node;

typedef struct { char pad[4]; Node *node; char pad8[8]; Owner *owner; char gap[104]; float range; } State;

extern "C" Vec sub_13310(void *);

extern "C" Vec sub_11AC0(const Vec *, const Vec *);

extern "C" unsigned char sub_C9A38(void *, Owner *);

extern "C" int sub_1183C8(State *self)
{
    Vec target = sub_13310(self->owner->ref);
    Vec turn, d = vec_sub(&target, &self->node->position);
    turn = self->node->turn;
    d = sub_11AC0(&d, &turn);
    float x = d.x, y = d.y, z = d.z;
    if (sub_C9A38(self->owner->field540, self->owner))
        return 0;
    if (x*x + y*y + z*z < self->range*self->range) {
        Owner *owner = self->owner;
        int index = owner->table->select(owner, 17);
        return sub_BEE48((void *)self->owner, index, 1);
    }
    return 0;
}

struct sub_1185D0_s0;

struct sub_1185D0_s1;

struct sub_1185D0_s2;

struct sub_1185D0_s0 {
    struct sub_1185D0_s1 *f_0;
};

struct sub_1185D0_s1 {
    char pad_0[0x58];
    char *f_58;
};

struct sub_1185D0_s2 {
    char pad_0[0x10];
    struct sub_1185D0_s0 *f_10;
};

extern "C" unsigned char sub_11190(void *);

extern "C" int sub_1185D0(struct sub_1185D0_s2 *p0)
{
    char *q0 = (char *)p0->f_10 + 0x258;
    if (q0 != 0 && sub_11190(q0) != 0) {
        return 0;
    }
    int r1 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 0x14);
    unsigned char r2 = sub_BEE48(p0->f_10, (int)r1, 1);
    return (unsigned char)r2;
}

extern "C" unsigned char sub_CCBF8(void *);

extern "C" int sub_118688(char *a)
{
    if (((unsigned char)sub_1185D0((struct sub_1185D0_s2 *)a)))
        return 1;
    if (!sub_CCBF8(a+24))
        return 0;
    if (((unsigned char)sub_1183C8((State *)a)))
        return 1;
    return sub_118358((struct sub_118358_s2 *)a);
}
