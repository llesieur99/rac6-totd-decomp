/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Places the object at its record's position and basis, keeps the record's
 * float when it is positive and sets up the embedded record at 0x74.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_78900`
 * Address  : 0x00078900 (disc)
 * Extent   : 0x00078900 .. 0x000789E8 (232 bytes, 58 instructions)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * Callee   : `sub_68428`, at 0x00068428 (disc)
 * Callee   : `sub_11600`, at 0x00011600 (disc)
 * Global   : `g_100604A0`, at 0x100604A0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AF60, 0x0088AF64, 0x0088AF68 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_78900.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "emitter.h"

extern "C" Record *sub_10620(Object *);
extern "C" Shape *sub_68428(Source *);
extern "C" void sub_11600(Emitter *);
extern char g_100604A0[];
extern "C" void sub_78900(Object *p0, Source *p1);

extern "C" void sub_78900(Object *p0, Source *p1)
{
    Record *r = sub_10620(p0);
    p0->setPosition(r->body->pos);
    p0->setBasis(r->body->basis);
    if (r->f_5c > 0.0f)
        p0->f_60 = r->f_5c;
    Shape *s = sub_68428(p1);
    p0->emitter.init(g_100604A0, s->f_50);
    sub_11600(&p0->emitter);
}
