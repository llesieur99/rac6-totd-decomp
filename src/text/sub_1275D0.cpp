/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The retail extent includes the alignment nop at 0x0012773C.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1275D0`
 * Address  : 0x001275D0 (disc)
 * Extent   : 0x001275D0 .. 0x00127710 (320 bytes, 80 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1275D0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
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

extern "C" void sub_BEE48(Unit *, int, int);

static inline int activate(Action *a, int id)
{
    if (id != -1) {
        sub_BEE48(a->unit, id, 1);
        return 1;
    }
    return 0;
}

extern "C" int sub_1275D0(Action *a)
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
