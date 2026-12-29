/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_C11E0`: a routine of six calls and five branches.
 * * `sub_C1340`: a routine of three calls and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C11E0`
 * Address  : 0x000C11E0
 * Extent   : 0x000C11E0 .. 0x000C1340 (352 bytes, 88 instructions)
 * Symbol   : `sub_C1340`
 * Address  : 0x000C1340
 * Extent   : 0x000C1340 .. 0x000C14E0 (416 bytes, 104 instructions)
 * Callee   : `sub_12EF0`, at 0x00012EF0 (disc)
 * Callee   : `sub_13590`, at 0x00013590 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_13FA0`, at 0x00013FA0 (disc)
 * Callee   : `sub_10380`, at 0x00010380 (disc)
 * Callee   : `sub_12890`, at 0x00012890 (disc)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008901A4, 0x008901BC, 0x008901C0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_C11E0.cpp
 *
 * The source of `sub_C11E0` and `sub_C1340` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "c_target.h"

extern "C" void sub_12EF0(Reference *);

extern "C" const Word *sub_13590(Entry *);

extern "C" Vec sub_13310(Reference *);

extern "C" unsigned char sub_13FA0(void *, Vec);

extern "C" void sub_10380(TargetFilter *, Entry *, Reference *);

extern "C" void sub_12890(TargetFilter *, Reference *);

extern "C" void sub_C11E0(TargetOwner *owner, HandleRef target)
{
    Entry *entry = lookup(target);
    if (!entry)
        return;

    Reference ref;
    sub_12EF0(&ref);
    ref.handle = target.v;
    ref.flags = 0;
    const Word *flags = sub_13590(entry);
    TargetFilter *filter = &owner->filter;
    if (flags && (filter->flags & *flags)) {
        if (sub_13FA0(filter->region, sub_13310(&ref)))
            sub_10380(filter, owner->entry, &ref);
        else
            sub_12890(filter, &ref);
    }
}

typedef struct { char pad[16]; HandleRef target; } TargetMessage;

extern "C" void *sub_12960(void *, int);

static inline Word key_of(const HandleRef &h) { return (g_10027BE0 & h.v) >> g_10027BC0; }

static inline Entry *entry_at(Word id)
{
    Word index = id & 0xffff;
    if (index > g_1064FC80.last)
        return 0;
    Entry *entry = &g_1064FC80.entries[index];
    int different = (int)((entry->id - id) | (id - entry->id)) >> 31;
    return (Entry *)((Word)entry & ~different);
}

static inline Entry *entry_of(const HandleRef &h) { return entry_at(key_of(h)); }

static inline bool has_flags(const HandleRef &h)
{
    Entry *entry = entry_of(h);
    return entry && sub_13590(entry);
}

static inline Word flags_of(const HandleRef &h) { return *sub_13590(entry_of(h)); }

/* Takes the target a message names, unless its flags rule it out. */
extern "C" void sub_C1340(TargetOwner *owner)
{
    void *found = sub_12960(owner->messages, 1259);
    if (!found)
        return;

    TargetMessage *message = (TargetMessage *)found;
    owner->state = 2;
    if (!has_flags(message->target))
        return;
    if ((flags_of(message->target) & 0x2810) == 0)
        sub_C11E0(owner, message->target);
}
