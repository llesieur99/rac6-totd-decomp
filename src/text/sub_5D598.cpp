/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5D598`
 * Address  : 0x0005D598 (disc)
 * Extent   : 0x0005D598 .. 0x0005D678 (224 bytes, 56 instructions)
 * Callee   : `sub_3AC08`, at 0x0003AC08 (disc)
 * Callee   : `sub_3C7B0`, at 0x0003C7B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A510, 0x0088A514 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_5D598.cpp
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

typedef struct {
    char pad[140];
    float f_8c;
} State;

typedef struct Unit Unit;
typedef struct {
    char pad[36];
    State *(*get)(Unit *, int);
} UnitTable;

struct Unit {
    UnitTable *table;
};

typedef struct {
    char pad[16];
    Unit *unit;
} Object;

extern struct {
    char pad[180];
    float now;
} g_10731D00;

extern "C" unsigned char sub_3AC08(Unit *);
extern "C" unsigned char sub_3C7B0(Unit *, int, int);

static inline double clock_now(void)
{
    return g_10731D00.now;
}

static inline bool ready(Object *self, State *state, float dist)
{
    return !sub_3AC08(self->unit) &&
           clock_now() - state->f_8c > 10.0 &&
           dist > 10.0f;
}

extern "C" int sub_5D598(Object *self, float dist)
{
    State *state = self->unit->table->get(self->unit, 108);
    if (ready(self, state, dist)) {
        state->f_8c = clock_now();
        return sub_3C7B0(self->unit, 18, 1);
    }
    return 0;
}
