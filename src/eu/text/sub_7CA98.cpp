/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_7CA98`
 * Address  : 0x0007CA98 (disc)
 * Extent   : 0x0007CA98 .. 0x0007CB98 (256 bytes, 64 instructions)
 * Callee   : `sub_12AE0`, at 0x00012AE0 (disc)
 * Callee   : `sub_112E0`, at 0x000112E0 (disc)
 * Global   : `g_10724B24`, at 0x10724B24 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B170, 0x0088B174 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Calls sub_112E0 on every live node of the object's list.
 */

#include "records.h"
#include "lookup.h"

struct List {
    char pad_0[4];
    unsigned short count;
    char pad_6[4];
};
struct Object {
    char pad_0[0x68];
    int list;
};

extern "C" void sub_12AE0(unsigned short, unsigned **);
extern "C" void sub_112E0(Node *, int);
extern List *g_10724B24;
extern Pool g_1064FC80;
extern "C" void sub_7CA98(Object *);

void sub_7CA98(Object *p0)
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
            sub_112E0(node, 0);
    }
}
