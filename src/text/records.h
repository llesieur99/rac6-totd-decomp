#ifndef SELECTION_RECORDS_H
#define SELECTION_RECORDS_H

typedef unsigned long long Handle;
typedef struct { unsigned words[3]; } Record __attribute__((aligned(8)));
typedef struct __attribute__((aligned(16))) { float x, y, z, w; } Vec;
typedef struct {
    union { Record value; Handle handle; } record;
    int index;
    void *first, *second;
} Selection;
typedef struct { unsigned short pad[2], count, rest[2]; } Group;
typedef struct Unit Unit;
typedef struct {
    char pad[48];
    Vec position;
    Unit *unit;
    char pad44[4];
    Handle handle;
    char pad50[20];
    unsigned key;
    unsigned flags; char pad6C[92]; void *object; char padCC[180];
} Node;
typedef struct { Node *nodes; char pad[12]; unsigned limit; } Pool;
typedef struct { int group, current; } Cursor;
typedef struct { char pad[48]; Vec position; char rest[80]; } Point;

#ifdef __cplusplus
extern "C"
#endif
extern "C" unsigned char sub_15B08(Selection *, Handle);
#endif
