/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_1724A0`: a leaf routine.
 * * `sub_172650`: a routine of four calls and one branch.
 * * `sub_172760`: a routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1724A0`
 * Address  : 0x001724A0
 * Extent   : 0x001724A0 .. 0x001724A8 (8 bytes, 2 instructions)
 * Symbol   : `sub_172650`
 * Address  : 0x00172650
 * Extent   : 0x00172650 .. 0x001726E0 (144 bytes, 36 instructions)
 * Symbol   : `sub_172760`
 * Address  : 0x00172760 (disc)
 * Extent   : 0x00172760 .. 0x0017285C (252 bytes, 63 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_1CD5F8`, at 0x001CD5F8 (disc)
 * Callee   : `sub_C85B0`, at 0x000C85B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892E84 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_1724A0.cpp
 *
 * The source of `sub_172760` is by cadelass, who wrote it from the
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
#include "actor.h"

struct sub_172650_s0;

struct sub_172650_s1;

struct sub_172650_s2;

extern "C" unsigned int sub_1724A0(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

struct sub_172650_s0 {
    char pad_0[0x58];
    char *f_58;
};

struct sub_172650_s1 {
    struct sub_172650_s0 *f_0;
};

struct sub_172650_s2 {
    char pad_0[0x10];
    struct sub_172650_s1 *f_10;
};

extern "C" unsigned char sub_BEE48(unsigned int, int, int);

extern "C" unsigned char sub_1CD5F8(unsigned int);

extern "C" int sub_172650(struct sub_172650_s2 *p0)
{
    unsigned int r0 = sub_1724A0((char *)p0);
    unsigned char r1 = sub_1CD5F8(r0);
    if (r1 != 0) {
        struct sub_172650_s1 *v0 = p0->f_10;
        struct sub_172650_s0 *v1 = v0->f_0;
        char *v2 = v1->f_58;
        int r2 = ((int (*)(void *, int))v2)(v0, 0xC);
        unsigned char r3 = sub_BEE48((unsigned int)p0->f_10, (int)r2, 1);
        return (unsigned char)r3;
    } else {
        return 0;
    }
}

typedef struct { char pad[16]; Body *body; Phase phase; } Action;

typedef struct { char pad[2144]; char mover[1]; } Owner;

extern "C" void sub_C85B0(char *, int);

extern "C" void sub_172760(Action *a)
{
    Body *b;
    sub_C85B0(((Owner *)sub_1724A0((const char *)a))->mover,0);
    b = a->body;
    aim(b,&b->f_598,1);
    change(&a->phase,0);
}
