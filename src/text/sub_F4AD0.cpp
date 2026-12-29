/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Strict aliasing changes the prologue at +12 bytes.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_F4AD0`
 * Address  : 0x000F4AD0 (disc)
 * Extent   : 0x000F4AD0 .. 0x000F4C08 (312 bytes, 78 instructions)
 * Callee   : `sub_11660`, at 0x00011660 (disc)
 * Callee   : `sub_116D0`, at 0x000116D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_F4AD0.cpp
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

typedef struct { char pad[52]; unsigned flags; char gap[472]; unsigned char active; } Part;
typedef struct Unit Unit;
typedef struct { char pad[36]; Part *(*get)(Unit *,int); } Table;
struct Unit { Table *table; };
typedef struct { char pad[2]; unsigned short count; } List;
typedef struct { char pad[116]; List *list; } Model;
typedef struct { char pad[128]; Model *model; } Node;
typedef struct { char pad[4]; Node *node; char gap[8]; Unit *unit; } Action;
typedef struct { char pad[10]; unsigned char flags; } Element;
typedef struct { Element *element; } Ref;
extern "C" Ref sub_11660(Model *, int);
extern "C" void sub_116D0(Node *, int, int);

extern "C" void sub_F4AD0(Action *a)
{
    a->unit->table->get(a->unit, 108)->flags &= ~4u;
    a->unit->table->get(a->unit, 111)->active = 1;
    List *list = a->node->model->list;
    unsigned i;
    for (i = 0; i < list->count; ++i) {
        Ref r = sub_11660(a->node->model, i);
        r.element->flags &= 0x3f;
    }
    sub_116D0(a->node, 0, 7);
}
