#ifndef NODE_LOOKUP_H
#define NODE_LOOKUP_H
#include "records.h"

static inline Node *lookup(Pool *pool, unsigned key)
{
    unsigned index = key & 0xffff;
    if (index > pool->limit)
        return 0;
    Node *node = &pool->nodes[index];
    int mask = (int)((node->key - key) | (key - node->key)) >> 31;
    return (Node *)((unsigned)node & ~mask);
}

#endif
