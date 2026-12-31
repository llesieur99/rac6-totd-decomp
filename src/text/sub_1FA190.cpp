/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 5 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1FA190`
 * Address  : 0x001FA190 (disc)
 * Extent   : 0x001FA190 .. 0x001FA388 (504 bytes, 126 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11520`, at 0x00011520 (disc)
 * Callee   : `sub_12C70`, at 0x00012C70 (disc)
 * Callee   : `sub_13930`, at 0x00013930 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00895B78 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
#include "lookup.h"

struct Table_1FA160 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct Holder_1FA190 {
    char pad_0[0x54];
    struct Table_1FA160 *f_54;
    char pad_58[0x3C];
    unsigned int f_94;
};
struct Found_1FA190 {
    char pad_0[0x14];
    struct Holder_1FA190 *f_14;
    char pad_18[0xC0];
    unsigned int f_d8;
};
struct Self_1FA190 {
    char pad_0[0x4];
    struct Holder_1FA190 *f_4;
    char pad_8[0xC];
    char *f_14;
    unsigned int f_18;
    unsigned int f_1c;
    char pad_20[0x60];
    unsigned int f_80;
};

extern unsigned char sub_13C10(struct Found_1FA190 *, int);
extern Pool g_1064FC80;
extern void sub_11230(struct Holder_1FA190 *, unsigned int, float, float, float);
extern struct Found_1FA190 *sub_11520(char *);
extern char *sub_12C70(struct Holder_1FA190 *);
extern void sub_13930(unsigned int, char *, char *, struct Holder_1FA190 *);

void sub_1FA190(struct Self_1FA190 *self, float f0, float f1, float f2)
{
    char *state = self->f_14;
    self->f_18 = 0;
    struct Found_1FA190 *found = sub_11520(state + 0x1E00);
    if (sub_13C10(found, 666)) {
        struct Holder_1FA190 *other = (struct Holder_1FA190 *)lookup(&g_1064FC80, found->f_d8);
        struct Holder_1FA190 *child = found->f_14;
        sub_11230(self->f_4, (self->f_1c << 5) + self->f_4->f_54->f_40, f0, f1, f2);
        char *first = sub_12C70(self->f_4);
        sub_11230(child, child->f_54->f_40 + 0x60, f0, f1, f2);
        char *second = sub_12C70(child);
        sub_11230(other, other->f_54->f_40 + 0x40, f0, f1, f2);
        char *third = sub_12C70(other);
        sub_13930(self->f_4->f_94, first, second, child);
        sub_13930(self->f_4->f_94, first, third, other);
    }
}
}
