/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_162B18`
 * Address  : 0x00162B18 (disc)
 * Extent   : 0x00162B18 .. 0x00162C48 (304 bytes, 76 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_C9990`, at 0x000C9990 (disc)
 * Callee   : `sub_CB548`, at 0x000CB548 (disc)
 * Callee   : `sub_C2900`, at 0x000C2900 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892B44, 0x00892B48, 0x00892B4C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_162B18.cpp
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

#include "actor.h"

typedef struct { char pad[16]; HandleRef ref; } Msg;
typedef struct {
    char pad[16];
    char *unit;
    char pad14[0x28];
    Word flags;
} Action;

extern "C" Msg *sub_12960(char *, int);
extern "C" unsigned char sub_13C10(void *, int);
extern "C" void *sub_C9990(void *);
extern "C" int sub_CB548(void *);
extern "C" void sub_C2900(int);

/* lookup() of actor.h, of a handle where it lies: the other form loads the
 * two words of its test in the other order. */
static inline Entry *lookup_at(const HandleRef &h)
{
    Word id = (g_10027BE0 & h.v) >> g_10027BC0;
    Word index = id & 0xffff;
    if (index <= g_1064FC80.last) {
        Entry *entry = &g_1064FC80.entries[index];
        Word v = entry->id;
        int different = (int)((v - id) | (id - v)) >> 31;
        return (Entry *)((Word)entry & ~different);
    }
    return 0;
}

extern "C" void sub_162B18(Action *a)
{
    Msg *m = sub_12960(a->unit + 8, 106);
    if (m != 0) {
        Entry *e = lookup_at(m->ref);
        bool match = e && e->unit && sub_13C10(e->unit, 185);
        if (match) {
            a->flags |= 1;
            void *list = a->unit + 0x540;
            if (list) {
                void *h = sub_C9990(list);
                if (h)
                    sub_C2900(sub_CB548(h));
            }
        }
    }
}
