/*
 * Target   : EU (BCES00052)
 * Address  : 0x001275A0 (disc)
 * Extent   : 0x001275A0 .. 0x001276E0 (320 bytes, 80 instructions)
 * The retail extent includes the alignment nop at 0x001276DC.
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct Unit Unit;
struct UnitTable {
    char pad_0[0x18];
    void (*reset)(Unit *);
    char pad_1c[0x3C];
    int (*query)(Unit *, int);
};
struct Unit {
    struct UnitTable *table;
    char pad_4[0x10];
    void *moby;
    char pad_18[0xE10];
    float f_e28;
    char pad_e2c[0x23];
    unsigned char f_e4f;
    char pad_e50[2];
    unsigned char f_e52;
};
typedef struct {
    char pad_0[0x10];
    Unit *unit;
    char pad_14[4];
    unsigned int flags;
} Action;

extern void sub_BEE18(Unit *, int, int);

static inline int activate(Action *a, int id)
{
    if (id != -1) {
        sub_BEE18(a->unit, id, 1);
        return 1;
    }
    return 0;
}

int sub_1275A0(Action *a)
{
    Unit *u = a->unit;
    int id = 933;
    if (u->f_e4f != 0) {
        if (u->f_e52 != 0)
            id = u->table->query(u, 15);
        return activate(a, id);
    }
    if ((a->flags & 0x240) == 0x240)
        return activate(a, u->table->query(u, 15));
    return 0;
}
