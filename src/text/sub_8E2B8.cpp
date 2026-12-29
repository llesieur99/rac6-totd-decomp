/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The setter of the variable `RoboWings` (`WeaponConfig`),
 * the 0x6D4-byte record at 0xCE84 of the object.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_8E2B8`
 * Address  : 0x0008E2B8 (disc)
 * Extent   : 0x0008E2B8 .. 0x0008E398 (224 bytes, 56 instructions)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `memcpy`, at 0x00012BB0 (disc)
 * Callee   : `sub_13380`, at 0x00013380 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B2E0, 0x0088FAF8, 0x0088FB98 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_8E2B8.cpp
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

struct lua_check {
    int a[3];
};

struct WeaponConfig {
    unsigned int w[437];
};

struct sub_8E2B8_s0 {
    char pad_0[0xCE84];
    struct WeaponConfig f_ce84;
};

extern "C" void sub_11280(int, const char *, struct lua_check *);
extern "C" void *sub_11F20(int, int, int);
extern "C" int sub_13380(int, int, const char *, int, struct lua_check *);

extern "C" int sub_8E2B8(int state)
{
    struct lua_check err;
    struct sub_8E2B8_s0 *self = (struct sub_8E2B8_s0 *)sub_11F20(state, 1, 0);
    if (self == 0) {
        sub_11280(state,
                  "invalid 'self' in accessing variable 'RoboWings'",
                  0);
    }
    if (!sub_13380(state, 2, "WeaponConfig", 0, &err)) {
        sub_11280(state, "#vinvalid type in variable assignment.", &err);
    }
    struct WeaponConfig *val = (struct WeaponConfig *)sub_11F20(state, 2, 0);
    self->f_ce84 = *val;
    return 0;
}
