/*
 * Target   : EU (BCES00052)
 * Address  : 0x00174BF8 (disc)
 * Extent   : 0x00174BF8 .. 0x00174D10 (280 bytes, 70 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_68040`, at 0x00068040 (disc)
 * Callee   : `sub_68070`, at 0x00068070 (disc)
 * Callee   : `sub_692A0`, at 0x000692A0 (disc)
 * Global   : `g_843040`, at 0x00843040 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892F28, 0x00892F2C, 0x00892F30, 0x00892F34, 0x00892F38,
 *            0x00892F3C, 0x00892F40, 0x00892F44, 0x00892F48 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Names and layouts are provisional.
 */
#include "vec4.h"

typedef struct { char data[32]; } Clip;
typedef struct { char pad[0x40]; Clip *clips; } Model;
typedef struct { char pad[0x30]; Vec4 pos; char pad40[0x14]; Model *model; } Entry;
typedef struct { char pad[0x14]; Entry *entry; } Unit;
typedef struct { const void *table; char pad4[0x30]; int f34; char pad38[0x1c]; } Effect;
typedef struct { char pad[8]; _Bool fresh; } Phase;
typedef struct {
    char pad[16];
    Unit *unit;
    char pad14[12];
    Effect effect;
    Phase phase;
    char pad80[0x2b];
    _Bool done;
} Object;

extern const char g_843040[];
extern _Bool sub_11330(Entry *);
extern void sub_11230(Entry *, Clip *, float, float, float);
extern void sub_68040(Effect *);
extern void sub_68070(Effect *);
extern void sub_692A0(Effect *, Vec4, float, float, float, float, float);

static inline _Bool take_fresh(Phase *p)
{
    _Bool fresh = p->fresh;
    p->fresh = 0;
    return fresh;
}

void sub_174BF8(Object *self)
{
    if (take_fresh(&self->phase)) {
        Entry *entry = self->unit->entry;
        sub_11230(entry, &entry->model->clips[25], 0.0f, 1.0f, 0.05f);
        Effect *effect = &self->effect;
        sub_68040(effect);
        effect->table = g_843040;
        effect->f34 = 0;
        sub_68070(effect);
        sub_692A0(effect, self->unit->entry->pos, 50.0f, 300.0f, 0.2f, 10.0f, 1.2f);
    }
    if (sub_11330(self->unit->entry)) {
        self->done = 1;
        sub_68040(&self->effect);
    }
}
