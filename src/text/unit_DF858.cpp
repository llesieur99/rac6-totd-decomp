/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_DF858`: a routine of six calls and seven branches.
 * * `sub_DF9C8`: a leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_DF858`
 * Address  : 0x000DF858 (disc)
 * Extent   : 0x000DF858 .. 0x000DF9C8 (368 bytes, 92 instructions)
 * Symbol   : `sub_DF9C8`
 * Address  : 0x000DF9C8 (disc)
 * Extent   : 0x000DF9C8 .. 0x000DF9F0 (40 bytes, 10 instructions)
 * Callee   : `sub_13770`, at 0x00013770 (disc)
 * Callee   : `sub_13870`, at 0x00013870 (disc)
 * Callee   : `sub_13D30`, at 0x00013D30 (disc)
 * Callee   : `sub_14180`, at 0x00014180 (disc)
 * Global   : `g_100292C4`, at 0x100292C4 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089090C, 0x00890910 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_DF858.cpp
 *
 * The source of `sub_DF858` and `sub_DF9C8` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "lookup.h"

typedef unsigned int Block16 __attribute__((mode(TI)));

struct Subject {
    char pad_0[0x140];
    Block16 field140;
};

struct Owner {
    char pad_0[0x14];
    Subject *subject;
};

struct Snapshot {
    char pad_0[0x10];
    Owner *owner;
    char pad_14[0x1C];
    Block16 saved140;
    unsigned int keys[32];
    unsigned int count;
};

extern Pool g_1064FC80;
extern void *const g_100292C4;

extern "C" {
void sub_13870(void *object, void *, int);
void *sub_14180(void *object);
int sub_13D30(void *, int);
void sub_13770(void *, int);
}

extern "C" void sub_DF858(Snapshot *self)
{
    for (unsigned int i = 0; i < self->count; ++i) {
        Node *node = lookup(&g_1064FC80, self->keys[i]);
        if (node) {
            node->flags &= ~2u;
            if (node->object)
                sub_13870(node->object, g_100292C4, 0);
            if (sub_14180(node->object) && !sub_13D30(sub_14180(node->object), 0))
                sub_13770(sub_14180(node->object), -1);
        }
    }
}

extern "C" void sub_DF9C8(Snapshot *self)
{
    self->owner->subject->field140 = self->saved140;
    sub_DF858(self);
}
