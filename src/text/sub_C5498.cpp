/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Performs two swept queries from the same position, advancing along
 * the target vector by time and by 0.5. Each query has its own context.
 *
 * The called destructor is the one of a base class of the context: the
 * implicit destructor hands on the plain address of the local, while the
 * constructor and the query share the extended one.  That the constructor
 * is the base's too is a hypothesis.
 * The names of the types and fields are provisional.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C5498`
 * Address  : 0x000C5498
 * Extent   : 0x000C5498 .. 0x000C59C0 (1320 bytes, 330 instructions)
 * Callee   : `_ZN12QueryContextC2Eiii`, at 0x00011690 (disc)
 * Callee   : `sub_13040`, at 0x00013040 (disc)
 * Callee   : `_ZN12QueryContextD2Ev`, at 0x00011960 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890260, 0x00890264, 0x0089026C, 0x00890270 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C5498.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "query.h"

extern "C"
extern "C" void sub_C5498(QueryState *state, QueryEntry *entry, float time, float depth)
{
    Vec4 position = entry->unit->origin->position();

    {
        Vec4 start = position + state->target * time
                   + entry->get_direction() * 1.5f;
        Vec4 end = start - entry->get_direction() * depth
                 + entry->get_direction() * 1.5f;

        EntryQuery context;
        context.set(entry, entry->flags);
        state->narrow[0] = sub_13040(&start, &end, 0.25f, &context);
    }

    {
        Vec4 start = position + state->target * 0.5f
                   + entry->get_direction() * 1.5f;
        Vec4 end = start - entry->get_direction() * depth
                 + entry->get_direction() * 1.5f;

        EntryQuery context;
        context.set(entry, entry->flags);
        state->narrow[1] = sub_13040(&start, &end, 0.1f, &context);
    }
}
