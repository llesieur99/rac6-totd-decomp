/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * tolua setter for the `ConfusionGas` field (`WeaponConfig`, offset 0x8368,
 * size 0x6D4).
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_8EC58`
 * Address  : 0x0008EC58 (disc)
 * Extent   : 0x0008EC58 .. 0x0008ED38 (224 bytes, 56 instructions)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `memcpy`, at 0x00012BB0 (disc)
 * Callee   : `sub_13380`, at 0x00013380 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B2E0, 0x0088FAF8, 0x0088FBC4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_8EC58.cpp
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

struct WeaponConfig {
    char raw[0x6D4];
};

struct WeaponsConfig {
    char pad_0[0x8368];
    struct WeaponConfig ConfusionGas;
};

extern "C" void sub_11280(int, char *, char *);
extern "C" void *sub_11F20(int, int, int);
extern "C" int sub_13380(int, int, char *, int, char *);

extern "C" int sub_8EC58(int p0)
{
    unsigned int l0;
    struct WeaponsConfig *r0 = (struct WeaponsConfig *)sub_11F20(p0, 1, 0);
    if (r0 == 0) {
        sub_11280(p0, "invalid 'self' in accessing variable 'ConfusionGas'", 0);
    }
    int r1 = sub_13380(p0, 2, "WeaponConfig", 0, (char *)&l0);
    if (r1 == 0) {
        sub_11280(p0, "#vinvalid type in variable assignment.", (char *)&l0);
    }
    struct WeaponConfig *r3 = (struct WeaponConfig *)sub_11F20(p0, 2, 0);
    r0->ConfusionGas = *r3;
    return 0;
}
