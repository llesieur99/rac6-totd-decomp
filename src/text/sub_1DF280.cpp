/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 4 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1DF280`
 * Address  : 0x001DF280 (disc)
 * Extent   : 0x001DF280 .. 0x001DF460 (480 bytes, 120 instructions)
 * Callee   : `sub_13910`, at 0x00013910 (disc)
 * Callee   : `sub_10B00`, at 0x00010B00 (disc)
 * Callee   : `sub_10910`, at 0x00010910 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895408, 0x00895418, 0x0089541C, 0x00895420 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -fno-rtti -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

#include "Task_1DF1F0.h"

struct Target {
    char pad0[0x79];
    unsigned char flags;
};

struct Body {
    char pad0[0x50];
    unsigned short kind;
    char pad52[0x60 - 0x52];
    float range;
    char pad64[0x80 - 0x64];
    Target *first;
    char pad84[4];
    Target *second;
};

struct Item {
    int words[4];
};

struct Items {
    Item *items;
};

struct Count {
    int count;
};

extern "C" Count g_10723AC4;
extern "C" Items g_10723AC8;
extern "C" void sub_13910(Task *);
extern "C" void sub_10B00(Item *);
extern "C" void sub_10910(void *, int, int);
extern "C" void sub_10350(Target *, Target *);

extern "C"
void sub_1DF280(Task *self)
{
    sub_13910(self);
    self->body->range = 64.0f;
    int index = self->index;
    if (index == -1) {
        self->phase.set(1);
    } else {
        Item *item = 0;
        if (index >= 0 && index < g_10723AC4.count)
            item = &g_10723AC8.items[index];
        if (self->ready) {
            self->phase.set(3);
        } else {
            sub_10B00(item);
            self->turn = 0;
            self->phase.set(4);
        }
    }
    sub_10910((char *)self + 0x40, 16, 0);
    Body *held = self->body;
    if (held->kind != 0xffff) {
        Target *a = held->first;
        Target *b = held->second;
        sub_10350(a, b);
        if (a)
            a->flags &= ~8;
        if (b)
            b->flags &= ~8;
    }
    self->other.set(0);
}
