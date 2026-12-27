/*
 * Target   : EU (BCES00052)
 * Address  : 0x00177E98 (disc)
 * Extent   : 0x00177E98 .. 0x00178020 (392 bytes, 98 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_CF558`, at 0x000CF558 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893030, 0x00893034, 0x00893038, 0x0089303C, 0x00893040, 0x00893044, 0x00893048 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct {
    unsigned int index;
    float start;
    unsigned char fresh;
} Phase;

typedef struct {
    char pad0[0xB4];
    float now;
} Clock;

typedef struct {
    char pad0[4];
    void *entry;
    char pad8[0x18];
    char flight[0x84];
    Phase phase;
} Shot;

extern Clock g_10731D00;
extern float sub_12B60(void *);
extern unsigned char sub_CF558(void *);

static inline void change(Phase *p, unsigned int index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

void sub_177E98(Shot *s)
{
    Phase *p = &s->phase;
    switch (p->index) {
    case 0:
        break;
    case 1:
        if (sub_12B60(s->entry) > 74.0f)
            change(p, 5);
        break;
    case 5:
        if (sub_CF558(s->flight))
            change(p, 6);
        break;
    case 6:
        if (sub_12B60(s->entry) > 200.0f)
            change(p, 7);
        break;
    case 7:
        if (sub_12B60(s->entry) > 199.0f)
            change(p, 8);
        break;
    case 2:
        if (sub_12B60(s->entry) > 199.0f)
            change(p, 9);
        break;
    case 3:
        if (sub_12B60(s->entry) > 141.0f)
            change(p, 10);
        break;
    case 4:
        if (sub_12B60(s->entry) > 170.0f)
            change(p, 11);
        break;
    }
}
