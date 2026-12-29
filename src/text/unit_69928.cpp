/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_69928`: a leaf routine.
 * * `sub_69960`: a routine of one call and one branch.
 * * `sub_69E48`: a routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_69928`
 * Address  : 0x00069928 (disc)
 * Extent   : 0x00069928 .. 0x00069960 (56 bytes, 14 instructions)
 * Symbol   : `sub_69960`
 * Address  : 0x00069960 (disc)
 * Extent   : 0x00069960 .. 0x00069994 (52 bytes, 13 instructions)
 * Symbol   : `sub_69E48`
 * Address  : 0x00069E48 (disc)
 * Extent   : 0x00069E48 .. 0x00069F28 (224 bytes, 56 instructions)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AA90, 0x0088AA94 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_69928.cpp
 *
 * The source of `sub_69E48` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef unsigned long long Handle;

struct Group {
    char pad_0[0x2130];
    Handle handle;
    char pad_2138[0x98];
};

struct Manager {
    char pad_0[4];
    Group *items[4];
    int index[4];
    int count;
};

extern const Handle g_10027BC0, g_10027BE0;

extern "C" int sub_69928(Manager *self, Group *group)
{
    return self->index[(group->handle & g_10027BE0) >> g_10027BC0];
}

extern "C" bool sub_69960(Manager *self, Group *group)
{
    return sub_69928(self, group) != -1;
}

extern "C" void sub_69E48(Manager *self, Group *group)
{
    int index = sub_69928(self, group);
    if (index != -1) {
        self->index[(group->handle & g_10027BE0) >> g_10027BC0] = -1;
        if (index < --self->count) {
            Group *last = self->items[self->count];
            self->items[index] = last;
            self->index[(last->handle & g_10027BE0) >> g_10027BC0] = index;
        }
    }
}
