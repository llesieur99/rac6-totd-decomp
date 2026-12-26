/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_788D0`
 * Address  : 0x000788D0 (disc)
 * Extent   : 0x000788D0 .. 0x000789B8 (232 bytes, 58 instructions)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * Callee   : `sub_683F8`, at 0x000683F8 (disc)
 * Callee   : `sub_11600`, at 0x00011600 (disc)
 * Global   : `g_100604A0`, at 0x100604A0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AF60, 0x0088AF64, 0x0088AF68 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Places the object at its record's position and basis, keeps the record's
 * float when it is positive and sets up the embedded record at 0x74.
 */

#include "emitter_0032.h"

extern "C" Record *sub_10620(Object *);
extern "C" Shape *sub_683F8(Source *);
extern "C" void sub_11600(Emitter *);
extern char g_100604A0[];
extern "C" void sub_788D0(Object *p0, Source *p1);

void sub_788D0(Object *p0, Source *p1)
{
    Record *r = sub_10620(p0);
    p0->setPosition(r->body->pos);
    p0->setBasis(r->body->basis);
    if (r->f_5c > 0.0f)
        p0->f_60 = r->f_5c;
    Shape *s = sub_683F8(p1);
    p0->emitter.init(g_100604A0, s->f_50);
    sub_11600(&p0->emitter);
}
