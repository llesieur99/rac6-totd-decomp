/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_E0B50`: a routine of two calls and five branches.
 * * `sub_E1060`: a routine of three calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_E0B50`
 * Address  : 0x000E0B50
 * Extent   : 0x000E0B50 .. 0x000E0C40 (240 bytes, 60 instructions)
 * Symbol   : `sub_E1060`
 * Address  : 0x000E1060 (disc)
 * Extent   : 0x000E1060 .. 0x000E10CC (108 bytes, 27 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_D1A78`, at 0x000D1A78 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890958 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_E0B50.cpp
 *
 * The source of `sub_E1060` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file.  The names, the
 * types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "vec4.h"

struct sub_E0B50_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_E0B50_table {
    struct sub_E0B50_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

extern char g_10027BC0[];

extern char g_10027BE0[];

extern struct sub_E0B50_table g_1064FC80[];

extern "C" char *sub_12960(void *, int);

extern "C" unsigned char sub_13C10(void *, int);

static inline char *sub_E0B50_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_E0B50_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_E0B50(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x10);
    char *q0 = v0 + 0x8;
    char *r0 = sub_12960(q0, 0x6A);
    if (r0 != 0) {
        if (sub_E0B50_find(((*(const unsigned long long *)(r0 + 0x10)
                & *(const unsigned long long *)g_10027BE0)
                        >> *(const unsigned long long *)g_10027BC0)) != 0) {
            if (*(const unsigned int *)((sub_E0B50_find(((*(const unsigned
                long long *)(r0 + 0x10) & *(const unsigned long long
                *)g_10027BE0) >> *(const unsigned long long *)g_10027BC0))) +
                0x40) != 0) {
                unsigned char r1 = sub_13C10((void *)(*(const unsigned int *)((
                    sub_E0B50_find(((*(const unsigned long long *)(r0 + 0x10)
                    & *(const unsigned long long *)g_10027BE0) >> *(const
                    unsigned long long *)g_10027BC0))) + 0x40)), 0xB9);
                if (r1 != 0) {
                    *(unsigned char *)(p0 + 0x9C) = 1;
                }
            }
        }
    }
}

typedef struct { char pad[0x258]; unsigned long long handle; } Unit;

typedef struct { char pad[48]; Vec4 position; } Object;

typedef struct { char pad[16]; Unit *unit; char pad14[12]; Object object; } Action;

extern "C" Vec4 sub_13310(unsigned long long *);

extern "C" void sub_D1A78(Object *);

extern "C" void sub_E1060(Action *a)
{
    Vec4 v;
    Object *o;
    sub_E0B50((char *)a);
    v = sub_13310(&a->unit->handle);
    o = &a->object;
    o->position = v;
    sub_D1A78(o);
}
