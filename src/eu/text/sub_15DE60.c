/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015DE60 (disc)
 * Extent   : 0x0015DE60 .. 0x0015DF9C (316 bytes, 79 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_12C40`, at 0x00012C40 (disc)
 * Callee   : `sub_12730`, at 0x00012730 (disc)
 * Callee   : `sub_15D108`, at 0x0015D108 (disc)
 * Callee   : `sub_1C0918`, at 0x001C0918 (disc)
 * Callee   : `sub_12D20`, at 0x00012D20 (disc)
 * Callee   : `sub_15DB60`, at 0x0015DB60 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_008630D0`, at 0x008630D0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892A08, 0x00892A0C, 0x00892A24 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "move.h"

typedef struct {
    char pad0[0xB4];
    float f_b4;
} Tuning;

typedef struct {
    Vec *position;
    unsigned int count;
} Path;

typedef struct {
    char pad0[4];
    void *node;
    char pad8[0x3C - 8];
    float start;
    char pad40[0x50 - 0x40];
    Path *path;
    char pad54[0x60 - 0x54];
    Vec at;
    char pad70[8];
    float rate;
} Owner;

extern Tuning g_10731D00[];
extern char g_008630D0[];
extern int sub_10DC0(void *);
extern float sub_12C40(void *, unsigned long long);
extern Vec sub_12730(Path *, float, int);
extern void *sub_15D108(void *) LOCAL;
extern void sub_1C0918(unsigned long long, unsigned long long, int);
extern void sub_12D20(int, void *, void *, int, float, int, int);
extern void sub_15DB60(void *, int, unsigned long long) LOCAL;

void sub_15DE60(Owner *self)
{
    int id = sub_10DC0(self->node);
    float length = sub_12C40(self->node, (unsigned int)id);
    float steps = length / self->rate;
    float t = (g_10731D00->f_b4 - self->start) / steps * (float)(self->path->count - 1);
    self->at = sub_12730(self->path, t, 0);
    unsigned long long body = (unsigned int)sub_15D108(self);
    unsigned long long at = (unsigned int)&self->at;
    sub_1C0918(body, at, 0);
    sub_1C0918(body, at, 1);
    sub_12D20(100, g_008630D0, self, 0, 0.0f, 0, 0);
    sub_15DB60(self, 1, at);
    sub_15DB60(self, 0, at);
}
