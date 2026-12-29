/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_C85B0`: a routine of one call and four branches.
 * * `sub_C8690`: a routine of two calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C85B0`
 * Address  : 0x000C85B0
 * Extent   : 0x000C85B0 .. 0x000C8690 (224 bytes, 56 instructions)
 * Symbol   : `sub_C8690`
 * Address  : 0x000C8690
 * Extent   : 0x000C8690 .. 0x000C87C8 (312 bytes, 78 instructions)
 * Callee   : `sub_13F10`, at 0x00013F10 (disc)
 * Callee   : `sub_12170`, at 0x00012170 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089032C, 0x00890344, 0x00890348, 0x0089034C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_C85B0.cpp
 *
 * The source of `sub_C85B0` and `sub_C8690` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "mover.h"

extern "C" float sub_13F10(Path *, Vec *, u8, int);

extern "C" void sub_C85B0(Mover *p, int start)
{
    Path *path = path_at(p->path);
    if (path && start) {
        p->along = sub_13F10(path, &p->pos, p->way, 0);
        p->mode.set(p->way > 0 ? 1 : 2);
    } else {
        p->mode.set(0);
    }
}

struct Owner { char pad_0[72]; Handle handle; };

static inline Vec zero() { Vec v; v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; v.w = 0.0f; return v; }

extern "C" void sub_C8690(Mover *p, Leader *leader, Owner *owner, int f_8c)
{
    p->leader = leader;
    if (owner)
        p->owner = owner->handle;
    p->f_8c = f_8c;
    p->from = zero();
    Path *path = path_at(p->path);
    if (path)
        p->pos = sub_12170(path, 0.0f);
    sub_C85B0(p, 1);
    p->f_20 = 0;
    p->speed = zero();
    p->sound = -1;
    p->active = false;
}
