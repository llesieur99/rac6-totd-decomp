#ifndef PARTS_H
#define PARTS_H

struct Part {
    char pad_0[0x240];
    int f_240, index;
    char pad_248[8];
};
struct Table {
    struct Part *parts;
    char pad_4[8];
    unsigned char count;
};
struct Model {
    char pad_0[0x44];
    struct Table *table;
};

/* Both arguments are locals. A failed lookup yields null. */
#define GET_PART(t, i) \
    ((unsigned int)(i) < (t)->count && (t)->parts[(i)].f_240 != -1 \
        ? &(t)->parts[(i)] : 0)

#endif
