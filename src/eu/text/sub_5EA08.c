/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005EA08 (disc)
 * Extent   : 0x0005EA08 .. 0x0005EA78 (112 bytes, 28 instructions)
 * Callee   : `sub_68070`, at 0x00068070 (disc)
 * Callee   : `sub_692A0`, at 0x000692A0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A550, 0x0088A554, 0x0088A558, 0x0088A55C, 0x0088A560 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */
#include "vec4.h"

typedef struct {
    char pad[48];
    Vec4 pos;
} Node;

typedef struct {
    char pad[4];
    Node *node;
    char pad8[152];
    char f_a0[16];
} Object;

extern void sub_68070(char *);
extern void sub_692A0(char *, Vec4, float, float, float, float, float);

void sub_5EA08(Object *self)
{
    sub_68070(self->f_a0);
    sub_692A0(self->f_a0, self->node->pos, 20.0f, 40.0f, 0.1f, 10.0f, 1.0f);
}
