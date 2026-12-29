/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Tests the selected target against the selected region.  The names of
 * the types and of the fields are provisional.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C1028`
 * Address  : 0x000C1028
 * Extent   : 0x000C1028 .. 0x000C1158 (304 bytes, 76 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_13510`, at 0x00013510 (disc)
 * Callee   : `sub_13FA0`, at 0x00013FA0 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890150 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C1028.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "actor.h"

typedef struct { char data[16]; } Region;
typedef struct { Handle handle; unsigned flags; } Reference;
typedef struct {
    char pad[0x23c];
    char region[0x1c];
    Reference target;
    char pad268[0x2f4];
    int index;
} RegionSelection;

extern "C" {
extern Region *g_10723AD4;
extern unsigned char sub_11190(Reference *);
extern Vec sub_13310(Reference *);
extern unsigned char sub_13510(Vec *, Region *, unsigned *);
extern bool sub_13FA0(void *, Vec);

int sub_C1028(RegionSelection *selection, unsigned *out)
{
    Reference *target = &selection->target;
    if (selection->index != -1 && sub_11190(target)) {
        Vec position = sub_13310(target);
        Region *region = selection->index == -1 ? 0 : &g_10723AD4[selection->index];
        unsigned char inside = sub_13510(&position, region, out);
        bool other = sub_13FA0(selection->region, sub_13310(target));
        int result = 0;
        if (inside | !other)
            result = 1;
        return result;
    }
    return 0;
}
}
