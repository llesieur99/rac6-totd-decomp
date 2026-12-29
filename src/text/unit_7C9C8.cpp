/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7C9C8`
 * Address  : 0x0007C9C8 (disc)
 * Extent   : 0x0007C9C8 .. 0x0007CAC8 (256 bytes, 64 instructions)
 * Callee   : `sub_12AE0`, at 0x00012AE0 (disc)
 * Callee   : `sub_11E00`, at 0x00011E00 (disc)
 * Global   : `g_10724B24`, at 0x10724B24 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B170, 0x0088B174 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_7C9C8.cpp
 *
 * The source of the function is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "records.h"
#include "lookup.h"

struct List {
    char pad_0[4];
    unsigned short count;
    char pad_6[4];
};

struct Object {
    char pad_0[0x6c];
    int list;
};

extern "C" void sub_12AE0(unsigned short, unsigned **);

extern "C" void sub_11E00(Node *, int);

extern List *g_10724B24;

extern Pool g_1064FC80;

extern "C" void sub_7C9C8(Object *p0)
{
    int index = p0->list;
    if (index == -1)
        return;
    List *list = &g_10724B24[index];
    unsigned *keys;
    sub_12AE0(index, &keys);
    for (unsigned i = 0; i < list->count; i++) {
        Node *node = lookup(&g_1064FC80, keys[i]);
        if (node)
            sub_11E00(node, 0);
    }
}
