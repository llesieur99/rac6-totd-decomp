/*
 * Target   : EU (BCES00052)
 * Address  : 0x0018E5A8 (disc)
 * Extent   : 0x0018E5A8 .. 0x0018E718 (368 bytes, 92 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_BF200`, at 0x000BF200 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_18E050`, at 0x0018E050 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893988, 0x008939F4, 0x008939F8, 0x008939FC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "actor.h"
typedef struct { char pad[48]; Handle handle; char gap[12]; float value; } Info;
extern void *sub_10550(void *);
extern int sub_113F0(void *);
extern unsigned char sub_11190(Handle *);
extern void sub_BF200(Unit *);
extern unsigned char sub_18E050(Unit *) __attribute__((visibility("hidden")));

void sub_18E5A8(Unit *u)
{
    if (sub_113F0(sub_10550((char *)u+84))==1427) {
        Handle *h=&u->handle;
        if (h && sub_11190(h)) {
            Entry *e=lookup(u->ref);
            if (e && e->unit) {
                Unit *other=e->unit;
                State *s=other->table->get(other,218);
                if (s) {
                    Info *i=(Info *)((char *)s+464);
                    if (*(Handle *)((char *)u->entry+72)==i->handle && i->value>0.f)
                        sub_18E050(u);
                }
            }
        }
    }
    sub_BF200(u);
}
