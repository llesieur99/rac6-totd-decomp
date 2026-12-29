/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 11 calls and nine branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_44C08`
 * Address  : 0x00044C08 (disc)
 * Extent   : 0x00044C08 .. 0x00044E08 (512 bytes, 128 instructions)
 * Callee   : `sub_14220`, at 0x00014220 (disc)
 * Callee   : `sub_11870`, at 0x00011870 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_14100`, at 0x00014100 (disc)
 * Callee   : `sub_12580`, at 0x00012580 (disc)
 * Callee   : `sub_3A398`, at 0x0003A398 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A008 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_44C08.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "react_fields.h"

struct Source {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
};

struct Iterator {
    char data[16];
};

struct Actor {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad_4[16];
    Node *node;
    char pad_18[0x3F0];
    unsigned int handles[6];
    char pad_420[0x60];
    Iterator items;
};

extern "C" {
Node *sub_14220(Iterator *);
Node *sub_11870(Iterator *);
unsigned char sub_13C10(Source *, int);
void sub_14100(Node *);
void sub_12580(Node *, int);
void sub_3A398(Actor *);
void sub_103E0(void *, int);
void sub_44C08(Actor *);
}

void sub_44C08(Actor *p)
{
    Node *item;
    for (item = sub_14220(&p->items); item; item = sub_11870(&p->items)) {
        if (item->source && sub_13C10(item->source, 557))
            sub_14100(item);
    }
    for (int i = 0; i < 6; i++) {
        Node *node = lookup(p->handles[i]);
        if (node && node->source)
            node->source->v6();
        p->handles[i] = 0;
    }
    sub_12580(p->node, -1);
    sub_3A398(p);
    sub_103E0((char *)p + 0x49C, 0);
    sub_103E0((char *)p + 0x490, 0);
    p->v6();
}
