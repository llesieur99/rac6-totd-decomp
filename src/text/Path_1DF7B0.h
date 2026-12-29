/* The paths the routines at 0x001DF7B0 and 0x001DF908 follow.  The names are
 * provisional. */
#ifndef PATH_1DF7B0_H
#define PATH_1DF7B0_H

#include "Task_1DF1F0.h"

struct Path {
    int words[4];
};

struct Paths {
    Path *items;
};

struct PathCount {
    int count;
};

struct Point {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Body {
    char pad0[0x30];
    Point position;
};

extern "C" PathCount g_10723AC4;
extern "C" Paths g_10723AC8;
extern "C" float sub_13800(Path *, int);
extern "C" float sub_107C0(float, float, float *, float, float, float, float);
extern "C" float sub_11770(Path *, float, float, int, int);
extern "C" Point sub_12730(Path *, float, int);
extern "C" void sub_13960(Body *);
extern "C" float sub_11860(Path *, float, float, int);

static inline Path *lookup_path(int index)
{
    if (index >= 0 && index < g_10723AC4.count)
        return &g_10723AC8.items[index];
    return 0;
}

#endif
