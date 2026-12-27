/*
 * Target   : EU (BCES00052)
 * Address  : 0x001785D0 (disc)
 * Extent   : 0x001785D0 .. 0x001787A0 (464 bytes, 116 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_178140`, at 0x00178140 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893040, 0x00893044, 0x00893048, 0x0089304C, 0x00893064, 0x00893068, 0x0089306C, 0x00893070 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct {
    char data[32];
} Clip;

typedef struct {
    char pad0[0x40];
    Clip *clips;
} Model;

typedef struct {
    char pad0[0x54];
    Model *model;
} Entry;

typedef struct {
    char pad0[0x14];
    Entry *entry;
} Unit;

typedef struct {
    unsigned int index;
    float start;
    unsigned char fresh;
} Phase;

typedef struct {
    char pad0[4];
    void *part;
    char pad8[8];
    Unit *owner;
    char pad14[0x90];
    Phase phase;
} Shot;

extern unsigned char sub_11330(void *);
extern void sub_11230(Entry *, Clip *, float, float, float);
extern void sub_178140(Shot *) __attribute__((visibility("hidden")));

static inline void play(Unit *u, int clip, float frame, float blend)
{
    Entry *e = u->entry;
    sub_11230(e, &e->model->clips[clip], frame, 1.0f, blend);
}

void sub_1785D0(Shot *s)
{
    switch (s->phase.index) {
    case 2:
        sub_178140(s);
        break;
    case 8:
        if (sub_11330(s->part))
            play(s->owner, 18, 220.0f, 0.1f);
        sub_178140(s);
        break;
    case 9:
        if (sub_11330(s->part))
            play(s->owner, 20, 199.0f, 0.1f);
        sub_178140(s);
        break;
    case 10:
        if (sub_11330(s->part))
            play(s->owner, 21, 141.0f, 0.1f);
        sub_178140(s);
        break;
    case 11:
        if (sub_11330(s->part))
            play(s->owner, 22, 170.0f, 0.05f);
        sub_178140(s);
        break;
    }
}
