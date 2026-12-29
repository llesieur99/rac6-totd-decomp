/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Names and layouts are provisional.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_174C28`
 * Address  : 0x00174C28 (disc)
 * Extent   : 0x00174C28 .. 0x00174D40 (280 bytes, 70 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_68070`, at 0x00068070 (disc)
 * Callee   : `sub_680A0`, at 0x000680A0 (disc)
 * Callee   : `sub_692D0`, at 0x000692D0 (disc)
 * Global   : `g_843040`, at 0x00843040 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892F28, 0x00892F2C, 0x00892F30, 0x00892F34, 0x00892F38,
 *            0x00892F3C, 0x00892F40, 0x00892F44, 0x00892F48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_174C28.cpp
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

#include "vec4.h"

typedef struct { char data[32]; } Clip;
typedef struct { char pad[0x40]; Clip *clips; } Model;
typedef struct { char pad[0x30]; Vec4 pos; char pad40[0x14]; Model *model; } Entry;
typedef struct { char pad[0x14]; Entry *entry; } Unit;
typedef struct { const void *table; char pad4[0x30]; int f34; char pad38[0x1c]; } Effect;
typedef struct { char pad[8]; bool fresh; } Phase;
typedef struct {
    char pad[16];
    Unit *unit;
    char pad14[12];
    Effect effect;
    Phase phase;
    char pad80[0x2b];
    bool done;
} Object;

extern const char g_843040[];
extern "C" bool sub_11330(Entry *);
extern "C" void sub_11230(Entry *, Clip *, float, float, float);
extern "C" void sub_68070(Effect *);
extern "C" void sub_680A0(Effect *);
extern "C" void sub_692D0(Effect *, Vec4, float, float, float, float, float);

static inline bool take_fresh(Phase *p)
{
    bool fresh = p->fresh;
    p->fresh = 0;
    return fresh;
}

extern "C" void sub_174C28(Object *self)
{
    if (take_fresh(&self->phase)) {
        Entry *entry = self->unit->entry;
        sub_11230(entry, &entry->model->clips[25], 0.0f, 1.0f, 0.05f);
        Effect *effect = &self->effect;
        sub_68070(effect);
        effect->table = g_843040;
        effect->f34 = 0;
        sub_680A0(effect);
        sub_692D0(effect, self->unit->entry->pos, 50.0f, 300.0f, 0.2f, 10.0f, 1.2f);
    }
    if (sub_11330(self->unit->entry)) {
        self->done = 1;
        sub_68070(&self->effect);
    }
}
