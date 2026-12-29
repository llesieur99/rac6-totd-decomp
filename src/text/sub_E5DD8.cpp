/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_E5DD8`
 * Address  : 0x000E5DD8 (disc)
 * Extent   : 0x000E5DD8 .. 0x000E5EA8 (208 bytes, 52 instructions)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890A3C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_E5DD8.cpp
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

struct sub_E5DD8_s0 {
    char pad_0[0x58];
    int (*f_58)(void *, int);
};
struct sub_E5DD8_s1 {
    struct sub_E5DD8_s0 *f_0;
};
struct sub_E5DD8_s2 {
    char pad_0[0x10];
    struct sub_E5DD8_s1 *f_10;
    char pad_14[0x44];
    float f_58;
};

extern "C" unsigned char sub_13C10(void *, int);
extern "C" unsigned char sub_BEE48(void *, int, int);

extern "C" int sub_E5DD8(struct sub_E5DD8_s2 *p0)
{
    if (p0->f_58 == 0.0f) {
        if (sub_13C10(p0->f_10, 234) != 0) {
            int id = p0->f_10->f_0->f_58(p0->f_10, 8);
            return sub_BEE48(p0->f_10, id, 1);
        } else {
            int id = p0->f_10->f_0->f_58(p0->f_10, 1);
            return sub_BEE48(p0->f_10, id, 1);
        }
    }
    return 0;
}
