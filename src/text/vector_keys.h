/* The parallel tables are indexed by 16-byte key and four-byte pointer. */
#ifndef RAC_VECTOR_KEYS_H
#define RAC_VECTOR_KEYS_H

typedef vector unsigned int V;

struct Key {
    unsigned long long high, low;
};

struct Object {
    char prefix[100];
    unsigned int flags;
};

struct Index {
    struct Object **objects;
    char gap[4];
    unsigned int count;
    char gap2[32];
    const V *keys;
};

extern struct Index g_1067BEA0;

#endif
