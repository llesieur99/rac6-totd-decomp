/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_159570`
 * Address  : 0x00159570 (disc)
 * Extent   : 0x00159570 .. 0x00159624 (180 bytes, 45 instructions)
 * Callee   : `sub_13C40`, at 0x00013C40 (disc)
 * Callee   : `sub_10A40`, at 0x00010A40 (disc)
 * Callee   : `sub_10500`, at 0x00010500 (disc)
 * Callee   : `sub_13850`, at 0x00013850 (disc)
 * Callee   : `sub_10340`, at 0x00010340 (disc)
 * Callee   : `sub_12F00`, at 0x00012F00 (disc)
 * Global   : `g_106EE894`, at 0x106EE894 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892930, 0x00892934 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_159570.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "vec4.h"
typedef struct { char pad[80]; Vec4 a[2], b[2]; } State;
extern "C" void sub_13C40(void);
extern "C" void sub_10A40(int);
extern "C" void sub_10500(unsigned);
extern "C" void *sub_13850(void *, int);
extern "C" void sub_10340(void *);
extern "C" void sub_12F00(Vec4 *, Vec4 *, float, float, int);
extern char g_106EE894[];

extern "C" void sub_159570(State *s, int i)
{
    Vec4 a = s->a[i], b = s->b[i];
    sub_13C40();
    sub_10A40(9);
    sub_10500(0xaf0000ffu);
    sub_10340(sub_13850(g_106EE894, 51));
    sub_12F00(&a, &b, 0.03f, 0.03f, 0);
}
