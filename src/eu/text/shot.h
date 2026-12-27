/* An object that drives a mover held by its owner.  EU (BCES00052).
 * Names and layouts are provisional. */
#ifndef EU_SHOT_H
#define EU_SHOT_H
#define LOCAL __attribute__((visibility("hidden")))
#ifdef __cplusplus
#define _Bool bool
#endif

typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Vec;

typedef struct {
    float x, y, z;
} Point;

/* The mover of src/eu/text/mover.h, the fields used here. */
typedef struct {
    char pad0[0x40];
    Vec pos;
    Vec last;
    char pad60[0x39];
    _Bool active;
} Mover;

typedef struct {
    char pad0[0x1D4];
    Point position;
} Body;

struct Node;

typedef struct {
    char pad0[0x14];
    struct Node *node;
    char pad18[0x538];
    Body *body;
    char pad554[0x2CC];
    Vec look;
    char pad830[0x30];
    Mover mover;
    char pad900[0x10];
    _Bool moving;
} Owner;

typedef struct {
    unsigned int state;
    float since;
    _Bool fresh;
} Phase;

/* The part of the object handed to the flight routines. */
typedef struct {
    char pad0[0x60];
    float time;
    char pad64[0xE];
    unsigned char turned;
    char pad73[0xD];
} Flight;

typedef struct {
    char pad0[0xB4];
    float now;
} Clock;

struct Model {
    char pad0[0x40];
    char *clips;
};

typedef struct Node {
    char pad0[0x10];
    Vec up;
    Vec forward;
    char pad30[0x24];
    struct Model *model;
} Node;

typedef struct Shot {
    char pad0[4];
    Node *node;
    char pad8[8];
    Owner *owner;
    char pad14[0xC];
    Flight flight;
    Phase phase;
    void *target;
    Vec toward;
    Vec aim;
    Point hit;
} Shot;

#endif
