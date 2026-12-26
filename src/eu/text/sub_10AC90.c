/*
 * Target   : EU (BCES00052)
 * Address  : 0x0010AC90 (disc)
 * Extent   : 0x0010AC90 .. 0x0010ADB0 (288 bytes, 72 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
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
    char pad260[0x48];
    unsigned int f_2a8;
};
typedef struct {
    char pad_0[0x10];
    Unit *unit;
} Action;

extern unsigned char sub_11190(unsigned long long);
extern unsigned char sub_BEE18(Unit *, int, int);

static inline _Bool names(void *ref)
{
    return ref && sub_11190((unsigned)ref);
}

int sub_10AC90(Action *a)
{
    if (!names(a->unit->target))
        return 0;
    if (a->unit->f_2a8 & 8) {
        int id = a->unit->table->get(a->unit, 8);
        if (sub_BEE18(a->unit, id, 1))
            return 1;
    }
    int id = a->unit->table->get(a->unit, 7);
    return sub_BEE18(a->unit, id, 1);
}
