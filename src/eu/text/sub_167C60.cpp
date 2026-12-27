/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_167C60`
 * Address  : 0x00167C60 (disc)
 * Extent   : 0x00167C60 .. 0x00167DD8 (376 bytes, 94 instructions)
 * Callee   : `sub_167608`, at 0x00167608 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892C10, 0x00892C1C, 0x00892C20, 0x00892C24, 0x00892C28, 0x00892C2C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 */
extern "C" {
#include "actor.h"
}

typedef struct { Word words[3]; } Info12 __attribute__((aligned(8)));

typedef struct {
    char pad_0[0x5C];
    float f_5c;
    char pad_60[0x80 - 0x60];
    Word f_80;
} Sub228;

typedef struct {
    char pad_0[0x228];
    Sub228 f_228;
} Unit5EA0;

typedef struct {
    Info12 f_0;
    char pad_c[4];
    Word f_10;
    float f_14;
    char pad_18[4];
    int f_1c;
    float f_20;
    float x,y;
    float f_2c;
} Params;

typedef struct {
    char pad_0[0x10];
    Unit5EA0 *unit;
    char pad_14[4];
    Info12 f_18;
    char pad_24[4];
    Phase phase;
    Word f_34;
    int other;
    int f_38;
    float f_3c;
    float x,y;
    Word f_40;
    float f_44;
    float f_48;
} Owner;

extern "C" Params *sub_167608(unsigned long long) __attribute__((visibility("hidden")));
extern "C" void sub_167C60(Owner *o);

static inline float random_unit(void)
{
    Word v = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = v >> 1;
    return (v >> 8) * (1.0f / 16777216.0f);
}

void sub_167C60(Owner *o)
{
    Params *p = sub_167608((Word)o);
    int v1c = p->f_1c;
    float chance = p->f_20;
    o->f_38 = v1c;
    o->f_34 = p->f_10;
    o->f_3c = p->f_14;
    __builtin_memcpy(&o->f_18, &p->f_0, 12);
    o->x=p->x;
    o->y=p->y;
    o->f_48 = p->f_2c;
    if (random_unit() < chance && o->f_38 != -1) {
        float u = random_unit();
        float t = o->f_3c;
        o->f_40 = 2;
        float a = u * t * 0.5f + 0.1f;
        o->f_3c = a;
        o->f_44 = t - a;
    } else {
        o->f_40 = 3;
    }
    Sub228 *s = &o->unit->f_228;
    s->f_5c = -1.0f;
    s->f_80 |= 8;
    change(&o->phase, 0);
}
