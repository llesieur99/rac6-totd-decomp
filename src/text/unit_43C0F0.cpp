/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_43C0F0`
 * Address  : 0x0043C0F0
 * Extent   : 0x0043C0F0 .. 0x0043C130 (64 bytes, 16 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A53CC, 0x008A53D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_43C0F0.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_43C0F0_s0;

struct sub_43C0F0_s1;

struct sub_43C0F0_s2;

struct sub_43C0F0_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};

struct sub_43C0F0_s1 {
    char pad_0[0xb4];
    float f_b4;
};

struct sub_43C0F0_s2 {
    char pad_0[0x80];
    float f_80;
    char pad_84[0x8];
    unsigned char f_8c;
};

extern struct sub_43C0F0_s1 g_10731D00[];

extern "C" void sub_43C0F0(struct sub_43C0F0_s2 *p0)
{
    struct sub_43C0F0_s0 *q0 = (struct sub_43C0F0_s0 *)((char *)p0 + 0x74);
    unsigned int v0 = q0->f_0;
    if (v0 == 1) {
        p0->f_8c = 2;
        p0->f_80 = 1.0f;
        q0->f_8 = v0;
        q0->f_0 = 0;
        float v1 = g_10731D00->f_b4;
        q0->f_4 = v1;
    }
}
