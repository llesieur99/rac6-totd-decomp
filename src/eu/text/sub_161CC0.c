/*
 * Target   : EU (BCES00052)
 * Address  : 0x00161CC0 (disc)
 * Extent   : 0x00161CC0 .. 0x00161F60 (672 bytes, 168 instructions)
 * Callee   : `sub_133E0`, at 0x000133E0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_1617F0`, at 0x001617F0 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892AF0, 0x00892AFC, 0x00892B00, 0x00892B04, 0x00892B08, 0x00892B0C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct {
    char pad[16];
    Unit *unit;
    Phase phase;
    float timer;
    Word handle;
} Action;
typedef struct {
    Entry *entry;
    char pad4[96];
    int f_64;
    char pad68[16];
    short f_78;
    char pad7a[4];
    unsigned char f_7e;
    char pad7f;
} __attribute__((aligned(16))) Request;
typedef struct { char pad[0x54]; float x, y; } Look;

extern char g_10731DA0[];
extern void sub_133E0(Action *);
extern unsigned char sub_14000(void *, float *, float);
extern void sub_1617F0(Action *) __attribute__((visibility("hidden")));
extern void sub_103E0(void *, _Bool);
extern void sub_137E0(Request *, int);
extern void sub_11070(Word *, Request *);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

void sub_161CC0(Action *a)
{
    sub_133E0(a);
    Entry *e = lookup(a->unit->ref);
    Look *look = (Look *)((char *)a->unit + 0x228);
    Phase *p = &a->phase;
    look->y = look->x = 0.0f;
    switch (p->index) {
    case 0:
        if (entered(p))
            a->timer = *(float *)((char *)a->unit + 0x5c0) - 1.0f;
        sub_14000(g_10731DA0, &a->timer, 1.0f);
        if (e && a->timer <= 0.0f)
            change(p, 1);
        break;
    case 1:
        if (entered(p)) {
            Request req;
            Word result;
            sub_137E0(&req, 56);
            req.f_7e = 1;
            req.f_78 = 1;
            req.entry = a->unit->entry;
            req.f_64 = 1;
            sub_11070(&result, &req);
            a->handle = result;
            a->timer = 1.0f;
        }
        sub_1617F0(a);
        sub_14000(g_10731DA0, &a->timer, 1.0f);
        if (!e || a->timer <= 0.0f) {
            sub_103E0(&a->handle, 0);
            change(p, 0);
        }
        break;
    }
}
