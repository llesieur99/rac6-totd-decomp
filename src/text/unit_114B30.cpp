/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_114B30`: a routine of eight calls and six branches.
 * * `sub_114CC8`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_114B30`
 * Address  : 0x00114B30 (disc)
 * Extent   : 0x00114B30 .. 0x00114CC8 (408 bytes, 102 instructions)
 * Symbol   : `sub_114CC8`
 * Address  : 0x00114CC8 (disc)
 * Extent   : 0x00114CC8 .. 0x00114CEC (36 bytes, 9 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_12C60`, at 0x00012C60 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891730, 0x00891738, 0x0089173C, 0x00891740,
 *            0x00891744 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_114B30.cpp
 *
 * The source of `sub_114B30` and `sub_114CC8` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor.h"

typedef struct { char gap[88]; int (*id)(void *, int); } Table;

typedef struct { Table *table; } Body;

typedef struct { void *table; Entry *entry; char pad[8]; Body *body; float timer; unsigned char flag; } Action;

extern char g_10731DA0[];

extern "C" unsigned char sub_14000(void *, float *, float);

extern "C" unsigned char sub_12C60(Entry *);

extern "C" unsigned char sub_11330(Entry *);

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" unsigned char sub_BEE48(Body *, int, int);

extern "C" int sub_114B30(Action *a)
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
        return sub_BEE48(a->body, id, 1);
    }
    return 0;
}

extern "C" unsigned char sub_114CC8(void *a)
{
    return sub_114B30((Action *)a);
}
