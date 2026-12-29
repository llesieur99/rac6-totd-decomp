/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x00111CE8 (disc)
 * Extent   : 0x00111CE8 .. 0x00111E58 (368 bytes, 92 instructions)
 * Callee   : `sub_18EDB8`, at 0x0018EDB8 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00891648 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_111CE8.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 *
 * The file is in C, though the game's own files are C++ where this
 * function lies: the same statements in C++ give other bytes, and no C++
 * form that gives the disc's is known (docs/COMPILER.md, the language of
 * the game's files).
 */

typedef struct { char gap[88]; int (*id)(void *, int); } Table;
extern unsigned char sub_BEE48(void *, int, int);
typedef struct { Table *table; char gap[596]; char handle[8], pad[862]; signed char mode; } Unit;
typedef struct { char gap[16]; Unit *unit; char pad[120]; float timer; signed char mode; } Action;
extern unsigned char sub_18EDB8(Unit *);
extern unsigned char sub_11190(void *);

int sub_111CE8(Action *a)
{
    Unit *u = a->unit;
    if (sub_18EDB8(u)) return sub_BEE48(a->unit, 1053, 1);
    if (a->timer <= 0.f) {
        void *h = a->unit->handle;
        if (h && sub_11190(h)) {
            u->mode = a->mode;
            switch (a->mode) {
            case 0: return sub_BEE48(a->unit, 1051, 1);
            case 1: {
                int id = a->unit->table->id(a->unit, 15);
                return sub_BEE48(a->unit, id, 1);
            }
            case 2: return sub_BEE48(a->unit, 1055, 1);
            }
        }
    }
    return 0;
}
