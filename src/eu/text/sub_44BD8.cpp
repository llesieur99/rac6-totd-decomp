/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_44BD8`
 * Address  : 0x00044BD8 (disc)
 * Extent   : 0x00044BD8 .. 0x00044DD8 (512 bytes, 128 instructions)
 * Callee   : `sub_14220`, at 0x00014220 (disc)
 * Callee   : `sub_11870`, at 0x00011870 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_14100`, at 0x00014100 (disc)
 * Callee   : `sub_12580`, at 0x00012580 (disc)
 * Callee   : `sub_3A368`, at 0x0003A368 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A008 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "react44_0017.h"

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
void sub_3A368(Actor *);
void sub_103E0(void *, int);
void sub_44BD8(Actor *);
}

void sub_44BD8(Actor *p)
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
    sub_3A368(p);
    sub_103E0((char *)p + 0x49C, 0);
    sub_103E0((char *)p + 0x490, 0);
    p->v6();
}
