/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C85B0`
 * Address  : 0x000C85B0
 * Extent   : 0x000C85B0 .. 0x000C8690 (224 bytes, 56 instructions)
 * Callee   : `sub_13F10`, at 0x00013F10 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890344 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C85B0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "mover.h"
extern "C" float sub_13F10(Path *, Vec *, u8, int);
extern "C" void sub_C85B0(Mover *p, int start);
extern "C" void sub_C85B0(Mover *p, int start)
{
    Path *path = path_at(p->path);
    if (path && start) {
        p->along = sub_13F10(path, &p->pos, p->way, 0);
        p->mode.set(p->way > 0 ? 1 : 2);
    } else {
        p->mode.set(0);
    }
}
