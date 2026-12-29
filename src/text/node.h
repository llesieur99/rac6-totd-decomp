/* The pool of the level's nodes and the lookup of one by its handle. */
#ifndef CLUE_NODE_H
#define CLUE_NODE_H
#include "user.h"
struct Pool { Node *nodes; char pad_4[12]; unsigned last; };
struct ShiftInfo { unsigned long long shift; };
extern "C" Pool g_1064FC80;
extern "C" const Handle g_10027BE0;
extern "C" const ShiftInfo g_10027BC0;

static inline Node *lookup(unsigned key)
{
    unsigned index = key & 0xFFFF;
    if (index > g_1064FC80.last)
        return 0;
    Node *n = &g_1064FC80.nodes[index];
    int mask = (int)((n->key - key) | (key - n->key)) >> 31;
    return (Node *)((unsigned)n & ~mask);
}
static inline unsigned key_of(const Handle &h)
{
    return (h.v & g_10027BE0.v) >> g_10027BC0.shift;
}
#endif
