/*
 * Target   : EU (BCES00052)
 * Address  : 0x0010A288 (disc)
 * Extent   : 0x0010A288 .. 0x0010A3B0 (296 bytes, 74 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Callee   : `sub_CCBC8`, at 0x000CCBC8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

typedef struct Unit Unit;
typedef struct {
    char pad[88];
    int (*get)(Unit *, int);
} Table;
struct Unit {
    Table *table;
    char pad[0x254];
    char target[8];
};
typedef struct {
    char pad_0[0x10];
    Unit *unit;
    char pad_14[4];
    char f_18[0x4c];
    unsigned char f_64;
} Action;

extern unsigned char sub_11190(unsigned long long);
extern unsigned char sub_BEE18(Unit *, int, int);
extern unsigned char sub_CCBC8(void *);

static inline _Bool names(void *ref)
{
    return ref && sub_11190((unsigned)ref);
}

static inline int activate(Action *a, int kind)
{
    int id = a->unit->table->get(a->unit, kind);
    return sub_BEE18(a->unit, id, 1);
}

int sub_10A288(Action *a)
{
    if (!names(a->unit->target)) {
        if (activate(a, 3))
            return 1;
    }
    if (sub_CCBC8(a->f_18)) {
        if (a->f_64)
            return activate(a, 12);
        return activate(a, 15);
    }
    return 0;
}
