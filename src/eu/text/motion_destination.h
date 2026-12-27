#include "actor.h"

typedef struct {
    char pad[0x10];
    Vec up;
    char pad20[0x10];
    Vec position;
} Node;

typedef struct {
    char pad[0x20];
    Vec destination;
    Vec focus;
    char pad40[0x20];
} Motion;

typedef struct {
    char pad[4];
    Node *node;
    char pad8[8];
    Unit *unit;
    char pad14[12];
    Motion motion;
    Phase phase;
    char pad8c[4];
    Vec destination;
    float elapsed;
} Action;

extern Vec sub_13310(Handle *);
