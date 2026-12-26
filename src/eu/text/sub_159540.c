/*
 * Target   : EU (BCES00052)
 * Address  : 0x00159540 (disc)
 * Extent   : 0x00159540 .. 0x001595F4 (180 bytes, 45 instructions)
 * Callee   : `sub_13C40`, at 0x00013C40 (disc)
 * Callee   : `sub_10A40`, at 0x00010A40 (disc)
 * Callee   : `sub_10500`, at 0x00010500 (disc)
 * Callee   : `sub_13850`, at 0x00013850 (disc)
 * Callee   : `sub_10340`, at 0x00010340 (disc)
 * Callee   : `sub_12F00`, at 0x00012F00 (disc)
 * Global   : `g_106EE894`, at 0x106EE894 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892930, 0x00892934 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "vec4.h"
typedef struct { char pad[80]; Vec4 a[2], b[2]; } State;
extern void sub_13C40(void);
extern void sub_10A40(int);
extern void sub_10500(unsigned);
extern void *sub_13850(void *, int);
extern void sub_10340(void *);
extern void sub_12F00(Vec4 *, Vec4 *, float, float, int);
extern char g_106EE894[];

void sub_159540(State *s, int i)
{
    Vec4 a = s->a[i], b = s->b[i];
    sub_13C40();
    sub_10A40(9);
    sub_10500(0xaf0000ffu);
    sub_10340(sub_13850(g_106EE894, 51));
    sub_12F00(&a, &b, 0.03f, 0.03f, 0);
}
