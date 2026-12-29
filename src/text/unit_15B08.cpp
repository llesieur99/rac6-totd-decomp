/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_15B08`: a routine of five calls and 13 branches.
 * * `sub_15EF8`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_15B08`
 * Address  : 0x00015B08
 * Extent   : 0x00015B08 .. 0x00015D18 (528 bytes, 132 instructions)
 * Symbol   : `sub_15EF8`
 * Address  : 0x00015EF8
 * Extent   : 0x00015EF8 .. 0x00015F28 (48 bytes, 12 instructions)
 * Callee   : `sub_12EF0`, at 0x00012EF0 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13510`, at 0x00013510 (disc)
 * Callee   : `sub_10B60`, at 0x00010B60 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00887FC4, 0x00887FC8, 0x00887FCC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_15B08.cpp
 *
 * The source of `sub_15B08` and `sub_15EF8` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "lookup.h"
#include "records.h"

struct UnitTable { char pad[60]; unsigned char (*test)(Unit *); };

struct Unit { UnitTable *table; };

struct Reference { Handle handle; unsigned flags; };

extern "C" void sub_12EF0(Reference *);

extern "C" unsigned char sub_11190(Reference *);

extern const Handle g_10027BE0, g_10027BC0;

extern Pool g_1064FC80;

extern "C" unsigned char sub_13510(Vec *, void *, int);

extern "C" int sub_10B60(Vec *, void *);

static inline bool accepts(Unit *unit)
{
    return unit && !unit->table->test(unit);
}

/* Whether the node of the handle is in one of the two regions of the
 * selection; a selection with no region takes every node. */
extern "C" unsigned char sub_15B08(Selection *self, Handle handle)
{
    Reference ref;
    sub_12EF0(&ref);
    ref.handle = handle;
    ref.flags = 0;
    if (!sub_11190(&ref))
        return 0;
    Node *node = lookup(&g_1064FC80, (ref.handle & g_10027BE0) >> g_10027BC0);
    if (!accepts(node->unit))
        return 0;
    bool in_first = self->first && sub_13510(&node->position, self->first, 0);
    bool in_second = self->second && sub_10B60(&node->position, self->second);
    return in_first || in_second || (!self->first && !self->second);
}

extern "C" unsigned char sub_15EF8(Selection *self)
{
    return sub_15B08(self, self->record.handle);
}
