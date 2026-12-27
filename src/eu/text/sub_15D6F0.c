/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015D6F0 (disc)
 * Extent   : 0x0015D6F0 .. 0x0015D770 (128 bytes, 32 instructions)
 * Callee   : `sub_15D108`, at 0x0015D108 (disc)
 * Callee   : `sub_1C00F8`, at 0x001C00F8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892A08 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#define LOCAL __attribute__((visibility("hidden")))

typedef struct {
    unsigned int step;
    float time;
    _Bool first;
} State;

typedef struct {
    char pad0[0xB4];
    float f_b4;
} Tuning;

typedef struct {
    char pad0[0x38];
    State state;
    char pad44[12];
    int f_50;
    char pad54[0x24];
    float f_78;
} Owner;

extern Tuning g_10731D00[];
extern unsigned long long sub_15D108(void *) LOCAL;
extern void sub_1C00F8(unsigned long long, int);

static inline void start(State *s, int step)
{
    s->step = step;
    s->first = 1;
    s->time = g_10731D00->f_b4;
}

void sub_15D6F0(Owner *self, int id, float time)
{
    sub_1C00F8(sub_15D108(self), 1);
    self->f_78 = time;
    self->f_50 = id;
    start(&self->state, 3);
}
