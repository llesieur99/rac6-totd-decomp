/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Starts the two side queries of an entry: both from 1.5 units ahead of its
 * unit's position, along its direction, to the same point displaced by the
 * target vector times `time` and by twice the cross product of the target
 * vector and the direction, to one side and to the other.  Keeps the two
 * handles.
 *
 * The called destructor is the one of a base class of the context, as in
 * `sub_C4CA0`; that the constructor is the base's too is a hypothesis.
 * The names of the types and fields are provisional.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C4F38`
 * Address  : 0x000C4F38
 * Extent   : 0x000C4F38 .. 0x000C5498 (1376 bytes, 344 instructions)
 * Callee   : `_ZN12QueryContextC2Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_13040`, at 0x00013040 (disc)
 * Callee   : `_ZN12QueryContextD2Ev`, at 0x00011960 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890260, 0x00890264, 0x00890268 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C4F38.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "query.h"

extern "C"
extern "C" void sub_C4F38(QueryState *state, QueryEntry *entry, float time)
{
    Vec4 position = entry->unit->origin->position();

    {
        Vec4 start = position + entry->get_direction() * 1.5f;
        Vec4 side = cross(state->target, entry->get_direction());
        Vec4 end = position + state->target * time + side * 2.0f
                 + entry->get_direction() * 1.5f;
        EntryQuery context;
        context.set(entry, entry->flags);
        state->side[0] = sub_13040(&start, &end, 0.5f, &context);
    }

    {
        Vec4 start = position + entry->get_direction() * 1.5f;
        Vec4 side = cross(state->target, entry->get_direction());
        Vec4 end = position + state->target * time + side * -2.0f
                 + entry->get_direction() * 1.5f;
        EntryQuery context;
        context.set(entry, entry->flags);
        state->side[1] = sub_13040(&start, &end, 0.5f, &context);
    }
}
