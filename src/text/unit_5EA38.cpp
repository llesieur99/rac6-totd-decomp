/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_5EA38`: a routine of two calls.
 * * `sub_5EBF8`: a routine of three calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5EA38`
 * Address  : 0x0005EA38 (disc)
 * Extent   : 0x0005EA38 .. 0x0005EAA8 (112 bytes, 28 instructions)
 * Symbol   : `sub_5EBF8`
 * Address  : 0x0005EBF8
 * Extent   : 0x0005EBF8 .. 0x0005EC90 (152 bytes, 38 instructions)
 * Callee   : `sub_680A0`, at 0x000680A0 (disc)
 * Callee   : `sub_692D0`, at 0x000692D0 (disc)
 * Callee   : `sub_1E2060`, at 0x001E2060 (disc)
 * Callee   : `sub_1E8E60`, at 0x001E8E60 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A550, 0x0088A554, 0x0088A558, 0x0088A55C, 0x0088A560,
 *            0x0088A564, 0x0088A568 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_5EA38.cpp
 *
 * The source of `sub_5EA38` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "vec4.h"

typedef struct {
    char pad[48];
    Vec4 pos;
} Node;

typedef struct {
    char pad[4];
    Node *node;
    char pad8[152];
    char f_a0[16];
} Object;

extern "C" void sub_680A0(char *);

extern "C" void sub_692D0(char *, Vec4, float, float, float, float, float);

extern "C" void sub_5EA38(Object *self)
{
    sub_680A0(self->f_a0);
    sub_692D0(self->f_a0, self->node->pos, 20.0f, 40.0f, 0.1f, 10.0f, 1.0f);
}

struct sub_5EBF8_s0;

struct sub_5EBF8_s1;

struct sub_5EBF8_s2;

struct sub_5EBF8_s0 {
    char pad_0[0x14];
    unsigned int f_14;
};

struct sub_5EBF8_s1 {
    char pad_0[0x14];
    unsigned int f_14;
};

struct sub_5EBF8_s2 {
    char pad_0[0x10];
    struct sub_5EBF8_s1 *f_10;
    char pad_14[0xdc];
    unsigned short f_f0;
    unsigned short f_f2;
};

extern "C" char *sub_1E2060(void);

extern "C" void sub_1E8E60(unsigned int, unsigned int, float, float);

extern "C" void sub_5EBF8(struct sub_5EBF8_s2 *p0)
{
    if (p0->f_f0 != 0) {
        sub_5EA38((Object *)p0);
    }
    if (p0->f_f2 != 0) {
        struct sub_5EBF8_s1 *v0 = p0->f_10;
        struct sub_5EBF8_s0 *r1 = (struct sub_5EBF8_s0 *)sub_1E2060();
        if (r1 != 0) {
            sub_1E8E60(r1->f_14, v0->f_14, 6.2831855f, 0.5f);
        }
    }
}
