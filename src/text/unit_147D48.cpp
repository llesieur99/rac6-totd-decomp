/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_147D48`: a routine of two calls.
 * * `sub_147DB8`: a routine of three calls and two branches.
 * * `sub_147EF8`: a routine of five calls and two branches.
 * * `sub_148100`: a routine of four calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_147D48`
 * Address  : 0x00147D48
 * Extent   : 0x00147D48 .. 0x00147DB4 (108 bytes, 27 instructions)
 * Symbol   : `sub_147DB8`
 * Address  : 0x00147DB8
 * Extent   : 0x00147DB8 .. 0x00147E70 (184 bytes, 46 instructions)
 * Symbol   : `sub_147EF8`
 * Address  : 0x00147EF8 (disc)
 * Extent   : 0x00147EF8 .. 0x00148100 (520 bytes, 130 instructions)
 * Symbol   : `sub_148100`
 * Address  : 0x00148100 (disc)
 * Extent   : 0x00148100 .. 0x001481B0 (176 bytes, 44 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_C9A38`, at 0x000C9A38 (disc)
 * Callee   : `sub_CCBF8`, at 0x000CCBF8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_147D48.cpp
 *
 * The source of `sub_147EF8` and `sub_148100` is by cadelass, who wrote it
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

struct sub_147D48_s0;

struct sub_147D48_s1;

struct sub_147D48_s2;

struct sub_147D48_s0 {
    char pad_0[0x58];
    char *f_58;
};

struct sub_147D48_s1 {
    struct sub_147D48_s0 *f_0;
};

struct sub_147D48_s2 {
    char pad_0[0x10];
    struct sub_147D48_s1 *f_10;
};

extern "C" unsigned char sub_BEE48(void *, int, int);

extern "C" unsigned char sub_147D48(struct sub_147D48_s2 *p0)
{
    int r0 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 0xC);
    unsigned char r1 = sub_BEE48(p0->f_10, (int)r0, 1);
    return r1;
}

struct sub_147DB8_s0;

struct sub_147DB8_s1;

struct sub_147DB8_s2;

struct sub_147DB8_s0 {
    struct sub_147DB8_s1 *f_0;
};

struct sub_147DB8_s1 {
    char pad_0[0x58];
    char *f_58;
};

struct sub_147DB8_s2 {
    char pad_0[0x10];
    struct sub_147DB8_s0 *f_10;
};

extern "C" unsigned char sub_11190(void *);

extern "C" int sub_147DB8(struct sub_147DB8_s2 *p0)
{
    char *q0 = (char *)p0->f_10 + 0x258;
    if (q0 != 0 && sub_11190(q0) != 0) {
        return 0;
    }
    int r1 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 0x14);
    unsigned char r2 = sub_BEE48(p0->f_10, (int)r1, 1);
    return (unsigned char)r2;
}

typedef struct Owner Owner;

typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;

struct Owner { Table *table; char pad[596], ref[744], field540[1]; };

typedef struct { char pad[16]; Vec turn, axis, position; } Node;

typedef struct { char pad[4]; Node *node; char pad8[8]; Owner *owner; char gap[104]; float range; } State;

extern "C" Vec sub_13310(void *);

extern "C" Vec sub_11AC0(const Vec *, const Vec *);

extern "C" unsigned char sub_C9A38(void *, Owner *);

extern "C" int sub_147EF8(State *self)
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

extern "C" unsigned char sub_CCBF8(void *);

extern "C" int sub_148100(char *a)
{
    if (((unsigned char)sub_147DB8((struct sub_147DB8_s2 *)a)))
        return 1;
    if (!sub_CCBF8(a+24))
        return 0;
    if (((unsigned char)sub_147EF8((State *)a)))
        return 1;
    return sub_147D48((struct sub_147D48_s2 *)a);
}
