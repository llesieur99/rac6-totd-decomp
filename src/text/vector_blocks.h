/* Observed prefix of a coefficient record with a 256-byte stride. */
#ifndef RAC_VECTOR_BLOCKS_H
#define RAC_VECTOR_BLOCKS_H

typedef vector float V;

union Block {
    V vectors[4];
    unsigned int words[16];
};

struct Entry {
    V a[4];
    union Block b;
    V rest[8];
};

#endif
