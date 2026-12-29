/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The retail extent includes the alignment nop at 0x00127FBC.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x00127EB8 (disc)
 * Extent   : 0x00127EB8 .. 0x00127F90 (216 bytes, 54 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_127EB8.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 *
 * The file is in C, though the game's own files are C++ where this
 * function lies: the same statements in C++ give other bytes, and no C++
 * form that gives the disc's is known (docs/COMPILER.md, the language of
 * the game's files).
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
extern void sub_BEE48(struct Unit *, int, int);

static inline _Bool ready(Action *a)
{
    return a->unit && sub_11190(&a->unit->handle);
}

int sub_127EB8(Action *a)
{
    if (ready(a) && (a->flags & 0x80)) {
        int id = a->unit->table->query(a->unit, 11);
        if (id != -1) {
            a->f_14 = 0;
            sub_BEE48(a->unit, id, 1);
            return 1;
        }
    }
    return 0;
}
