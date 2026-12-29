/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and 12 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x00014A48
 * Extent   : 0x00014A48 .. 0x00014BF0 (424 bytes, 106 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00887F98 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_14A48.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "clip_pick.h"

/* The index of a clip of this kind with variant 0: the first one or, when
 * there is more than one, a random one of them; -1 when there is none. */
Word sub_14A48(Unit *u, int kind)
{
    Word first = -1, count = 0, i;
    for (i = 0; i < u->entry->model->count; ++i) {
        const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
        if (info->kind == kind && info->variant == 0) {
            ++count;
            if (first == -1)
                first = i;
        }
    }
    if (count > 1) {
        g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
        Word choice = g_106755B0 % count;
        for (i = 0; i < u->entry->model->count; ++i) {
            const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
            if (info->kind == kind && info->variant == 0) {
                if (choice-- == 0) {
                    first = i;
                    break;
                }
            }
        }
    }
    return first;
}
