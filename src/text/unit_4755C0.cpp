/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_4755C0`
 * Address  : 0x004755C0
 * Extent   : 0x004755C0 .. 0x00475634 (116 bytes, 29 instructions)
 * Callee   : `sub_46A420`, at 0x0046A420 (disc)
 * Callee   : `sub_46C158`, at 0x0046C158 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A6268, 0x008A626C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_4755C0.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_4755C0_s0;

struct sub_4755C0_s0 {
    char pad_0[0xd8];
    float f_d8;
};

extern "C" unsigned char sub_46A420(void *, float);

extern "C" void sub_46C158(void *, void *);

extern "C" void sub_4755C0(struct sub_4755C0_s0 *p0, int p1)
{
    unsigned char r0 = sub_46A420(p0, 0.0f);
    if (r0 != 0) {
        p0->f_d8 = 0.05f;
    }
    sub_46C158(p0, (void *)p1);
}
