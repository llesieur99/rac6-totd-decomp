/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 3 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895718, 0x00895738, 0x0089573C (disc)
 * BSS      : `g_101D5E98`, at 0x101D5E98 (disc), 2340 bytes
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Callee   : `sub_10A50`, at 0x00010A50 (disc)
 * Callee   : `sub_10B60`, at 0x00010B60 (disc)
 * Callee   : `sub_10C30`, at 0x00010C30 (disc)
 * Symbol   : `sub_1EA4E8`
 * Address  : 0x001EA4E8 (disc)
 * Extent   : 0x001EA4E8 .. 0x001EA5D0 (232 bytes)
 * Symbol   : `sub_1EA5D0`
 * Address  : 0x001EA5D0 (disc)
 * Extent   : 0x001EA5D0 .. 0x001EA6B8 (232 bytes)
 * Symbol   : `sub_1EA6B8`
 * Address  : 0x001EA6B8 (disc)
 * Extent   : 0x001EA6B8 .. 0x001EA798 (224 bytes)
 * Symbol   : `sub_1EA880`
 * Address  : 0x001EA880 (disc)
 * Extent   : 0x001EA880 .. 0x001EA960 (224 bytes)
 * Symbol   : `sub_1EA960`
 * Address  : 0x001EA960 (disc)
 * Extent   : 0x001EA960 .. 0x001EAA40 (224 bytes)
 * Symbol   : `sub_1EAA40`
 * Address  : 0x001EAA40 (disc)
 * Extent   : 0x001EAA40 .. 0x001EAB20 (224 bytes)
 * Symbol   : `sub_1EAB20`
 * Address  : 0x001EAB20 (disc)
 * Extent   : 0x001EAB20 .. 0x001EAC00 (224 bytes)
 * Symbol   : `sub_1EAC00`
 * Address  : 0x001EAC00 (disc)
 * Extent   : 0x001EAC00 .. 0x001EACE0 (224 bytes)
 * Symbol   : `sub_1EBD48`
 * Address  : 0x001EBD48 (disc)
 * Extent   : 0x001EBD48 .. 0x001EBE68 (288 bytes)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * Tests a position against the targets of the lists of one object.  The
 * object's size is a lower bound: it ends after the first entry of the last
 * list these functions read.
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

#include "target_lists_1EA6B8.h"

TargetLists g_101D5E98;

extern "C"
Target *sub_1EA4E8(void *position)
{
    unsigned i;
    for (i = 0; i < g_101D5E98.count_8; i++) {
        Target *target = sub_10A50(g_101D5E98.items_c[i]);
        if (target && target->f_c && sub_10B60(position, target->object))
            return target;
    }
    return 0;
}

extern "C"
Target *sub_1EA5D0(void *position)
{
    unsigned i;
    for (i = 0; i < g_101D5E98.count_4c; i++) {
        Target *target = sub_10A50(g_101D5E98.items_50[i]);
        if (target && target->f_c && sub_10B60(position, target->object))
            return target;
    }
    return 0;
}

extern "C"
int sub_1EA6B8(void *position)
{
    unsigned i;
    for (i = 0; i < g_101D5E98.count_70; i++) {
        Target *target = sub_10A50(g_101D5E98.items_74[i]);
        if (target->f_c && sub_10B60(position, target->object))
            return 1;
    }
    return 0;
}

extern "C"
int sub_1EA880(void *position)
{
    unsigned i;
    for (i = 0; i < g_101D5E98.count_198; i++) {
        Target *target = sub_10A50(g_101D5E98.items_19c[i]);
        if (target->f_c && sub_10B60(position, target->object))
            return 1;
    }
    return 0;
}

extern "C"
Target *sub_1EA960(void *position)
{
    unsigned i;
    for (i = 0; i < g_101D5E98.count_29c; i++) {
        Target *target = sub_10A50(g_101D5E98.items_2a0[i]);
        if (target->f_c && sub_10B60(position, target->object))
            return target;
    }
    return 0;
}

extern "C"
int sub_1EAA40(void *position)
{
    unsigned i;
    for (i = 0; i < g_101D5E98.count_29c; i++) {
        Target *target = sub_10A50(g_101D5E98.items_2a0[i]);
        if (target->f_c && sub_10B60(position, target->object))
            return 1;
    }
    return 0;
}

extern "C"
int sub_1EAB20(void *position)
{
    unsigned i;
    for (i = 0; i < g_101D5E98.count_4a0; i++) {
        Target *target = sub_10A50(g_101D5E98.items_4a4[i]);
        if (target->f_c && sub_10B60(position, target->object))
            return 1;
    }
    return 0;
}

extern "C"
int sub_1EAC00(void *position)
{
    unsigned i;
    for (i = 0; i < g_101D5E98.count_5a4; i++) {
        Target *target = sub_10A50(g_101D5E98.items_5a8[i]);
        if (target->f_c && sub_10B60(position, target->object))
            return 1;
    }
    return 0;
}


static inline Box *box(int index)
{
    if (index >= 0 && index < g_10723AC4.count)
        return &g_10723AC8[index];
    return 0;
}

extern "C"
int sub_1EBD48(Vec *position)
{
    unsigned i;
    for (i = 0; i < g_101D5E98.count_91c; i++) {
        Box *b = box(sub_10A50(g_101D5E98.items_920[i])->f_10);
        if (b && !sub_10C30(*position, b, 0))
            return 1;
    }
    return 0;
}
