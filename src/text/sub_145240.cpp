/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_145240`
 * Address  : 0x00145240 (disc)
 * Extent   : 0x00145240 .. 0x00145398 (344 bytes, 86 instructions)
 * Callee   : `sub_12AE0`, at 0x00012AE0 (disc)
 * Callee   : `sub_10710`, at 0x00010710 (disc)
 * Callee   : `sub_13560`, at 0x00013560 (disc)
 * Global   : `g_10724B24`, at 0x10724B24 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892508, 0x0089250C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_145240.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor.h"

typedef struct {
    char pad[4];
    unsigned short count;
    char rest[4];
} Group;
typedef struct {
    char pad[0x68];
    unsigned int flags;
} GroupOwner;
typedef struct {
    char pad[8];
    char selection[12];
    GroupOwner *owner;
} GroupMember;
typedef struct {
    char pad[16];
    int mode;
} EntryConfig;

extern Group *g_10724B24;
extern "C" void sub_12AE0(unsigned short, Word **);
extern "C" EntryConfig *sub_10710(int);
extern "C" void sub_13560(void *, EntryConfig *);

static inline Entry *lookup_id(Word id)
{
    Word index = id & 0xffff;
    if (index <= g_1064FC80.last) {
        Entry *entry = &g_1064FC80.entries[index];
        Word current = entry->id;
        int different = (int)((current - id) | (id - current)) >> 31;
        return (Entry *)((Word)entry & ~different);
    }
    return 0;
}

typedef struct { char pad[32]; int group; } Action;
extern "C" void sub_145240(Action *a)
{
    Group *group = a->group == -1 ? 0 : &g_10724B24[a->group];
    if (group) {
        int i;
        for (i = 0; i < group->count; ++i) {
            Word *keys;
            sub_12AE0(a->group, &keys);
            EntryConfig *message = sub_10710(731);
            message->mode = 7;
            Entry *entry = lookup_id(keys[i]);
            if (entry) {
                GroupMember *member = (GroupMember *)entry->unit;
                member->owner->flags |= 0x04000000;
                sub_13560(member->selection, message);
            }
        }
    }
}
