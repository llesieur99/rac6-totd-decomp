/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_EBD98`
 * Address  : 0x000EBD98 (disc)
 * Extent   : 0x000EBD98 .. 0x000EBE58 (192 bytes, 48 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_179770`, at 0x00179770 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_EBD98.cpp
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
    char gap[16];
    void *node;
    char pad[576], target[8];
    char gap2[60];
    unsigned mode;
    char gap3[592];
    int first, unused, second;
    char gap4[92];
    int busy, unused2, active;
};
typedef struct {
    char pad[16];
    Unit *unit;
    char gap[76];
    float distance, value, pad2[2], radius, pad3[3], limit;
} Actor;
extern "C" unsigned char sub_11190(unsigned long long);
extern "C" unsigned char sub_BEE48(Unit *, int, int);

extern "C" int sub_179770(Unit *, int);

static inline bool names(void *ref)
{
    return ref && sub_11190((unsigned)ref);
}

extern "C" int sub_EBD98(Actor *a)
{
    if ((bool)(!names(a->unit->target) ||
        (a->distance <= a->radius * a->radius && a->value > a->limit))) {
        Unit *u = a->unit;
        return sub_BEE48(u, sub_179770(u, 995), 1);
    }
    return 0;
}
