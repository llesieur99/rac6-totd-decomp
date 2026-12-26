/*
 * Target   : EU (BCES00052)
 * Address  : 0x00127E88 (disc)
 * Extent   : 0x00127E88 .. 0x00127F60 (216 bytes, 54 instructions)
 * The retail extent includes the alignment nop at 0x00127F5C.
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef unsigned long long Handle;
struct Unit;
struct UnitTable {
    char pad_0[0x58];
    int (*query)(struct Unit *, int);
};
struct Unit {
    struct UnitTable *table;
    char pad_4[0x254];
    Handle handle;
};
typedef struct {
    char pad_0[0x10];
    struct Unit *unit;
    int f_14;
    unsigned int flags;
} Action;

extern _Bool sub_11190(Handle *);
extern void sub_BEE18(struct Unit *, int, int);


static inline _Bool ready(Action *a)
{
    return a->unit && sub_11190(&a->unit->handle);
}

int sub_127E88(Action *a)
{
    if (ready(a) && (a->flags & 0x80)) {
        int id = a->unit->table->query(a->unit, 11);
        if (id != -1) {
            a->f_14 = 0;
            sub_BEE18(a->unit, id, 1);
            return 1;
        }
    }
    return 0;
}
