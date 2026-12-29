#ifndef C_TARGET_H
#define C_TARGET_H

#include "actor.h"

typedef struct { Handle handle; Word flags; } Reference;
typedef struct {
    char pad[0x14];
    char region[0x64];
    Word flags;
} TargetFilter;
typedef struct {
    char pad[8];
    char messages[0xc];
    Entry *entry;
    char pad18[0x210];
    TargetFilter filter;
    char pad2a4[0x314];
    int state;
} TargetOwner;

extern "C" void sub_C11E0(TargetOwner *, HandleRef);

#endif
