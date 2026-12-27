/*
 * Target   : EU (BCES00052)
 * Address  : 0x00069E18 (disc)
 * Extent   : 0x00069E18 .. 0x00069EF8 (224 bytes, 56 instructions)
 * Callee   : `sub_698F8`, at 0x000698F8 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AA90, 0x0088AA94 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "listener_groups.h"
extern const Handle g_10027BF0, g_10027BD0;
extern int sub_698F8(Manager *, Group *) LOCAL;

void sub_69E18(Manager *self, Group *group)
{
    int index = sub_698F8(self, group);
    if (index != -1) {
        self->index[(group->handle & g_10027BF0) >> g_10027BD0] = -1;
        if (index < --self->count) {
            Group *last = self->items[self->count];
            self->items[index] = last;
            self->index[(last->handle & g_10027BF0) >> g_10027BD0] = index;
        }
    }
}
