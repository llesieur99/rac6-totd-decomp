/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_F6DB8`: a routine of six calls.
 * * `sub_F6E88`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_F6DB8`
 * Address  : 0x000F6DB8 (disc)
 * Extent   : 0x000F6DB8 .. 0x000F6E88 (208 bytes, 52 instructions)
 * Symbol   : `sub_F6E88`
 * Address  : 0x000F6E88 (disc)
 * Extent   : 0x000F6E88 .. 0x000F6EC0 (56 bytes, 14 instructions)
 * Callee   : `sub_13C40`, at 0x00013C40 (disc)
 * Callee   : `sub_10A40`, at 0x00010A40 (disc)
 * Callee   : `sub_10500`, at 0x00010500 (disc)
 * Callee   : `sub_13850`, at 0x00013850 (disc)
 * Callee   : `sub_10340`, at 0x00010340 (disc)
 * Callee   : `sub_12F00`, at 0x00012F00 (disc)
 * Global   : `g_106EE894`, at 0x106EE894 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890E74, 0x00890E78 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_F6DB8.cpp
 *
 * The source of `sub_F6DB8` and `sub_F6E88` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "vec4.h"

typedef struct { char pad[64]; Vec4 a[2], b[2]; } State;

extern "C" void sub_13C40(void);

extern "C" void sub_10A40(int);

extern "C" void sub_10500(unsigned);

extern "C" void *sub_13850(void *, int);

extern "C" void sub_10340(void *);

extern "C" void sub_12F00(Vec4 *, Vec4 *, float, float, int);

extern char g_106EE894[];

extern "C" void sub_F6DB8(State *s, int i)
{
    sub_13C40();
    sub_10A40(9);
    Vec4 a = s->a[i], b = s->b[i];
    sub_10500(0xaf0000ffu);
    sub_10340(sub_13850(g_106EE894, 51));
    sub_12F00(&a, &b, 0.03f, 0.03f, 0);
}

extern "C" void sub_F6E88(void *self)
{
    sub_F6DB8((State *)self, 0);
    sub_F6DB8((State *)self, 1);
}
