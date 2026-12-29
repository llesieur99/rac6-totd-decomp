/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_5F6C8`: a routine of six calls and one branch.
 * * `sub_5F818`: a routine of five calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5F6C8`
 * Address  : 0x0005F6C8 (disc)
 * Extent   : 0x0005F6C8 .. 0x0005F818 (336 bytes, 84 instructions)
 * Symbol   : `sub_5F818`
 * Address  : 0x0005F818 (disc)
 * Extent   : 0x0005F818 .. 0x0005F9B0 (408 bytes, 102 instructions)
 * Callee   : `_ZN12QueryContextC1Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `_ZN12QueryContextD1Ev`, at 0x00011960 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_11720`, at 0x00011720 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A5B8, 0x0088A5C0, 0x0088A5CC, 0x0088A5D0, 0x0088A5D4,
 *            0x0088A5D8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_5F6C8.cpp
 *
 * The source of `sub_5F6C8` and `sub_5F818` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "react.h"
#include "vec4.h"

struct Emitter {
    char pad0[20];
    Node *node;
    char pad18[120];
    float amount;
};

extern "C" void sub_5F6C8(Emitter *self, Vec4 pos, float radius)
{
    Node *subject = subject_of(self->node);
    QueryContext context(7, 0, 0);
    context.entry = subject;
    Reaction reaction;
    sub_BBAE8(&reaction);
    sub_BBB78(&reaction, subject, 1);
    sub_BB9D8(&reaction, self->amount, 512, 0, 2, 0.0f);
    sub_B9DF8(&pos, radius, &context, &reaction);
}

struct Object {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    char pad4[2076];
    unsigned int keys[48];
    Vec4 slots[48];
    unsigned short count;
    unsigned short done;
};

extern char g_10731DA0[];

extern "C" void sub_11720(Object *);

extern "C" unsigned char sub_14000(char *, float *, float);

extern "C" void sub_103E0(unsigned int *, int);

extern "C" void sub_5F818(Object *self)
{
    if (self->done == 0)
        sub_11720(self);
    for (int i = 0; i < 48; ++i) {
        if (self->slots[i].w != -1.0f) {
            if (sub_14000(g_10731DA0, &self->slots[i].w, 1.0f)) {
                self->slots[i].w = -1.0f;
                sub_103E0(&self->keys[i], 0);
                self->count--;
            } else {
                sub_5F6C8((Emitter *)self, self->slots[i], 0.3f);
            }
        }
    }
    if (self->count == 0 && self->done != 0)
        self->v6();
}
