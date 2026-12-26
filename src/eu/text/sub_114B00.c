/*
 * Target   : EU (BCES00052)
 * Address  : 0x00114B00 (disc)
 * Extent   : 0x00114B00 .. 0x00114C98 (408 bytes, 102 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_12C60`, at 0x00012C60 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891730, 0x00891738, 0x0089173C, 0x00891740, 0x00891744 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"
typedef struct { char gap[88]; int (*id)(void *, int); } Table;
typedef struct { Table *table; } Body;
typedef struct { void *table; Entry *entry; char pad[8]; Body *body; float timer; unsigned char flag; } Action;
extern char g_10731DA0[];
extern unsigned char sub_14000(void *, float *, float);
extern unsigned char sub_12C60(Entry *);
extern unsigned char sub_11330(Entry *);
extern void sub_11230(Entry *, Clip *, float, float, float);
extern unsigned char sub_BEE18(Body *, int, int);
int sub_114B00(Action *a)
{
    if (!sub_14000(g_10731DA0, &a->timer, 1.f)) return 0;
    if (sub_12C60(a->entry) || (!a->flag && sub_11330(a->entry))) {
        if (a->flag) {
            sub_11230(a->entry, &a->entry->model->clips[20], 0.f, .5f, .05f);
            a->flag = 0;
        } else {
            sub_11230(a->entry, &a->entry->model->clips[20], 0.f, 1.f, .05f);
            a->flag = 1;
        }
    }
    if (sub_11330(a->entry)) {
        int id = a->body->table->id(a->body, 8);
        return sub_BEE18(a->body, id, 1);
    }
    return 0;
}
