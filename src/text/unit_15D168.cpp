/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_15D168`: a routine of eight calls and two branches.
 * * `sub_15D328`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_15D168`
 * Address  : 0x0015D168 (disc)
 * Extent   : 0x0015D168 .. 0x0015D328 (448 bytes, 112 instructions)
 * Symbol   : `sub_15D328`
 * Address  : 0x0015D328 (disc)
 * Extent   : 0x0015D328 .. 0x0015D360 (56 bytes, 14 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_13C40`, at 0x00013C40 (disc)
 * Callee   : `sub_10A40`, at 0x00010A40 (disc)
 * Callee   : `sub_10500`, at 0x00010500 (disc)
 * Callee   : `sub_13850`, at 0x00013850 (disc)
 * Callee   : `sub_10340`, at 0x00010340 (disc)
 * Callee   : `sub_12F00`, at 0x00012F00 (disc)
 * Global   : `g_106EE894`, at 0x106EE894 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008929FC, 0x00892A00, 0x00892A04 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_15D168.cpp
 *
 * The source of `sub_15D168` and `sub_15D328` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "moby.h"

struct Holder {
    char pad_0[4];
    Moby *moby;
    char pad_8[0x58];
    Vec f_60;
};

extern "C" void sub_13C40(void);

extern "C" void sub_10A40(int);

extern "C" void sub_10500(unsigned int);

extern "C" void *sub_13850(void *, int);

extern "C" void sub_10340(void *);

extern "C" void sub_12F00(const Vec *, const Vec *, float, float, int);

extern char g_106EE894[];

extern "C" void sub_15D168(Holder *self, unsigned int index)
{
    Moby *m = self->moby;
    Part *part = find_part(m->model->table, index);
    sub_14250(m);
    Matrix matrix = m->pose[part->index];
    float scale = m->scale;
    matrix.row3.x *= scale;
    matrix.row3.y *= scale;
    matrix.row3.z *= scale;
    m->transform.row0.w = 0.0f;
    m->transform.row1.w = 0.0f;
    m->transform.row2.w = 0.0f;
    m->transform.row3.w = 1.0f;
    sub_13F70(&matrix, &matrix, m);
    Vec at = { matrix.row3.x, matrix.row3.y, matrix.row3.z, matrix.row3.w };
    sub_13C40();
    sub_10A40(9);
    Vec to = self->f_60;
    sub_10500(0xAF0000FF);
    sub_10340(sub_13850(g_106EE894, 51));
    sub_12F00(&at, &to, 0.03f, 0.03f, 0);
}

extern "C" void sub_15D328(void *self)
{
    sub_15D168((Holder *)self, 1);
    sub_15D168((Holder *)self, 0);
}
