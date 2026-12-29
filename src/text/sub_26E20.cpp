/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_26E20`
 * Address  : 0x00026E20 (disc)
 * Extent   : 0x00026E20 .. 0x00026F10 (240 bytes, 60 instructions)
 * Callee   : `sub_13B90`, at 0x00013B90 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888624 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_26E20.cpp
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

struct sub_26E20_obj {
    char pad_0[0x18];
    unsigned int f_18;
};

struct sub_26E20_s0 {
    char pad_0[0x284];
    int f_284[32];
    char pad_304[0x8734 - 0x304];
    int f_8734;
};

extern struct sub_26E20_s0 g_101EFB20;
extern "C" struct sub_26E20_obj *sub_13B90(int);

static inline int min_i(int a, int b)
{
    int d = b - a;
    return a + (d & (d >> 31));
}

extern "C" void sub_26E20(int p0, int p1)
{
    g_101EFB20.f_8734 = min_i(g_101EFB20.f_8734 + 1, 5);
    if ((unsigned int)p0 <= 31u) {
        if ((unsigned int)p1 > 31u)
            p1 = -1;
        if (p1 == -1) {
            g_101EFB20.f_284[p0] = -1;
        } else {
            struct sub_26E20_obj *o = sub_13B90(p1);
            if (o != 0 && (o->f_18 & 0x1040) == 0) {
                g_101EFB20.f_284[p0] = p1;
            }
        }
    }
}
