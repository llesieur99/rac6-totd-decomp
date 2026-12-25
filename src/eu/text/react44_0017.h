struct Source;
struct Part;
/* A reaction an owner makes about a node, shared by the routines that send
 * one.  The names of the types and fields are provisional. */
#ifndef EU_REACT44_H
#define EU_REACT44_H

#include "vec4.h"

struct Node {
    char pad0[48];
    Vec4 position;
    struct Source *source;
    char pad44[12];
    unsigned short id;
    char pad52[6];
    unsigned int next;
    char pad5c[8];
    unsigned int key;
    char pad68[24];
    struct Part *first;
    char pad84[4];
    struct Part *second;
    char pad8c[244];
};

struct NodePool {
    Node *nodes;
    char pad4[12];
    unsigned int limit;
};

/* 44 bytes, handed on whole. */
struct Reaction {
    int words[11];
};

struct QueryContext {
    QueryContext(int, int, int);
    ~QueryContext();
    char pad0[16];
    Node *entry;
    char pad14[20];
};

struct Reactor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad4[16];
    Node *node;
    char pad18[60];
    float amount;
};

extern "C" {
extern NodePool g_1064FC80;
void sub_BBAB8(Reaction *);
void sub_BBB48(Reaction *, Node *, int);
void sub_BB9A8(Reaction *, float, unsigned int, int, int, float);
void sub_B9DC8(const Vec4 *, float, QueryContext *, const Reaction *);
}

/* The node a key names, or none. */
static inline Node *lookup(unsigned int key)
{
    unsigned int index = key & 0xffff;
    if (index > g_1064FC80.limit)
        return 0;
    Node *node = &g_1064FC80.nodes[index];
    int different = (int)((node->key - key) | (key - node->key)) >> 31;
    return (Node *)((unsigned int)node & ~different);
}

/* `a` if it names a node, else `b`. */
static inline Node *either(Node *a, Node *b)
{
    long long given = -(long long)(unsigned int)a >> 63;
    return (Node *)((unsigned int)b - (((unsigned int)b - (unsigned int)a) & given));
}

/* The node the given one refers to, or itself. */
static inline Node *subject_of(Node *node)
{
    return either(lookup(node->next), node);
}

#endif
