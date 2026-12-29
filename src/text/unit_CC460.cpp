/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Six functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_CC460`: a leaf routine and four branches.
 * * `sub_CC4C0`: a routine of one call.
 * * `sub_CC4F8`: a leaf routine and five branches.
 * * `sub_CC5F8`: a routine of one call.
 * * `sub_CC630`: a routine of one call and one branch.
 * * `sub_CC698`: a routine of two calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CC460`
 * Address  : 0x000CC460
 * Extent   : 0x000CC460 .. 0x000CC4C0 (96 bytes, 24 instructions)
 * Symbol   : `sub_CC630`
 * Address  : 0x000CC630
 * Extent   : 0x000CC630 .. 0x000CC698 (104 bytes, 26 instructions)
 * Symbol   : `sub_CC4C0`
 * Address  : 0x000CC4C0
 * Extent   : 0x000CC4C0 .. 0x000CC4F8 (56 bytes, 14 instructions)
 * Symbol   : `sub_CC4F8`
 * Address  : 0x000CC4F8
 * Extent   : 0x000CC4F8 .. 0x000CC5F8 (256 bytes, 64 instructions)
 * Symbol   : `sub_CC5F8`
 * Address  : 0x000CC5F8
 * Extent   : 0x000CC5F8 .. 0x000CC630 (56 bytes, 14 instructions)
 * Symbol   : `sub_CC698`
 * Address  : 0x000CC698
 * Extent   : 0x000CC698 .. 0x000CC738 (160 bytes, 40 instructions)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890444, 0x00890448, 0x0089044C, 0x00890450 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_CC460.cpp
 *
 * The source of `sub_CC4C0`, `sub_CC4F8`, `sub_CC5F8` and `sub_CC698` is
 * by cadelass, who wrote it from the European build, BCES00052 v01.00, and
 * matched it there.  Here it has the disc's addresses, and callers and
 * callees stand in one file.  The names, the types and the layouts are
 * inferences; a type or a global that two functions see differently is
 * written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "table.h"

struct sub_CC630_s0;

struct sub_CC630_s1;

struct sub_CC630_s2;

struct sub_CC460_table;

struct sub_CC460_key;

struct sub_CC460_key {
    char prefix[72];
    unsigned long long target;
};

struct sub_CC460_table {
    char prefix[8];
    unsigned long long items[6];
    unsigned int count;
};

extern "C" unsigned int sub_CC460(const struct sub_CC460_table *table,
                                  const struct sub_CC460_key *key)
{
    unsigned int i;
    unsigned long long target = key->target;
    for (i = 0; i < table->count; ++i)
        if (table->items[i] == target)
            return i;
    return -1;
}

struct sub_CC630_a0 {
    char pad_0[0x8];
    unsigned long long a[1];
};

struct sub_CC630_s0 {
    unsigned long long f_0;
};

struct sub_CC630_s1 {
    char pad_0[0x544];
    unsigned char f_544;
};

struct sub_CC630_s2 {
    char pad_0[0x40];
    struct sub_CC630_s1 *f_40;
};

extern "C" void sub_CC630(char *p0, struct sub_CC630_s2 *p1)
{
    int r0 =
        sub_CC460((struct sub_CC460_table *)p0, (struct sub_CC460_key *)p1);
    if (r0 != -1) {
        ((struct sub_CC630_a0 *)p0)->a[r0] = ((struct sub_CC630_s0 *)&g_10650288)->f_0;
        struct sub_CC630_s1 *v0 = p1->f_40;
        v0->f_544 = 0;
    }
}

extern "C" bool sub_CC4C0(Table *table, const Source *source)
{
    return ((unsigned)sub_CC460((const struct sub_CC460_table *)table, (const struct sub_CC460_key *)source)) != -1;
}

extern "C" unsigned sub_CC4F8(Table *table)
{
    unsigned i;
    for (i = 0; i < table->count; i++) {
        if (!lookup(table->items[i])) {
            table->items[i] = g_10650288;
            return i;
        }
    }
    return -1;
}

extern "C" int sub_CC5F8(Table *table)
{
    return sub_CC4F8(table) != -1;
}

extern "C" bool sub_CC698(Table *table, Source *source)
{
    int i;
    if (((unsigned)sub_CC460((const struct sub_CC460_table *)table, (const struct sub_CC460_key *)source)) != -1)
        return 1;
    i = sub_CC4F8(table);
    if (i != -1) {
        table->items[i] = source->handle;
        source->actor->busy = 1;
        return 1;
    }
    return 0;
}
