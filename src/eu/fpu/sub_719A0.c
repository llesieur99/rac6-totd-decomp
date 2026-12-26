/*
 * Target   : EU (BCES00052)
 * Address  : 0x000719A0 (disc)
 * Extent   : 0x000719A0 .. 0x00071BF0 (592 bytes, 148 instructions)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_13800`, at 0x00013800 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088ACB8, 0x0088ACC0, 0x0088ACC4, 0x0088ACC8, 0x0088ACCC, 0x0088ACD0 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/actor.h"
typedef struct { char data[16]; } Path;
typedef struct { char data[144]; } Record;
extern Record *g_10723AC0;
extern struct PathCount { int count; } g_10723AC4;
extern Path *g_10723AC8;
typedef struct {
    char pad[92];
    int path, other, entry;
    Word key;
    float divisor, override, rate, start, end, wait1, wait2;
    Word handle;
    float weight;
} Config;
typedef struct { char pad[64]; Config *data; } Ref;
typedef struct {
    char pad[96];
    float weight;
    char gap[8];
    Word owner;
    char gap2[4];
    Phase phase;
    Path *first, *second;
    Record *entry;
    Word key;
    float length, ratio, duration, start, end, wait1, wait2;
    float a,b,c,d;
    Word handle;
} Sequence;
extern Ref *sub_12830(Word);
extern float sub_13800(Path *, int);
static inline Path *path_at(int i)
{
    return i >= 0 && i < g_10723AC4.count ? &g_10723AC8[i] : 0;
}

void sub_719A0(Sequence *s)
{
    Config *p = sub_12830(s->owner)->data;
    s->first = path_at(p->path);
    s->length = sub_13800(s->first,0);
    float duration = s->length / p->divisor;
    s->duration = ppu_fsel(ppu_fneg(p->override),duration,p->override);
    if (p->other != -1) {
        s->second = path_at(p->other);
        s->ratio = sub_13800(s->second,0) / s->length;
    } else if (p->entry != -1)
        s->entry = &g_10723AC0[p->entry];
    else
        s->key = p->key;
    s->wait1 = p->wait1;
    s->wait2 = p->wait2;
    float start = p->start;
    if (start > 0) {
        s->start = start;
        s->end = ppu_fsel(p->end,p->end,start);
    } else if (p->rate > 0)
        s->end = s->start = s->duration / p->rate;
    else
        s->end = s->start = -1.0f;
    s->handle = 0;
    if (p->handle != -1u) s->handle = p->handle;
    s->a = 0;
    s->b = 0;
    s->d = 0;
    s->c = 0;
    if (p->weight > 0) s->weight = p->weight;
    change(&s->phase,0);
}
