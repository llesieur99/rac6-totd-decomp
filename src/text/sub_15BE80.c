/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Includes section alignment nop at 0x15C084.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x0015BE80 (disc)
 * Extent   : 0x0015BE80 .. 0x0015C0B8 (568 bytes, 142 instructions)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_CB3D8`, at 0x000CB3D8 (disc)
 * Callee   : `sub_C2D60`, at 0x000C2D60 (disc)
 * Callee   : `sub_C2A58`, at 0x000C2A58 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008929C8, 0x008929CC, 0x008929D0, 0x008929D4,
 *            0x008929D8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_15BE80.c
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

#include "move.h"

typedef struct {
    char pad0[0xB4];
    float f_b4;
} Tuning;

typedef struct Type Type;

typedef struct {
    char pad0[0x40];
    Type *type;
    char pad44[0x64 - 0x44];
    unsigned int handle;
    char pad68[0x180 - 0x68];
} Entry;

typedef struct {
    Entry *entries;
    char pad4[12];
    unsigned int last;
} Table;

typedef struct {
    char pad0[0x80];
    unsigned int handle;
    char pad84[8];
    float time;
} Grab;

typedef struct {
    char pad0[0x120];
    Grab grab;
    char pad1b0[0x504 - 0x1B0];
    int route;
    char pad508[0x53C - 0x508];
    void *f_53c;
} Unit;

typedef struct {
    char pad0[4];
    Body *node;
    char pad8[8];
    Unit *unit;
} Owner;

typedef struct { char pad[48]; Vec pos; char rest[80]; } Point;
typedef struct { char pad[16]; } Route;

extern Tuning g_10731D00[];
extern Table g_1064FC80;
extern Point *g_10723AC0;
extern Route *g_10723AD4;
extern Entry *sub_12830(void *);
extern _Bool sub_13C10(Type *, int);
extern int sub_CB3D8(Type *, Unit *, Vec);
extern Vec sub_C2D60(Route *, const Vec *, const Vec *);
extern Vec sub_C2A58(const Body *, const Vec *);

static inline Entry *find(unsigned int id)
{
    unsigned int i = id & 65535;
    if (i > g_1064FC80.last)
        return 0;
    Entry *e = &g_1064FC80.entries[i];
    int mask = (int)((e->handle - id) | (id - e->handle)) >> 31;
    return (Entry *)((unsigned int)e & ~mask);
}

Vec sub_15BE80(Owner *self, const Vec *from)
{
    Grab *grab = &self->unit->grab;
    Entry *held;
    if (!(g_10731D00->f_b4 - (double)grab->time < 3.0f && (held = find(grab->handle)) != 0
          && held->type && sub_13C10(held->type, 185))) {
        Entry *e = sub_12830(self->unit->f_53c);
        if (e && e->type) {
            int i = sub_CB3D8(e->type, self->unit, *from);
            Point *point = i == -1 ? 0 : &g_10723AC0[i];
            return point->pos;
        }
        int index = self->unit->route;
        if (index != -1)
            return sub_C2D60(&g_10723AD4[index], &self->node->position, from);
        return sub_C2A58(self->node, from);
    }
    return self->node->position;
}
