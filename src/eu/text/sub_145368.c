/*
 * Target   : EU (BCES00052)
 * Address  : 0x00145368 (disc)
 * Extent   : 0x00145368 .. 0x001454D0 (360 bytes, 90 instructions)
 * Callee   : `sub_11650`, at 0x00011650 (disc)
 * Callee   : `sub_10740`, at 0x00010740 (disc)
 * Callee   : `sub_119A0`, at 0x000119A0 (disc)
 * Callee   : `sub_1448E0`, at 0x001448E0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008924D0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"
typedef struct {
    char pad[4]; Entry *entry; char gap[12]; Phase phase;
    int group; char gap24[24]; Word previous, unknown, result;
} Action;
extern void *sub_11650(int);
extern Word sub_10740(void *, int, Entry *, Vec *, int, int, int, int, int, int);
extern int sub_119A0(Entry *);
extern Word sub_1448E0(Action *) __attribute__((visibility("hidden")));
void sub_145368(Action *a, int *args)
{
    int group = args[4], id = args[5];
    a->group = group;
    a->result = sub_10740(sub_11650(2), id, a->entry, &a->entry->pos, 0, 0, 0, 0, 0, 255);
    if (sub_119A0(a->entry) == 1)
        a->previous = a->phase.index;
    else if (!a->previous)
        a->previous = sub_1448E0(a);
    change(&a->phase, 7);
}
