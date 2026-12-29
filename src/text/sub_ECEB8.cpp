/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_ECEB8`
 * Address  : 0x000ECEB8 (disc)
 * Extent   : 0x000ECEB8 .. 0x000ED078 (448 bytes, 112 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890C0C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_ECEB8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "vec4.h"
typedef struct Owner Owner;
typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;
struct Owner { Table *table; char pad4[596]; unsigned long long handle; };
typedef struct { char pad[16]; Vec4 turn; char pad20[16]; Vec4 position; } Node;
typedef struct {
    char pad[4]; Node *node; char pad8[8]; Owner *owner;
    char pad14[0x80 - 0x14]; Vec4 goal;
    char pad90[0xf2 - 0x90]; unsigned char ff2;
} State;
extern "C" Vec4 sub_11AC0(const Vec4 *, const Vec4 *);
extern "C" unsigned char sub_11190(unsigned long long *);
extern "C" bool sub_BEE48(Owner *, int, int);

static inline Vec4 subtract(const Vec4 *a, const Vec4 *b)
{
    Vec4 r;
    r.x = a->x-b->x;
    r.y = a->y-b->y;
    r.z = a->z-b->z;
    r.w = a->w-b->w;
    return r;
}

static inline bool activate(State *s, int id)
{
    int action = s->owner->table->select(s->owner, id);
    return sub_BEE48(s->owner, action, 1);
}

static inline bool moving(unsigned long long *h)
{
    return h && sub_11190(h);
}

extern "C" int sub_ECEB8(State *s)
{
    Vec4 turn, d;
    bool result = 0;
    d = subtract(&s->goal, &s->node->position);
    turn = s->node->turn;
    d = sub_11AC0(&d, &turn);
    float square = d.x * d.x + d.y * d.y + d.z * d.z;
    if (!s->ff2 && square < 0.15f) {
        if (moving(&s->owner->handle))
            result = activate(s, 13);
        else
            result = sub_BEE48(s->owner, 995, 1);
    }
    return result;
}
