/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_139D20`: a routine of three calls and three branches.
 * * `sub_139F10`: a routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_139D20`
 * Address  : 0x00139D20 (disc)
 * Extent   : 0x00139D20 .. 0x00139F10 (496 bytes, 124 instructions)
 * Symbol   : `sub_139F10`
 * Address  : 0x00139F10 (disc)
 * Extent   : 0x00139F10 .. 0x00139F60 (80 bytes, 20 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_E0F78`, at 0x000E0F78 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008921DC, 0x008921E4, 0x008921E8, 0x008921EC,
 *            0x008921F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_139D20.cpp
 *
 * The source of `sub_139D20` and `sub_139F10` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "vec4.h"

typedef struct Owner Owner;

typedef struct {
    char pad[88];
    int (*select)(Owner *, int);
} Table;

struct Owner {
    Table *table;
};

typedef struct {
    char pad[16];
    Vec4 turn;
    char pad20[16];
    Vec4 position;
} Node;

typedef struct {
    char pad[4];
    Node *node;
    char pad8[8];
    Owner *owner;
    char pad14[0x80 - 0x14];
    Vec4 goal;
} State;

extern unsigned int g_106755B0;

extern "C" Vec4 sub_11AC0(const Vec4 *, const Vec4 *);

extern "C" bool sub_BEE48(Owner *, int, int);

static inline Vec4 subtract(const Vec4 *a, const Vec4 *b)
{
    Vec4 r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}

static inline float rand_float(float lo, float hi)
{
    unsigned int next = g_106755B0 * 0x343FD + 0x269EC3;
    g_106755B0 = next >> 1;
    return (float)(next >> 8) * 5.9604645e-08f * (hi - lo) + lo;
}

extern "C" int sub_139D20(State *s)
{
    Vec4 turn, d;
    d = subtract(&s->goal, &s->node->position);
    turn = s->node->turn;
    d = sub_11AC0(&d, &turn);
    float sq = d.x * d.x + d.y * d.y + d.z * d.z;
    float r = rand_float(0.0f, 1.0f);
    if (sq < 0.01f) {
        int action = s->owner->table->select(s->owner, 18);
        if (r < 0.15f) {
            bool fail = 0;
            if (!sub_BEE48(s->owner, action, 1))
                fail = 1;
            return !fail;
        }
    }
    return 0;
}

extern "C" unsigned char sub_E0F78(void *);

extern "C" int sub_139F10(void *p0)
{
    unsigned char r0 = ((unsigned char)sub_139D20((State *)p0));
    if (r0 == 0) {
        unsigned char r1 = sub_E0F78(p0);
        return (unsigned char)r1;
    } else {
        return 1;
    }
}
