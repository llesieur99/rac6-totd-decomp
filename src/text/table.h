#ifndef SLOT_TABLE_H
#define SLOT_TABLE_H

typedef unsigned long long Handle;

typedef struct {
    char pad0[0x544];
    unsigned char busy;
} Actor;

typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Vec;

typedef struct {
    char pad0[16];
    Vec turn;
    Vec axis;
    Vec position;
    Actor *actor;
    char pad44[4];
    Handle handle;
    char pad50[20];
    unsigned key;
    char pad68[280];
} Node;

typedef struct {
    Node *nodes;
    char pad[12];
    unsigned limit;
} Pool;

typedef union {
    Handle value;
    struct {
        unsigned int high;
        unsigned int shift;
    } words;
} ShiftInfo;

typedef struct {
    Handle current;
    Handle items[6];
    unsigned count;
} Table;

typedef struct {
    char pad0[64];
    Actor *actor;
    char pad44[4];
    Handle handle;
} Source;

extern const Handle g_10027BE0;
extern const ShiftInfo g_10027BC0;
extern Pool g_1064FC80;
extern Handle g_10650288;

static inline Node *lookup(Handle h)
{
    unsigned limit = g_1064FC80.limit;
    unsigned key = (h & g_10027BE0) >> g_10027BC0.words.shift;
    unsigned index = key & 0xffff;
    if (limit < index)
        return 0;
    Node *node = &g_1064FC80.nodes[index];
    int mask = (int)((node->key - key) | (key - node->key)) >> 31;
    return (Node *)((unsigned)node & ~mask);
}

static inline Node *lookup64(Handle h)
{
    unsigned limit = g_1064FC80.limit;
    unsigned key = (h & g_10027BE0) >> g_10027BC0.value;
    unsigned index = key & 0xffff;
    if (limit < index)
        return 0;
    Node *node = &g_1064FC80.nodes[index];
    int mask = (int)((node->key - key) | (key - node->key)) >> 31;
    return (Node *)((unsigned)node & ~mask);
}

#endif
