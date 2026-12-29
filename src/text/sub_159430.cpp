/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_159430`
 * Address  : 0x00159430 (disc)
 * Extent   : 0x00159430 .. 0x00159570 (320 bytes, 80 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892924, 0x00892928, 0x0089292C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_159430.cpp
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

typedef unsigned int Word;
typedef unsigned long long Handle;
typedef struct {
    char pad[0x40];
    void *unit;
    char pad44[0x20];
    Word id;
    char pad68[0x118];
} Entry;
typedef struct Message {
    int kind;
    void *next;
    char pad8[8];
    Handle source;
} Message;
typedef struct {
    char pad[8];
    char queue[12];
} Unit;
typedef struct { char pad[16]; Unit *unit; char gap[184]; int flag; } Object;

extern const Handle g_10027BE0;
extern const struct { unsigned int hi; unsigned int lo; } g_10027BC0;
extern struct { Entry *entries; char pad4[12]; Word last; } g_1064FC80;

extern "C" Message *sub_12960(char *, int);
extern "C" unsigned char sub_13C10(void *, int);

static inline Entry *lookup(Handle h)
{
    Word id = (g_10027BE0 & h) >> g_10027BC0.lo;
    Word index = id & 0xffff;
    if (index <= g_1064FC80.last) {
        Entry *entry = &g_1064FC80.entries[index];
        Word v = entry->id;
        int different = (int)((v - id) | (id - v)) >> 31;
        return (Entry *)((Word)entry & ~different);
    }
    return 0;
}

extern "C" void sub_159430(Object *self)
{
    for (Message *m = sub_12960(self->unit->queue, 106); m; m = (Message *)m->next) {
        Entry *e = lookup(m->source);
        if (e && e->unit && sub_13C10(e->unit, 185)) {
            self->flag = 1;
            return;
        }
    }
}
