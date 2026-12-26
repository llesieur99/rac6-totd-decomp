/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005D568 (disc)
 * Extent   : 0x0005D568 .. 0x0005D648 (224 bytes, 56 instructions)
 * Callee   : `sub_3ABD8`, at 0x0003ABD8 (disc)
 * Callee   : `sub_3C780`, at 0x0003C780 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A510, 0x0088A514 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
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

extern unsigned char sub_3ABD8(Unit *);
extern unsigned char sub_3C780(Unit *, int, int);

static inline double clock_now(void)
{
    return g_10731D00.now;
}

static inline _Bool ready(Object *self, State *state, float dist)
{
    return !sub_3ABD8(self->unit) &&
           clock_now() - state->f_8c > 10.0 &&
           dist > 10.0f;
}

int sub_5D568(Object *self, float dist)
{
    State *state = self->unit->table->get(self->unit, 108);
    if (ready(self, state, dist)) {
        state->f_8c = clock_now();
        return sub_3C780(self->unit, 18, 1);
    }
    return 0;
}
