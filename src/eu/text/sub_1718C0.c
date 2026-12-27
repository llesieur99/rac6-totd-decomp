/*
 * Target   : EU (BCES00052)
 * Address  : 0x001718C0 (disc)
 * Extent   : 0x001718C0 .. 0x00171C40 (896 bytes, 224 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892E3C, 0x00892E40, 0x00892E44, 0x00892E48, 0x00892E68 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_171028`, at 0x00171028 (disc)
 * Callee   : `sub_1710D0`, at 0x001710D0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "clip_pick.h"

typedef struct {
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    Phase phase;
} Action;

extern void sub_11230(Entry *, Clip *, float, float, float);
extern void sub_1710D0(Action *) __attribute__((visibility("hidden")));
extern long long sub_171028(Action *) __attribute__((visibility("hidden")));

void sub_1718C0(Action *a)
{
    Phase *p = &a->phase;
    unsigned char fresh = p->fresh;
    p->fresh = 0;
    if (fresh) {
        Unit *u = a->unit;
        Word i = pick_clip(u, 1, u->f5b4);
        if (i != -1)
            sub_11230(u->entry, &u->entry->model->clips[i], 0.0f, 1.0f, 0.1f);
    }
    sub_1710D0(a);
    if (sub_171028(a))
        change(p, 1);
}
