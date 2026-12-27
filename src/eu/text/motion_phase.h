#ifndef MOTION_PHASE_H
#define MOTION_PHASE_H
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
    _Bool flip;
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
    float time, value_c0;
    void *entry;
    Vec target;
    int index;
    unsigned short enabled;
    float value_e8;
} State;
extern struct { char pad[180]; float now; } g_10731D00;

static inline void change(Phase *p, int index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}
#endif
