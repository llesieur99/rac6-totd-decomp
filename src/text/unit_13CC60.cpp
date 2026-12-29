/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_13CC60`: a leaf routine.
 * * `sub_13D898`: a routine of nine calls and 28 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_13CC60`
 * Address  : 0x0013CC60
 * Extent   : 0x0013CC60 .. 0x0013CC68 (8 bytes, 2 instructions)
 * Symbol   : `sub_13D898`
 * Address  : 0x0013D898 (disc)
 * Extent   : 0x0013D898 .. 0x0013DD40 (1192 bytes, 298 instructions)
 * Callee   : `sub_D0B58`, at 0x000D0B58 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_D11C8`, at 0x000D11C8 (disc)
 * Callee   : `sub_D0E68`, at 0x000D0E68 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008922D4, 0x008922E0, 0x008922E4, 0x008922E8, 0x008922FC,
 *            0x00892318 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_13CC60.cpp
 *
 * The source of `sub_13D898` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor_bounds.h"
#include "clip_break.h"

extern "C" unsigned int sub_13CC60(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

typedef struct {
    char pad[0x30];
    Vec pos;
    char pad40[0x90 - 0x40];
} Waypoint;

typedef struct {
    char pad0[0x570];
    Vec target_pos;
    char pad580[0x850 - 0x580];
    int point_index;
} OwnerExt;

typedef struct {
    char pad0[0x20];
    Vec pos;
    char pad30[0x44 - 0x30];
    Word clip;
    char pad48[0x50 - 0x48];
} MoverReq;

typedef struct {
    char pad0[0x10];
    Unit *unit;
    char pad14[0x20 - 0x14];
    MoverReq mover;
    Phase phase;
    char pad7c[4];
    unsigned char flag;
} Action;

extern Waypoint *g_10723AC0;

extern "C" void sub_D0B58(MoverReq *, Word, float, float, float);

extern "C" void sub_D11C8(MoverReq *);

extern "C" unsigned char sub_D0E68(MoverReq *);

extern "C" void sub_13D898(Action *a)
{
    Phase *ph = &a->phase;
    unsigned char fresh = ph->fresh;
    ph->fresh = 0;
    if (fresh) {
        OwnerExt *o = ((OwnerExt *)sub_13CC60((const char *)a));
        Vec goal;
        if (o->point_index == -1) {
            goal = o->target_pos;
        } else {
            goal = g_10723AC0[o->point_index].pos;
        }
        MoverReq *m = &a->mover;
        sub_D0B58(m, a->unit->f550, 0.0f, 1.0f, 0.1f);
        m->clip = pick_clip(a->unit, 4, a->unit->f5b4);
        m->pos = goal;
        sub_D11C8(m);
    } else {
        a->flag = 1;
        if (sub_D0E68(&a->mover)) {
            a->flag = 0;
            Body *body = (Body *)a->unit;
            aim(body, &body->f_580, 0);
            change(ph, 5);
        }
    }
}
