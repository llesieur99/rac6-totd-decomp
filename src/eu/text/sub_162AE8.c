/*
 * Target   : EU (BCES00052)
 * Address  : 0x00162AE8 (disc)
 * Extent   : 0x00162AE8 .. 0x00162C18 (304 bytes, 76 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_C9960`, at 0x000C9960 (disc)
 * Callee   : `sub_CB518`, at 0x000CB518 (disc)
 * Callee   : `sub_C28D0`, at 0x000C28D0 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892B44, 0x00892B48, 0x00892B4C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct { char pad[16]; HandleRef ref; } Msg;
typedef struct {
    char pad[16];
    char *unit;
    char pad14[0x28];
    Word flags;
} Action;

extern Msg *sub_12960(char *, int);
extern unsigned char sub_13C10(void *, int);
extern void *sub_C9960(void *);
extern int sub_CB518(void *);
extern void sub_C28D0(int);

void sub_162AE8(Action *a)
{
    Msg *m = sub_12960(a->unit + 8, 106);
    if (m != 0) {
        Entry *e = lookup(m->ref);
        _Bool match = e && e->unit && sub_13C10(e->unit, 185);
        if (match) {
            a->flags |= 1;
            void *list = a->unit + 0x540;
            if (list) {
                void *h = sub_C9960(list);
                if (h)
                    sub_C28D0(sub_CB518(h));
            }
        }
    }
}
