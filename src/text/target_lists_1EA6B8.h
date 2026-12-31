#ifndef TARGET_LISTS_1EA688_H
#define TARGET_LISTS_1EA688_H

typedef struct {
    void *object;
    char pad_4[4];
    int f_8;
    unsigned char f_c;
    char pad_d[3];
    int f_10;
} Target;

typedef struct __attribute__((aligned(16))) { float x, y, z, w; } Vec;
typedef struct { char pad_0[16]; } Box;

typedef struct {
    char pad_0[0x8];
    unsigned count_8;
    void *items_c[16];
    unsigned count_4c;
    void *items_50[8];
    unsigned count_70;
    void *items_74[73];
    unsigned count_198;
    void *items_19c[64];
    unsigned count_29c;
    void *items_2a0[128];
    unsigned count_4a0;
    void *items_4a4[64];
    unsigned count_5a4;
    void *items_5a8[216];
    unsigned count_908;
    void *items_90c[4];
    unsigned count_91c;
    void *items_920[1];
} TargetLists;

typedef struct { int count; } GroupCount;
extern GroupCount g_10723AC4;
extern Box *g_10723AC8;
extern "C" Target *sub_10A50(void *);
extern "C" int sub_10B60(void *, void *);
extern "C" unsigned char sub_10C30(Vec, Box *, int);

#endif
