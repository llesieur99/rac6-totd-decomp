/*
 * Target   : EU (BCES00052)
 * Address  : 0x00150758 (disc)
 * Extent   : 0x00150758 .. 0x00150AC0 (872 bytes, 218 instructions)
 * Callee   : `sub_150368`, at 0x00150368 (disc)
 * Callee   : `sub_D0B28`, at 0x000D0B28 (disc)
 * Callee   : `sub_1503F0`, at 0x001503F0 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_D1198`, at 0x000D1198 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892718, 0x0089271C, 0x00892720, 0x00892724, 0x00892728, 0x0089272C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_scan_direct.h"

typedef struct {
    char pad_0[0x18];
    unsigned long long handle;
} Source;

typedef struct {
    char pad_0[0x44];
    Word clip;
    float f_48;
    float f_4c;
} MoverReq;

typedef struct {
    char pad_0[0x10];
    Unit *unit;
    char pad_14[0x20 - 0x14];
    MoverReq mover;
    char pad_70[0x70 - 0x20 - sizeof(MoverReq)];
    unsigned long long handle;
} Action;

extern Source *sub_150368(Action *) __attribute__((visibility("hidden")));
extern void sub_1503F0(Action *) __attribute__((visibility("hidden")));
extern void sub_D0B28(MoverReq *, Word, float, float, float);
extern void sub_D1198(MoverReq *);

void sub_150758(Action *a)
{
    a->handle = sub_150368(a)->handle;
    MoverReq *m = &a->mover;
    sub_D0B28(m, a->unit->f550, 0.0f, 1.0f, 0.05f);
    sub_1503F0(a);
    Word index = pick_clip(a->unit, 2, a->unit->f5b4);
    m->clip = index;
    m->f_48 = 5.0f;
    m->f_4c = 0.1f;
    sub_D1198(m);
}
