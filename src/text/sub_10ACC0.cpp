/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_10ACC0`
 * Address  : 0x0010ACC0 (disc)
 * Extent   : 0x0010ACC0 .. 0x0010ADE0 (288 bytes, 72 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_10ACC0.cpp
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
    char pad260[0x48];
    unsigned int f_2a8;
};
typedef struct {
    char pad_0[0x10];
    Unit *unit;
} Action;

extern "C" unsigned char sub_11190(unsigned long long);
extern "C" unsigned char sub_BEE48(Unit *, int, int);

static inline bool names(void *ref)
{
    return ref && sub_11190((unsigned)ref);
}

extern "C" int sub_10ACC0(Action *a)
{
    if (!names(a->unit->target))
        return 0;
    if (a->unit->f_2a8 & 8) {
        int id = a->unit->table->get(a->unit, 8);
        if (sub_BEE48(a->unit, id, 1))
            return 1;
    }
    int id = a->unit->table->get(a->unit, 7);
    return sub_BEE48(a->unit, id, 1);
}
