/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_237458`
 * Address  : 0x00237458
 * Extent   : 0x00237458 .. 0x002374C0 (104 bytes, 26 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_237458.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_237458_a0 {
    char pad_0[0x1bf8];
    struct sub_237458_s0 *a[1];
};

struct sub_237458_s0;

struct sub_237458_s1;

struct sub_237458_s0 {
    char pad_0[0x864];
    unsigned char f_864;
};

struct sub_237458_s1 {
    char pad_0[0x1c38];
    unsigned int f_1c38;
};

extern "C" struct sub_237458_s0 *sub_237458(struct sub_237458_s1 *p0)
{
    unsigned int x5;
    for (x5 = 0; x5 < p0->f_1c38; x5++) {
        struct sub_237458_s0 *v0 = ((struct sub_237458_a0 *)p0)->a[x5];
        if ((unsigned int)(v0->f_864 + -0x6b) > 1) {
            return v0;
        }
    }
    return 0;
}
