/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_69BD8`
 * Address  : 0x00069BD8 (disc)
 * Extent   : 0x00069BD8 .. 0x00069CD8 (256 bytes, 64 instructions)
 * Callee   : `sub_11350`, at 0x00011350 (disc)
 * Callee   : `sub_13760`, at 0x00013760 (disc)
 * Callee   : `sub_12FA0`, at 0x00012FA0 (disc)
 * Callee   : `sub_10EA0`, at 0x00010EA0 (disc)
 * Callee   : `sub_12DC0`, at 0x00012DC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_69BD8.cpp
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

#include "listener_groups.h"
typedef struct { char state[16]; } Iterator;
extern "C" void sub_11350(Iterator *);
extern "C" bool sub_13760(Iterator *);
extern "C" void *sub_12FA0(Iterator *);
extern "C" void sub_10EA0(void *);
extern "C" void sub_12DC0(Iterator *);

extern "C" void sub_69BD8(Manager *self)
{
    Iterator it;
    sub_11350(&it);
    while (sub_13760(&it)) {
        void *item = sub_12FA0(&it);
        Listener *p;
        sub_10EA0(item);
        for (p = self->head; p; p = p->next)
            p->table->notify(p, item);
        sub_12DC0(&it);
    }
}
