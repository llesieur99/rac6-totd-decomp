#ifndef EU_ACTOR_TRANSFORM_H
#define EU_ACTOR_TRANSFORM_H

#include "vec_aligned.h"

typedef union {
    Vec row[3];
    vector unsigned int quad[3];
} Rotation;

struct ModelData {
    char pad[0x40];
    char *table;
};

typedef struct {
    Rotation rotation;
    Vec pos;
    char pad_40[0x14];
    struct ModelData *model;
} Moby;

typedef struct {
    unsigned short a, b;
} EffectKey;

typedef struct Actor {
    char pad[0x14];
    Moby *moby;
    char pad_18[0x5be - 0x18];
    EffectKey effect;
    char pad_5c2[2];
    struct Actor *other;
    Moby *target;
    char pad_5cc[0x34];
    float timer;
    char pad_604[8];
    unsigned char f_60c;
    char pad_60d[0x864 - 0x60d];
    unsigned char state;
} Actor;

typedef struct Controller {
    struct Methods *methods;
    void *f_4;
    char pad_8[8];
    Actor *actor;
    char pad_14[0xc];
    Vec pos;
    Rotation rotation;
} Controller;

struct Methods {
    char pad[0x24];
    void (*f_24)(Controller *);
};

#endif
