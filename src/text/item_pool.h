#ifndef ITEM_POOL_H
#define ITEM_POOL_H

/*
 * The records of the pool at `g_1064FC80`, 0x180 bytes each, and the lookup
 * of one by its key.  Only the fields the including files reach are written.
 */

typedef float Vector __attribute__((vector_size(16)));

struct Matrix {
    Vector axes[3];
};

struct Position {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Model {
    char pad_0[0x79];
    unsigned char flags;
};

struct Kind {
    char pad_0[0x48];
    void *f_48;
    void *f_4c;
};

struct Item {
    Matrix matrix;
    Position position;
    char pad_40[0x10];
    unsigned short type;
    char pad_52[2];
    Kind *kind;
    char pad_58[0xC];
    unsigned int key;
    unsigned int flags;
    char pad_6c[0x14];
    Model *f_80;
    void *f_84;
    Model *f_88;
    char pad_8c[8];
    void *f_94;
    void *f_98;
    unsigned int state;
    char pad_a0[0x30];
    float scale;
    char pad_d4[0xAC];
};

struct ItemPool {
    Item *items;
    char pad_4[0xC];
    unsigned int limit;
    unsigned int f_14;
    unsigned int count;
    unsigned short *indices;
    char pad_20[0x5E0];
    void (*callback)(Item *);
};

extern "C" ItemPool g_1064FC80[];

static inline Item *find_item(unsigned int key)
{
    unsigned int index = key & 0xFFFF;
    if (index > g_1064FC80->limit)
        return 0;
    Item *item = g_1064FC80->items + index;
    return (Item *)((unsigned int)item
            & ~((int)((item->key - key) | (key - item->key)) >> 31));
}

#endif
