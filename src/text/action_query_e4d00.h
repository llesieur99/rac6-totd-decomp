#ifndef ACTION_QUERY_E4D00_H
#define ACTION_QUERY_E4D00_H

typedef unsigned char Byte;
typedef struct Unit Unit;
typedef struct Entry Entry;
typedef struct {
    char pad[88];
    int (*query)(Unit *, int);
} Table;

struct Unit {
    Table *table;
    char pad4[16];
    Entry *entry;
};

extern "C" Byte sub_BEE48(Unit *, int, int);
#endif
