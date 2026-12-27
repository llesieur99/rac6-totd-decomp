/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015FA58 (disc)
 * Extent   : 0x0015FA58 .. 0x0015FB18 (192 bytes, 48 instructions)
 * Callee   : `sub_107C0`, at 0x000107C0 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892A5C, 0x00892A60, 0x00892A64, 0x00892A68 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "move.h"

typedef struct {
    char pad[0xA4];
    float step;
} Clock;

typedef struct {
    char pad0[4];
    Body *node;
    char pad8[0xA0 - 8];
    int mode;
    char padA4[0xC4 - 0xA4];
    float target;
    char padC8[8];
    Vec at;
    float speed;
} Owner;

extern Clock g_10731D00;
extern float sub_107C0(float, float, float *, float, float, float, float);
extern void sub_13960(Body *);

void sub_15FA58(Owner *self)
{
    if (self->mode == 3) {
        float step = g_10731D00.step;
        sub_107C0(0.0f, self->target - self->at.y, &self->speed, 7.5f, 7.5f, 15.0f, step);
        self->at.y += step * self->speed;
        self->node->position = self->at;
        sub_13960(self->node);
    }
}
