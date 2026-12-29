/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_163020`: a routine of two calls and one branch.
 * * `sub_1630A0`: a routine of four calls and three branches.
 * * `sub_163DB0`: a routine of three calls and two branches.
 * * `sub_163E68`: a routine of four calls and three branches.
 * * `sub_163F88`: a routine of seven calls and eight branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_163020`
 * Address  : 0x00163020 (disc)
 * Extent   : 0x00163020 .. 0x001630A0 (128 bytes, 32 instructions)
 * Symbol   : `sub_1630A0`
 * Address  : 0x001630A0 (disc)
 * Extent   : 0x001630A0 .. 0x00163168 (200 bytes, 50 instructions)
 * Symbol   : `sub_163DB0`
 * Address  : 0x00163DB0 (disc)
 * Extent   : 0x00163DB0 .. 0x00163E68 (184 bytes, 46 instructions)
 * Symbol   : `sub_163E68`
 * Address  : 0x00163E68 (disc)
 * Extent   : 0x00163E68 .. 0x00163F88 (288 bytes, 72 instructions)
 * Symbol   : `sub_163F88`
 * Address  : 0x00163F88 (disc)
 * Extent   : 0x00163F88 .. 0x001640A8 (288 bytes, 72 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_163020.cpp
 *
 * The source of `sub_1630A0`, `sub_163E68` and `sub_163F88` is by
 * cadelass, who wrote it from the European build, BCES00052 v01.00, and
 * matched it there.  Here it has the disc's addresses, and callers and
 * callees stand in one file and share their types.  The names, the types
 * and the layouts are inferences.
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
    float radius;
};

extern "C" {
bool sub_11190(const void *handle);
bool sub_BEE48(Unit *, int, int);
Vec sub_13310(const void *handle);
}

extern "C" bool sub_163020(Action *a)
{
    if (a->count == 0)
        return false;
    int id = a->unit->table->query(a->unit, 19);
    return sub_BEE48(a->unit, id, 1);
}

extern "C" bool sub_1630A0(Action *a)
{
    char *h = (char *)a->unit + 600;
    bool valid = h && sub_11190(h);
    bool busy = valid && sub_11190(&a->target);
    if (busy)
        return false;
    int id = a->unit->table->query(a->unit, 20);
    return sub_BEE48(a->unit, id, 1);
}

extern "C" bool sub_163DB0(Action *a)
{
    char *h = (char *)a->unit + 600;
    if (!h || !sub_11190(h))
        return false;
    int id = a->unit->table->query(a->unit, 8);
    return sub_BEE48(a->unit, id, 1);
}

extern "C" bool sub_163E68(Action *a)
{
    char *h = (char *)a->unit + 600;
    bool valid = h && sub_11190(h);
    if (valid) {
        Vec v = sub_13310(&a->target);
        Vec *p = &a->node->position;
        float x = v.x - p->x, y = v.y - p->y, z = v.z - p->z;
        if (x * x + y * y + z * z < a->radius * a->radius) {
            int id = a->unit->table->query(a->unit, 12);
            return sub_BEE48(a->unit, id, 1);
        }
    }
    return false;
}

extern "C" bool sub_163F88(Action *a)
{
    Phase *p = &a->phase;
    if (p->index == 1) {
        if (sub_163020(a))
            return true;
        if (sub_163E68(a))
            return true;
        if (sub_1630A0(a))
            return true;
    }
    if (p->index == 4) {
        if (sub_163020(a))
            return true;
        if (sub_163E68(a))
            return true;
        if (sub_1630A0(a))
            return true;
        return sub_163DB0(a);
    }
    return false;
}
