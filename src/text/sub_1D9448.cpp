/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 2 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1D9448`
 * Address  : 0x001D9448 (disc)
 * Extent   : 0x001D9448 .. 0x001D94B8 (112 bytes, 28 instructions)
 * Callee   : `sub_680A0`, at 0x000680A0 (disc)
 * Callee   : `sub_692D0`, at 0x000692D0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895208, 0x0089520C, 0x00895210, 0x00895214, 0x00895218 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
#include "vec4.h"

typedef struct {
    char pad[48];
    Vec4 pos;
} Node;

typedef struct {
    char pad[20];
    Node *node;
    char pad18[24];
    char f_30[16];
} Object;

extern void sub_680A0(char *);
extern void sub_692D0(char *, Vec4, float, float, float, float, float);

void sub_1D9448(Object *self)
{
    sub_680A0(self->f_30);
    sub_692D0(self->f_30, self->node->pos, 10.0f, 15.0f, 0.05f, 7.0f, 0.75f);
}
}
