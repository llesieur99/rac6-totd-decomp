/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1F210`
 * Address  : 0x0001F210
 * Extent   : 0x0001F210 .. 0x0001F2B0 (160 bytes, 40 instructions)
 * Callee   : `sub_14100`, at 0x00014100 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888344 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1F210.cpp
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

struct sub_1F210_entry {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_1F210_pool {
    struct sub_1F210_entry *entries;
    char pad_4[12];
    unsigned int last;
};

struct sub_1F210_unit {
    char pad_0[0xF8];
    unsigned int flags;
};

struct sub_1F210_obj {
    char pad_0[0x10];
    struct sub_1F210_unit *unit;
    char pad_14[4];
    unsigned long long handle;
};

extern const unsigned long long g_10027BE0;
extern const unsigned long long g_10027BC0;
extern struct sub_1F210_pool g_1064FC80;

extern "C" void sub_14100(struct sub_1F210_entry *);

static inline struct sub_1F210_entry *sub_1F210_lookup(unsigned long long h)
{
    unsigned long long id = (h & g_10027BE0) >> g_10027BC0;
    unsigned int index = (unsigned int)id & 0xFFFF;
    if (index <= g_1064FC80.last) {
        struct sub_1F210_entry *e = &g_1064FC80.entries[index];
        unsigned int v = e->f_64;
        int diff = (int)((v - (unsigned int)id) | ((unsigned int)id - v)) >> 31;
        return (struct sub_1F210_entry *)((unsigned int)e & ~diff);
    }
    return 0;
}

extern "C" void sub_1F210(struct sub_1F210_obj *p0)
{
    struct sub_1F210_entry *e;
    p0->unit->flags |= 6u;
    e = sub_1F210_lookup(p0->handle);
    if (e != 0)
        sub_14100(e);
}
