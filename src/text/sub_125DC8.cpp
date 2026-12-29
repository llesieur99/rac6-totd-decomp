/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_125DC8`
 * Address  : 0x00125DC8 (disc)
 * Extent   : 0x00125DC8 .. 0x00125E48 (128 bytes, 32 instructions)
 * Callee   : `sub_12060`, at 0x00012060 (disc)
 * Callee   : `sub_19CF48`, at 0x0019CF48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891C80, 0x00891C84 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_125DC8.cpp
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

struct sub_125DC8_s0 {
    char pad_0[16];
    void *f_10;
    char pad_14[4];
    float f_18;
};

extern "C" void sub_12060(unsigned long long);
extern "C" void sub_19CF48(unsigned long long);

extern "C" void sub_125DC8(struct sub_125DC8_s0 *self)
{
    sub_12060((unsigned int)self);
    if (self->f_18 <= 0.0f) {
        if (self->f_10)
            sub_19CF48((unsigned int)self->f_10);
        self->f_18 = 0.6f;
    }
}
