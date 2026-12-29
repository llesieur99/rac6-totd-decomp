/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_309CD8`
 * Address  : 0x00309CD8
 * Extent   : 0x00309CD8 .. 0x00309D60 (136 bytes, 34 instructions)
 * Callee   : `sub_309A78`, at 0x00309A78 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A03D0, 0x008A03D4, 0x008A03D8, 0x008A03DC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_309CD8.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_309CD8_s0;

struct sub_309CD8_s1;

struct sub_309CD8_s0 {
    unsigned int f_0;
};

struct sub_309CD8_s1 {
    char pad_0[0x64];
    float f_64;
    float f_68;
};

extern struct sub_309CD8_s0 g_106755B0[];

extern "C" void sub_309A78(void *);

extern "C" void sub_309CD8(struct sub_309CD8_s1 *p0)
{
    sub_309A78(p0);
    unsigned int v0 = g_106755B0->f_0;
    g_106755B0->f_0 = ((((v0 * 0x343fd) + 0x270000) + -0x613d) >> 1);
    p0->f_68 = 1.0f;
    p0->f_64 = ((((float)((((v0 * 0x343fd) + 0x270000) + -0x613d) >> 8) * 5.9604645e-08f) * 4.0f) + 4.0f);
}
