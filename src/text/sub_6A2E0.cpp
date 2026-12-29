/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Zeroes the two boxes of eight words of the record sub_10620 returns.
 * -frename-registers: without it 34 of 46 words differ (registers).
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_6A2E0`
 * Address  : 0x0006A2E0 (disc)
 * Extent   : 0x0006A2E0 .. 0x0006A398 (184 bytes, 46 instructions)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_6A2E0.cpp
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

struct Words {
    unsigned int w[8];
};

struct Record {
    char pad_00[0x14];
    struct Words f_14;
    struct Words f_34;
};

extern "C" struct Record *sub_10620(void *);

extern "C" void sub_6A2E0(void *p0)
{
    struct Record *r = sub_10620(p0);
    union {
        vector float v[2];
        struct Words w;
    } zero;
    zero.v[0] = zero.v[1] = (vector float){0.0f, 0.0f, 0.0f, 0.0f};
    r->f_14 = zero.w;
    r->f_34 = zero.w;
}
