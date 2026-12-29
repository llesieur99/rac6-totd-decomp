/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_136E80`: a leaf routine and one branch.
 * * `sub_136EA8`: a routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_136E80`
 * Address  : 0x00136E80
 * Extent   : 0x00136E80 .. 0x00136EA8 (40 bytes, 10 instructions)
 * Symbol   : `sub_136EA8`
 * Address  : 0x00136EA8 (disc)
 * Extent   : 0x00136EA8 .. 0x00136F90 (232 bytes, 58 instructions)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892110 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_136E80.cpp
 *
 * The source of `sub_136EA8` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor_bounds.h"

extern "C" void *sub_136E80(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 758)
        return *(void *const *)entry;
    return 0;
}

typedef unsigned int Word;

typedef struct { Word index; float start; unsigned char fresh; } Phase;

typedef struct {
    char pad_0[0x68];
    Word f_68;
} Node;

typedef struct {
    char pad_0[0x10];
    Word f_10;
    char pad_14[4];
    Word f_18;
    char pad_1c[0x2C - 0x1C];
    Point f_2c;
} Params;

typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Body *body;
    char pad_14[0xA0 - 0x14];
    Phase phase;
    Word f_ac;
    Word f_b0;
} Owner;

extern struct { char pad[0xB4]; float now; } g_10731D00;

extern "C" int sub_12860(void *);

static inline void change(Phase *p, Word index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

extern "C" void sub_136EA8(Owner *o)
{
    Params *p = ((Params *)sub_136E80((const char *)((Word)o)));
    o->f_ac = p->f_18;
    o->f_b0 = p->f_10;
    Point *to = &o->body->target->a;
    float x = p->f_2c.x, y = p->f_2c.y, z = p->f_2c.z;
    to->x = x;
    to->y = y;
    to->z = z;
    if (sub_12860((char *)o->body + 0x54) == -1) {
        o->node->f_68 |= 0x04000000u;
        change(&o->phase, 1);
    } else {
        change(&o->phase, 0);
    }
}
