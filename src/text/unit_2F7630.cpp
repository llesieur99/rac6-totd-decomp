/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_2F7630`: a leaf routine and one branch.
 * * `sub_2F7698`: a leaf routine.
 * * `sub_2F76A8`: a leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_2F7630`
 * Address  : 0x002F7630
 * Extent   : 0x002F7630 .. 0x002F7698 (104 bytes, 26 instructions)
 * Symbol   : `sub_2F7698`
 * Address  : 0x002F7698
 * Extent   : 0x002F7698 .. 0x002F76A8 (16 bytes, 4 instructions)
 * Symbol   : `sub_2F76A8`
 * Address  : 0x002F76A8
 * Extent   : 0x002F76A8 .. 0x002F76B8 (16 bytes, 4 instructions)
 * Global   : `g_0084DF28`, at 0x0084DF28 (disc)
 * Global   : `g_00856950`, at 0x00856950 (disc)
 * Global   : `g_101E9338`, at 0x101E9338 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x0089FC54, 0x0089FC58, 0x0089FC5C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_2F7630.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_2F7630_s0;

struct sub_2F7630_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
};

extern char g_0084DF28[];

extern char g_00856950[];

extern struct sub_2F7630_s0 g_101E9338[];

extern "C" void sub_2F7630(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xffff) {
        g_101E9338->f_4 = -1;
        g_101E9338->f_8 = 0;
        g_101E9338->f_0 = (unsigned int)g_0084DF28;
    }
    if (p0 == 0 && p1 == 0xffff) {
        g_101E9338->f_0 = (unsigned int)g_00856950;
    }
}

extern "C" void sub_2F7698(void)
{
    sub_2F7630(0, (unsigned short)-1);
}

extern "C" void sub_2F76A8(void)
{
    sub_2F7630(1, (unsigned short)-1);
}
