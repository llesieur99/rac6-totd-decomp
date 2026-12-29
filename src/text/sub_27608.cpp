/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_27608`
 * Address  : 0x00027608 (disc)
 * Extent   : 0x00027608 .. 0x000276A8 (160 bytes, 40 instructions)
 * Callee   : `sub_13B90`, at 0x00013B90 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888624 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_27608.cpp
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

struct sub_27608_obj {
    char pad_0[0x18];
    unsigned int f_18;
};

struct sub_27608_entry {
    char pad_0[0x10];
    unsigned char f_10;
    unsigned char f_11;
    char pad_12[2];
};

extern struct sub_27608_entry g_101EFB20[];
extern "C" struct sub_27608_obj *sub_13B90(int);

extern "C" int sub_27608(int p0)
{
    struct sub_27608_obj *o = sub_13B90(p0);
    struct sub_27608_entry *e = &g_101EFB20[p0];
    bool c = (e->f_10 != 0 || (o->f_18 & 2) != 0) && (o->f_18 & 1) == 0;
    if (c)
        return e->f_11 + 1;
    return 0;
}
