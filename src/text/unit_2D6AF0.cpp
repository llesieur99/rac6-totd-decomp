/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_2D6AF0`
 * Address  : 0x002D6AF0
 * Extent   : 0x002D6AF0 .. 0x002D6B5C (108 bytes, 27 instructions)
 * Callee   : `sub_4930C0`, at 0x004930C0 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x0089F2E8, 0x0089F2EC, 0x0089F2F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_2D6AF0.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_2D6AF0_s0;

struct sub_2D6AF0_s1;

struct sub_2D6AF0_s2;

struct sub_2D6AF0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};

struct sub_2D6AF0_s1 {
    char pad_0[0x54];
    struct sub_2D6AF0_s0 *f_54;
};

struct sub_2D6AF0_s2 {
    char pad_0[0x14];
    struct sub_2D6AF0_s1 *f_14;
};

extern "C" int sub_4930C0(unsigned int, int, int);

extern "C" void sub_494348(void *, void *, float, float, float);

extern "C" void sub_2D6AF0(struct sub_2D6AF0_s2 *p0)
{
    int r0 = sub_4930C0((unsigned int)p0->f_14, 7, 0);
    struct sub_2D6AF0_s1 *v0 = p0->f_14;
    struct sub_2D6AF0_s0 *v1 = v0->f_54;
    sub_494348(v0, (void *)((r0 << 5) + v1->f_40), 0.0f, 1.0f, 0.05f);
}
