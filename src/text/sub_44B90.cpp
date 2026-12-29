/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_44B90`
 * Address  : 0x00044B90 (disc)
 * Extent   : 0x00044B90 .. 0x00044C08 (120 bytes, 30 instructions)
 * Callee   : `sub_126F0`, at 0x000126F0 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A060 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_44B90.cpp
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

struct Obj {
    char pad_0[0x48C];
    int index;
    char pad_490[0x34];
    float f_4c4;
};

extern unsigned int g_10723AC4;
extern char *g_10723AC8;
extern "C" bool sub_126F0(void *, float);

extern "C" int sub_44B90(struct Obj *p)
{
    bool r = 0;
    int i = p->index;
    bool ok = i >= 0 && i < (int)g_10723AC4;
    if (ok) {
        char *e = g_10723AC8 + (i << 4);
        if (e)
            r = sub_126F0(e, p->f_4c4);
    }
    return r;
}
