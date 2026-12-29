/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_163018`: a leaf routine.
 * * `sub_163B18`: a routine of three calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_163018`
 * Address  : 0x00163018
 * Extent   : 0x00163018 .. 0x00163020 (8 bytes, 2 instructions)
 * Symbol   : `sub_163B18`
 * Address  : 0x00163B18 (disc)
 * Extent   : 0x00163B18 .. 0x00163BD0 (184 bytes, 46 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_1C7D18`, at 0x001C7D18 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_163018.cpp
 *
 * The source of `sub_163B18` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor.h"

extern "C" unsigned int sub_163018(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

typedef struct {
    char gap[4]; Entry *node; char pad[12]; Phase phase;
    char data[16]; Vec point; char pad2[16]; float *times; float count; unsigned index;
} Action;

extern "C" float sub_12B60(Entry *);

extern "C" void sub_1C7D18(void *, unsigned, Vec *);

extern "C" void sub_163B18(Action *a)
{
    switch (a->phase.index) {
    case 2: {
        if (!(a->index < a->count))
            break;
        float t = sub_12B60(a->node);
        if (a->times[a->index] < t) {
            unsigned index = a->index;
            void *part = ((void *)sub_163018((const char *)a));
            a->index = index + 1;
            sub_1C7D18(part, index, &a->point);
        }
    }
    }
}
