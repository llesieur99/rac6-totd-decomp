/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_BF018`
 * Address  : 0x000BF018
 * Extent   : 0x000BF018 .. 0x000BF178 (352 bytes, 88 instructions)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_115B0`, at 0x000115B0 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_13640`, at 0x00013640 (disc)
 * Callee   : `sub_13870`, at 0x00013870 (disc)
 * Callee   : `sub_13AE0`, at 0x00013AE0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890180 (disc)
 * Global   : `g_100292B4`, at 0x100292B4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_BF018.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Part {
    char pad[121];
    unsigned char flags;
};

struct Owner {
    char pad0[80];
    unsigned short id;
    char pad52[22];
    unsigned flags;
    char pad6C[20];
    struct Part *first;
    char pad84[4];
    struct Part *second;
    char pad8C[60];
    void *handle;
};

struct Object {
    char pad0[20];
    struct Owner *owner;
    char pad18[60];
    char f54[444];
    char f210[24];
    char f228[917];
    unsigned char f5BD;
};

extern unsigned g_100292B4;
extern "C" void sub_13640(void *, struct Owner *, void *);
extern "C" void sub_115B0(void *);
extern "C" void sub_103E0(void *, int);
extern "C" void sub_13870(void *, unsigned, int);
extern "C" void sub_116A0(struct Owner *, int);
extern "C" void sub_10350(struct Part *, struct Part *);
extern "C" void sub_13AE0(struct Object *);

extern "C" void sub_BF018(struct Object *p)
{
    sub_13640(p->f228, p->owner, (char *)p->owner + 48);
    sub_115B0(p->f54);
    sub_103E0(p->f210, 0);
    p->f5BD = 4;
    unsigned flags = p->owner->flags;
    if (p->owner->handle)
        sub_13870(p->owner->handle, g_100292B4, 0);
    sub_116A0(p->owner, 1);
    if (p->owner->id != 0xFFFF) {
        struct Part *a = p->owner->first;
        struct Part *b = p->owner->second;
        sub_10350(a, b);
        if (a)
            a->flags &= ~8;
        if (b)
            b->flags &= ~8;
    }
    if (flags & 2)
        sub_13AE0(p);
}
