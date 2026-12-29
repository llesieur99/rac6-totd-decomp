/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_64CA8`
 * Address  : 0x00064CA8 (disc)
 * Extent   : 0x00064CA8 .. 0x00064D78 (208 bytes, 52 instructions)
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_64CA8.cpp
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

typedef struct {
    char pad_0[0x48];
    void *f_48;
    void *f_4c;
} MobyInfo;

typedef struct {
    char pad_0[0x30];
    char pos[16];
    char pad_40[0x10];
    unsigned short f_50;
    char pad_52[2];
    MobyInfo *f_54;
    char pad_58[0x28];
    void *f_80;
    void *f_84;
    void *f_88;
    char pad_8c[0x0C];
    unsigned int f_98;
    char pad_9c[0x34];
    float f_d0;
} Entry;

typedef struct {
    char pad_0[0x14];
    Entry *moby;
    char pad_18[0x123];
    unsigned char f_13b;
} Actor;

extern "C" void sub_10770(void *, void *, void *);
extern "C" void sub_12980(void *, void *, void *, void *, Entry *, char *, float, unsigned int);

extern "C" void sub_64CA8(Actor *self)
{
    if (self->f_13b) {
        sub_10770(0, 0, self->moby->f_88);
    } else {
        Entry *m = self->moby;
        if (m->f_50 != 0xFFFF) {
            sub_10770(m->f_80, m->f_84, m->f_88);
            sub_12980(m->f_80, m->f_54->f_48, m->f_88, m->f_54->f_4c, m, m->pos, m->f_d0, m->f_98);
        }
    }
}
