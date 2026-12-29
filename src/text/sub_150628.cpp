/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_150628`
 * Address  : 0x00150628 (disc)
 * Extent   : 0x00150628 .. 0x00150718 (240 bytes, 60 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_150628.cpp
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

typedef struct Owner Owner;
typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;
struct Owner { Table *table; char pad4[4]; char list[4]; };
typedef struct Item { char pad0[4]; void *next; char pad8[8]; int kind; } Item;
typedef struct { char pad[16]; Owner *owner; } State;

extern "C" Item *sub_12960(void *, int);
extern "C" bool sub_BEE48(Owner *, int, int);

extern "C" int sub_150628(State *s)
{
    for (Item *item = sub_12960(s->owner->list, 731); item; item = (Item *)item->next) {
        if (item->kind == 4) {
            int action = s->owner->table->select(s->owner, 7);
            if (sub_BEE48(s->owner, action, 1))
                return 1;
        }
    }
    return 0;
}
