/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_142A48`: a routine of two calls and one branch.
 * * `sub_143560`: a routine of four calls and three branches.
 * * `sub_143830`: a routine of three calls and two branches.
 * * `sub_1438E8`: a routine of five calls and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_142A48`
 * Address  : 0x00142A48 (disc)
 * Extent   : 0x00142A48 .. 0x00142AC8 (128 bytes, 32 instructions)
 * Symbol   : `sub_143560`
 * Address  : 0x00143560 (disc)
 * Extent   : 0x00143560 .. 0x00143628 (200 bytes, 50 instructions)
 * Symbol   : `sub_143830`
 * Address  : 0x00143830 (disc)
 * Extent   : 0x00143830 .. 0x001438E8 (184 bytes, 46 instructions)
 * Symbol   : `sub_1438E8`
 * Address  : 0x001438E8 (disc)
 * Extent   : 0x001438E8 .. 0x001439E0 (248 bytes, 62 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_142A48.cpp
 *
 * The source of `sub_143560` and `sub_1438E8` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Unit;

struct UnitTable {
    char pad_0[0x58];
    int (*query)(Unit *, int);
};

struct Unit {
    UnitTable *table;
};

struct Phase {
    unsigned int index;
    float start;
    bool fresh;
};

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Entry {
    char pad_0[0x30];
    Vec position;
};

struct Action {
    char pad_0[4];
    Entry *node;
    char pad_8[8];
    Unit *unit;
    Phase phase;
    unsigned long long target;
    char pad_28[0x3E];
    unsigned short count;
};

extern "C" {
bool sub_11190(const void *handle);
bool sub_BEE48(Unit *, int, int);
}

extern "C" bool sub_142A48(Action *a)
{
    if (a->count == 0)
        return false;
    int id = a->unit->table->query(a->unit, 19);
    return sub_BEE48(a->unit, id, 1);
}

extern "C" bool sub_143560(Action *a)
{
    char *h = (char *)a->unit + 600;
    bool valid = h && sub_11190(h);
    bool busy = valid && sub_11190(&a->target);
    if (busy)
        return false;
    int id = a->unit->table->query(a->unit, 20);
    return sub_BEE48(a->unit, id, 1);
}

extern "C" bool sub_143830(Action *a)
{
    char *h = (char *)a->unit + 600;
    if (!h || !sub_11190(h))
        return false;
    int id = a->unit->table->query(a->unit, 8);
    return sub_BEE48(a->unit, id, 1);
}

extern "C" bool sub_1438E8(Action *a)
{
    Phase *p = &a->phase;
    if (p->index == 1) {
        if (sub_142A48(a) || sub_143560(a))
            return true;
    }
    if (p->index == 5) {
        if (sub_142A48(a) || sub_143560(a))
            return true;
        return sub_143830(a);
    }
    return false;
}
