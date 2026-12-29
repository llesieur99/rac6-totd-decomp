/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_273D0`
 * Address  : 0x000273D0 (disc)
 * Extent   : 0x000273D0 .. 0x00027460 (144 bytes, 36 instructions)
 * Callee   : `sub_110B0`, at 0x000110B0 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888624, 0x0088867C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_273D0.cpp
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

struct sub_273D0_elem {
    char pad_0[0xC];
    int f_c;
    char pad_10[0x24];
};

struct sub_273D0_s0 {
    char pad_0[0x11780];
    struct sub_273D0_elem arr[64];
};

struct sub_273D0_s1 {
    char pad_0[0x56D8];
    int f_56d8[64];
};

extern struct sub_273D0_s0 g_101B9EE8;
extern struct sub_273D0_s1 g_101EFB20;
extern "C" int sub_110B0(void);

extern "C" int sub_273D0(void)
{
    int id = sub_110B0();
    int v = g_101B9EE8.arr[id].f_c;
    if (v <= 0)
        v = -1;
    if (g_101EFB20.f_56d8[id] != 0)
        return -1;
    return v;
}
