/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_10A2B8`
 * Address  : 0x0010A2B8 (disc)
 * Extent   : 0x0010A2B8 .. 0x0010A3E0 (296 bytes, 74 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_CCBF8`, at 0x000CCBF8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_10A2B8.cpp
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

extern "C" unsigned char sub_11190(unsigned long long);
extern "C" unsigned char sub_BEE48(Unit *, int, int);
extern "C" unsigned char sub_CCBF8(void *);

static inline bool names(void *ref)
{
    return ref && sub_11190((unsigned)ref);
}

static inline int activate(Action *a, int kind)
{
    int id = a->unit->table->get(a->unit, kind);
    return sub_BEE48(a->unit, id, 1);
}

extern "C" int sub_10A2B8(Action *a)
{
    if (!names(a->unit->target)) {
        if (activate(a, 3))
            return 1;
    }
    if (sub_CCBF8(a->f_18)) {
        if (a->f_64)
            return activate(a, 12);
        return activate(a, 15);
    }
    return 0;
}
