/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_162A28`: a routine of one call and four branches.
 * * `sub_162B18`: a routine of five calls and seven branches.
 * * `sub_162CE8`: a routine of three calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_162A28`
 * Address  : 0x00162A28 (disc)
 * Extent   : 0x00162A28 .. 0x00162B18 (240 bytes, 60 instructions)
 * Symbol   : `sub_162B18`
 * Address  : 0x00162B18 (disc)
 * Extent   : 0x00162B18 .. 0x00162C48 (304 bytes, 76 instructions)
 * Symbol   : `sub_162CE8`
 * Address  : 0x00162CE8 (disc)
 * Extent   : 0x00162CE8 .. 0x00162E58 (368 bytes, 92 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_C9990`, at 0x000C9990 (disc)
 * Callee   : `sub_CB548`, at 0x000CB548 (disc)
 * Callee   : `sub_C2900`, at 0x000C2900 (disc)
 * Callee   : `sub_D20B0`, at 0x000D20B0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892B30, 0x00892B34, 0x00892B38, 0x00892B3C, 0x00892B44,
 *            0x00892B48, 0x00892B4C, 0x00892B50, 0x00892B54 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_162A28.cpp
 *
 * The source of `sub_162A28`, `sub_162B18` and `sub_162CE8` is by
 * cadelass, who wrote it from the European build, BCES00052 v01.00, and
 * matched it there.  Here it has the disc's addresses, and callers and
 * callees stand in one file.  The names, the types and the layouts are
 * inferences; a type or a global that two functions see differently is
 * written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor.h"

typedef struct {
    char gap[4]; Entry *node; char pad[12]; Phase phase;
    char data[24]; float duration; int count;
} Action;

extern "C" unsigned char sub_11330(Entry *);

extern "C" void sub_162A28(Action *a)
{
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        if (sub_11330(a->node))
            change(p, a->count ? 2 : 1);
        break;
    case 1:
        if (g_10731D00.now - p->start > a->duration)
            change(p, 2);
    }
}

typedef struct { char pad[16]; HandleRef ref; } Msg;

typedef struct {
    char pad[16];
    char *unit;
    char pad14[0x28];
    Word flags;
} Action_162B18;

extern "C" Msg *sub_12960(char *, int);

extern "C" unsigned char sub_13C10(void *, int);

extern "C" void *sub_C9990(void *);

extern "C" int sub_CB548(void *);

extern "C" void sub_C2900(int);

/* lookup() of actor.h, of a handle where it lies: the other form loads the
 * two words of its test in the other order. */
static inline Entry *lookup_at(const HandleRef &h)
{
    Word id = (g_10027BE0 & h.v) >> g_10027BC0;
    Word index = id & 0xffff;
    if (index <= g_1064FC80.last) {
        Entry *entry = &g_1064FC80.entries[index];
        Word v = entry->id;
        int different = (int)((v - id) | (id - v)) >> 31;
        return (Entry *)((Word)entry & ~different);
    }
    return 0;
}

extern "C" void sub_162B18(Action_162B18 *a)
{
    Msg *m = sub_12960(a->unit + 8, 106);
    if (m != 0) {
        Entry *e = lookup_at(m->ref);
        bool match = e && e->unit && sub_13C10(e->unit, 185);
        if (match) {
            a->flags |= 1;
            void *list = a->unit + 0x540;
            if (list) {
                void *h = sub_C9990(list);
                if (h)
                    sub_C2900(sub_CB548(h));
            }
        }
    }
}

typedef struct {
    char gap[16]; Unit *unit; Phase phase;
    int first; float low, high; char pad[8]; int second;
} Action_162CE8;

extern "C" void sub_D20B0(Word);

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

static inline int entered(Phase *p)
{
    int flag = p->fresh;
    p->fresh = 0;
    return flag;
}

static inline void play(Unit *u, int idx, float rate)
{
    if (idx != -1) {
        Entry *e = u->entry;
        sub_11230(e, &e->model->clips[idx], 0, rate, 0.1f);
    }
}

extern "C" void sub_162CE8(Action_162CE8 *a)
{
    sub_162A28((Action *)a);
    Phase *p = &a->phase;
    switch (p->index) {
    case 0:
        if (entered(p)) {
            float low = a->low, high = a->high;
            unsigned next = g_106755B0 * 214013u + 2531011u;
            g_106755B0 = next >> 1;
            play(a->unit, a->first, low + ((next >> 8)*0x1p-24f)*(high-low));
        }
        break;
    case 1:
        if (entered(p))
            play(a->unit, a->second, 1);
    }
    if (a->unit->f550)
        sub_D20B0(a->unit->f550);
    sub_162B18((Action_162B18 *)a);
}
