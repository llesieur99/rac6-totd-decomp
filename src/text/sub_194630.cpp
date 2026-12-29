/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 9 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_194630`
 * Address  : 0x00194630 (disc)
 * Extent   : 0x00194630 .. 0x00194850 (544 bytes, 136 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_BAE48`, at 0x000BAE48 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_C14E0`, at 0x000C14E0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893BF0, 0x00893C00, 0x00893C04, 0x00893C08 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

#include "node.h"

struct Reaction { int words[11]; } __attribute__((aligned(8)));
struct Source { char pad_0[8]; float amount; };
struct Component {
    char pad_0[0x20];
    Handle target;
    char pad_28[0x14];
    unsigned int flags;
};
struct Self {
    char pad_0[8];
    char components[0xc];
    Node *moby;
    char pad_18[0x14];
    Source *source;
};
struct Effect {
    Node *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x18];
} __attribute__((aligned(16)));
struct EffectKey { unsigned int value; };

extern "C" {
Component *sub_12960(void *, int);
void sub_BBAE8(Reaction *);
void sub_BBB78(Reaction *, Node *, int);
void sub_BB9D8(Reaction *, float, unsigned, int, int, float);
unsigned char sub_BAE48(Node *, Reaction *, Vec, void *);
void sub_137E0(Effect *, int);
void sub_11070(EffectKey *, Effect *);
unsigned char sub_BEE48(Self *, int, int);
unsigned char sub_C14E0(Self *);
}

static inline Vec zero()
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

extern "C"
int sub_194630(Self *self)
{
    Component *c = sub_12960(self->components, 105);
    if (!c)
        return 0;
    if ((c->flags & 1) || (c->flags & 0x4000)) {
        float amount = self->source->amount;
        Reaction r;
        sub_BBAE8(&r);
        sub_BBB78(&r, self->moby, 1);
        sub_BB9D8(&r, amount, 8, 1, 0, 0.0f);
        Node *n = lookup(key_of(c->target));
        if (n)
            sub_BAE48(n, &r, zero(), 0);
        Effect req;
        EffectKey res;
        sub_137E0(&req, 76);
        req.moby = self->moby;
        req.f_64 = 1;
        sub_11070(&res, &req);
        return sub_BEE48(self, 364, 1);
    }
    return sub_C14E0(self);
}
