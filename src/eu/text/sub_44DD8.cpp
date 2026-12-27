/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_44DD8`
 * Address  : 0x00044DD8 (disc)
 * Extent   : 0x00044DD8 .. 0x00044F98 (448 bytes, 112 instructions)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_3A3A8`, at 0x0003A3A8 (disc)
 * Callee   : `sub_11A50`, at 0x00011A50 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_101AFEF0`, at 0x101AFEF0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A008, 0x0088A010 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 */
#include "phase_react_fields.h"

struct Part {
    char pad[121];
    unsigned char flags;
};

struct Info {
    int f_0;
    float value;
};

struct State {
    char pad0[16];
    float f_10;
};

struct Obj {
    char pad_0[20];
    Node *node;
    char pad_18[0x348];
    unsigned int handle;
    char pad_364[0x12C];
    Key f_490;
    char pad_494[8];
    Key f_49c;
};

extern "C" {
extern State g_101AFEF0;
void sub_10350(Part *, Part *);
unsigned int sub_3A3A8(void);
Info *sub_11A50(Source *, int);
void sub_44DD8(Obj *);
}

void sub_44DD8(Obj *p)
{
    EffectRequest r2;
    EffectRequest r1;
    Key k2;
    Key k1;
    sub_137E0(&r1, 5);
    r1.node = p->node;
    r1.enabled = true;
    r1.attached = 1;
    sub_11070(&k1, &r1);
    p->f_49c = k1;
    sub_137E0(&r2, 62);
    r2.node = p->node;
    r2.enabled = true;
    r2.attached = 1;
    sub_11070(&k2, &r2);
    p->f_490 = k2;
    Node *node = p->node;
    if (node->id != 0xFFFF) {
        Part *a = node->first;
        Part *b = node->second;
        sub_10350(a, b);
        if (a)
            a->flags &= ~8;
        if (b)
            b->flags &= ~8;
    }
    p->handle = sub_3A3A8();
    Node *other = lookup(p->handle);
    if (other) {
        Info *info = sub_11A50(other->source, 108);
        if (info)
            g_101AFEF0.f_10 = info->value;
    }
}
