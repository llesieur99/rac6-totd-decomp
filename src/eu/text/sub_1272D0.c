/*
 * Target   : EU (BCES00052)
 * Address  : 0x001272D0 (disc)
 * Extent   : 0x001272D0 .. 0x00127408 (312 bytes, 78 instructions)
 * Callee   : `sub_19BF60`, at 0x0019BF60 (disc)
 * Callee   : `sub_126F0`, at 0x000126F0 (disc)
 * Callee   : `sub_19D270`, at 0x0019D270 (disc)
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
} Action;

extern void *sub_19BF60(Unit *, int, int);
extern _Bool sub_126F0(void *, float);
extern void sub_19D270(Unit *);
extern _Bool sub_BEE18(Unit *, int, int);

static inline _Bool ready(Unit *u)
{
    void *held = sub_19BF60(u, 0, 1);
    return held && sub_126F0(held, u->f_e28);
}

int sub_1272D0(Action *a)
{
    Unit *u = a->unit;
    if (!ready(u))
        return 0;
    if (u->f_e4f != 0) {
        a->unit->table->reset(a->unit);
        return 0;
    }
    {
        int id;
        sub_19D270(u);
        u = a->unit;
        id = u->table->query(u, 2);
        return sub_BEE18(a->unit, id, 1);
    }
}
