/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and ten branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C2D60`
 * Address  : 0x000C2D60
 * Extent   : 0x000C2D60 .. 0x000C2F08 (424 bytes, 106 instructions)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008901D0, 0x00890208, 0x0089020C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C2D60.cpp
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

#include "actor.h"

typedef struct {
    char pad[4];
    unsigned short *indices;
    char pad8[2];
    unsigned short count;
    char rest[4];
} PointList;
typedef struct {
    char pad[48];
    Vec position;
    char rest[80];
} Point;

extern Point *g_10723AC0;

static inline Point *point(int index)
{
    return index == -1 ? 0 : &g_10723AC0[index];
}

static inline float distance2(const Vec *a, const Vec *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return x * x + y * y + z * z;
}

extern "C" Vec sub_C2D60(PointList *list, const Vec *near, const Vec *far)
{
    unsigned count = list->count;
    if (count == 1)
        return point(list->indices[0])->position;

    Point *furthest = 0;
    Point *closest = 0;
    unsigned i;
    float nearest = 0x1p64f;
    for (i = 0; i < count; ++i) {
        Point *candidate = point(list->indices[i]);
        float distance = distance2(&candidate->position, near);
        if (distance < nearest) {
            nearest = distance;
            closest = candidate;
        }
    }

    float most = -1.0f;
    for (i = 0; i < count; ++i) {
        Point *candidate = point(list->indices[i]);
        if (candidate == closest)
            continue;
        float distance = distance2(&candidate->position, far);
        if (distance > most) {
            most = distance;
            furthest = candidate;
        }
    }
    return furthest->position;
}
