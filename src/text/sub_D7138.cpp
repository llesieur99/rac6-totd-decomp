/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The names of the types and fields are provisional.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D7138`
 * Address  : 0x000D7138 (disc)
 * Extent   : 0x000D7138 .. 0x000D7378 (576 bytes, 144 instructions)
 * Callee   : `sub_11A00`, at 0x00011A00 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_105B0`, at 0x000105B0 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_BAE48`, at 0x000BAE48 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008906F8, 0x00890708 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D7138.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "react.h"
#include "phase.h"

struct Part {
    char pad0[120];
    unsigned char flags;
};
struct Found {
    char pad0[80];
    Part *part;
};
struct Seeker : Owner {
    char pad18[60];
    float amount;
    char pad58[4];
    Key found;
    Phase phase;
    Key effect;
};

extern "C" {
Found *sub_11A00(Key);
void sub_116A0(Node *, int);
void sub_103E0(Key *, int);
Node *sub_105B0(Part *);
unsigned char sub_BAE48(Node *, Reaction *, Vec4, void *);
void sub_D7138(Seeker *);
}

static inline Vec4 subtract(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.w = a.w - b.w;
    return r;
}

void sub_D7138(Seeker *self)
{
    Found *found = sub_11A00(self->found);
    if (!found)
        return;
    sub_116A0(self->node, 0);
    sub_103E0(&self->effect, 0);
    show_effect(self, 49);
    Node *target = sub_105B0(found->part);
    if (target && (found->part->flags & 15)) {
        Vec4 away = subtract(target->position, self->node->position);
        Reaction reaction;
        sub_BBAE8(&reaction);
        sub_BBB78(&reaction, self->node, 1);
        sub_BB9D8(&reaction, self->amount, 1, 0, 2, 0.0f);
        sub_BAE48(target, &reaction, away, 0);
        self->phase.set(2);
    } else {
        self->phase.set(1);
    }
}
