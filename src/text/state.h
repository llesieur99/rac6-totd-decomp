#ifndef STATE_H
#define STATE_H
#include "records.h"

typedef struct Owner Owner;
struct OwnerTable {
    char pad[76];
    int (*get)(Owner *, int);
    char pad50[4];
    void (*delta)(Owner *, const Vec *);
    void (*update)(Owner *, float, const Vec *);
};
struct Owner { struct OwnerTable *table; char pad[108]; Selection selection; };
typedef struct {
    char pad[4];
    Node *node;
    char pad8[8];
    Owner *owner;
    char pad14[28];
    Vec position;
    unsigned char count, flag;
} State;
#endif
