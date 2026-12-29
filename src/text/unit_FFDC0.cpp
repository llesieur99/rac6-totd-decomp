/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_FFDC0`: a leaf routine.
 * * `sub_FFE28`: a routine of seven calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_FFDC0`
 * Address  : 0x000FFDC0
 * Extent   : 0x000FFDC0 .. 0x000FFDC8 (8 bytes, 2 instructions)
 * Symbol   : `sub_FFE28`
 * Address  : 0x000FFE28 (disc)
 * Extent   : 0x000FFE28 .. 0x00100170 (840 bytes, 210 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_180128`, at 0x00180128 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008910EC, 0x008910F0, 0x008910F4, 0x008910F8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_FFDC0.cpp
 *
 * The source of `sub_FFE28` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file.  The names, the
 * types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "action_clip.h"

extern "C" unsigned int sub_FFDC0(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" void sub_180128(unsigned long long);

extern "C" void sub_FFE28(Actor *a)
{
    Unit *u = a->unit;
    Word index = pick_clip(u, 40, u->f5b4);
    if (index != -1)
        sub_11230(u->entry, &u->entry->model->clips[index], 0.0f, 2.0f, 0.1f);
    sub_180128(((unsigned long long)sub_FFDC0((const char *)a)));
}
