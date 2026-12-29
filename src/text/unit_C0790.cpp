/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of ten calls and nine branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C0790`
 * Address  : 0x000C0790
 * Extent   : 0x000C0790 .. 0x000C09E8 (600 bytes, 150 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_BD0A8`, at 0x000BD0A8 (disc)
 * Callee   : `sub_BC1A0`, at 0x000BC1A0 (disc)
 * Callee   : `sub_10710`, at 0x00010710 (disc)
 * Callee   : `sub_13560`, at 0x00013560 (disc)
 * Callee   : `sub_12AE0`, at 0x00012AE0 (disc)
 * Global   : `g_101D3468`, at 0x101D3468 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10724B24`, at 0x10724B24 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890164, 0x008901A4, 0x008901A8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_C0790.cpp
 *
 * The source of the function is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "lookup.h"

struct UnitEntry {
    char pad[0x68];
    unsigned flags;
};

struct Unit {
    char pad[8];
    char messages[12];
    UnitEntry *entry;
};

struct Query { char data[0x440]; };

struct MessageGroup : Unit {
    char pad18[0x108];
    Query query;
    int group_id;
};

struct Message { char pad[0x10]; Handle target; };

struct Found { char pad[0x20]; Handle target; };

extern Pool g_1064FC80;

extern Group *g_10724B24;

extern struct Flags { char pad[8]; unsigned use_empty; } g_101D3468;

extern "C" Found *sub_12960(char *, int);

extern "C" int sub_BD0A8(Query *, Found *);

extern "C" void sub_BC1A0(Query *, UnitEntry *);

extern "C" Message *sub_10710(int);

extern "C" void sub_13560(char *, Message *);

extern "C" unsigned sub_12AE0(unsigned short, unsigned **);

static inline unsigned char accepts(MessageGroup *owner, Found *source)
{
    int ok;
    if (g_101D3468.use_empty)
        ok = sub_BD0A8(&owner->query, 0);
    else
        ok = sub_BD0A8(&owner->query, source);
    sub_BC1A0(&owner->query, owner->entry);
    return ok;
}

static inline Message *copy_of(const Found *source)
{
    Message *message = sub_10710(1259);
    message->target = source->target;
    return message;
}

static inline void deliver(Unit *unit, Message *message)
{
    unit->entry->flags |= 0x04000000;
    sub_13560(unit->messages, message);
}

extern "C" void sub_C0790(MessageGroup *owner)
{
    Found *source = sub_12960(owner->messages, 105);
    if (!accepts(owner, source))
        return;

    Message *message = copy_of(source);
    deliver(owner, message);

    int id = owner->group_id;
    Group *group = id == -1 ? 0 : &g_10724B24[id];
    if (group) {
        unsigned *keys;
        sub_12AE0(id, &keys);
        for (unsigned i = 0; i < group->count; ++i) {
            Node *entry = lookup(&g_1064FC80, keys[i]);
            if (entry) {
                Message *copy = copy_of(source);
                deliver(entry->unit, copy);
            }
        }
    }
}
