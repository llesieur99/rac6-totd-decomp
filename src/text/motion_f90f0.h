#ifndef MOTION_F90F0_H
#define MOTION_F90F0_H
#include "actor_bounds.h"
typedef BodyPosition Vec;
typedef struct { int index; float start; unsigned char fresh; } Phase;
typedef struct {
    char pad[28];
    unsigned value;
    char pad20[32];
    void *entry;
    char pad44[12];
    Vec axis;
    char pad60[16];
    unsigned char active, enabled;
    bool flip;
} Motion;
typedef struct {
    char pad[4];
    struct BodyMoby *node;
    char pad8[8];
    Body *body;
    char pad14[12];
    Motion motion;
    Phase phase;
    unsigned fieldac;
    int next;
    unsigned value;
    float delay;
    void *entry;
    Vec target;
    unsigned short enabled;
} State;
extern struct { char pad[180]; float now; } g_10731D00;

static inline void change(Phase *p, int index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}
#endif
