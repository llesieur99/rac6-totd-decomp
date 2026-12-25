#ifndef EU_SELECTION_RECORDS_H
#define EU_SELECTION_RECORDS_H
#define LOCAL __attribute__((visibility("hidden")))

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
    char pad68[280];
} Node;
typedef struct { Node *nodes; char pad[12]; unsigned limit; } Pool;
typedef struct { int group, current; } Cursor;
typedef struct { char pad[48]; Vec position; char rest[80]; } Point;

#ifdef __cplusplus
extern "C"
#endif
unsigned char sub_15B08(Selection *, Handle) LOCAL;
#endif
