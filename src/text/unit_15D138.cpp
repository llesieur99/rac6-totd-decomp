/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_15D138`: a leaf routine.
 * * `sub_15D3F0`: a routine of two calls.
 * * `sub_15D720`: a routine of two calls.
 * * `sub_15F550`: a routine of six calls and 28 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_15D138`
 * Address  : 0x0015D138 (disc)
 * Extent   : 0x0015D138 .. 0x0015D140 (8 bytes, 2 instructions)
 * Symbol   : `sub_15D3F0`
 * Address  : 0x0015D3F0 (disc)
 * Extent   : 0x0015D3F0 .. 0x0015D450 (96 bytes, 24 instructions)
 * Symbol   : `sub_15D720`
 * Address  : 0x0015D720 (disc)
 * Extent   : 0x0015D720 .. 0x0015D7A0 (128 bytes, 32 instructions)
 * Symbol   : `sub_15F550`
 * Address  : 0x0015F550 (disc)
 * Extent   : 0x0015F550 .. 0x0015F948 (1016 bytes, 254 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_1C0128`, at 0x001C0128 (disc)
 * Callee   : `sub_1C0518`, at 0x001C0518 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Global   : `g_10019840`, at 0x10019840 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892A08, 0x00892A0C, 0x00892A28, 0x00892A44,
 *            0x00892A50 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_15D138.cpp
 *
 * The source of `sub_15D720` and `sub_15F550` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "clip_pick.h"

struct Action {
    char pad_0[4];
    Entry *entry;
    char pad_8[8];
    Unit *unit;
    char pad_14[0x24];
    Phase phase;
    char pad_44[8];
    unsigned char step;
    char pad_4d[3];
    int part;
    char pad_54[0xC];
    char request[0x10];
    float inner, outer;
    float speed;
};

extern const float g_10019840[];

extern "C" {
void sub_11230(Entry *, Clip *, float, float, float);
float sub_12B60(Entry *);
void sub_1C0128(Unit *, int);
void sub_1C0518(Unit *, char *, unsigned int, float, float);
}

static inline bool entered(Phase *p)
{
    bool fresh = p->fresh;
    p->fresh = false;
    return fresh;
}

extern "C" Unit *sub_15D138(Action *a)
{
    return a->unit;
}

extern "C" void sub_15D3F0(Action *a, char *request, unsigned int part)
{
    sub_1C0518(sub_15D138(a), request, part, a->outer, a->inner);
}

extern "C" void sub_15D720(Action *a, int part, float speed)
{
    sub_1C0128(sub_15D138(a), 1);
    a->speed = speed;
    a->part = part;
    change(&a->phase, 3);
}

extern "C" void sub_15F550(Action *a)
{
    if (entered(&a->phase)) {
        float speed = a->speed;
        Unit *u = a->unit;
        Word i = pick_clip(u, 7, u->f5b4);
        if (i != -1)
            sub_11230(u->entry, &u->entry->model->clips[i], 0.0f, speed, 0.5f);
        a->step = 0;
    }
    float left = sub_12B60(a->entry);
    if (g_10019840[a->step] <= left) {
        switch (a->step) {
        case 0:
            a->step = 1;
            sub_15D3F0(a, a->request, 0);
            break;
        default:
            change(&a->phase, 0);
        }
    }
}
