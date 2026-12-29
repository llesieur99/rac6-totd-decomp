/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The setter of the variable `SpaceCombat` (`SpaceCombatConfig`),
 * the 0x7A8-byte record at 0x10FD4 of the object.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_8D598`
 * Address  : 0x0008D598 (disc)
 * Extent   : 0x0008D598 .. 0x0008D678 (224 bytes, 56 instructions)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `memcpy`, at 0x00012BB0 (disc)
 * Callee   : `sub_13380`, at 0x00013380 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B2B8, 0x0088FAF8, 0x0088FB5C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_8D598.cpp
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

struct SpaceCombatConfig {
    unsigned int w[490];
};

struct sub_8D598_s0 {
    char pad_0[0x10FD4];
    struct SpaceCombatConfig f_10fd4;
};

extern "C" void sub_11280(int, const char *, struct lua_check *);
extern "C" void *sub_11F20(int, int, int);
extern "C" int sub_13380(int, int, const char *, int, struct lua_check *);

extern "C" int sub_8D598(int state)
{
    struct lua_check err;
    struct sub_8D598_s0 *self = (struct sub_8D598_s0 *)sub_11F20(state, 1, 0);
    if (self == 0) {
        sub_11280(state,
                  "invalid 'self' in accessing variable 'SpaceCombat'",
                  0);
    }
    if (!sub_13380(state, 2, "SpaceCombatConfig", 0, &err)) {
        sub_11280(state, "#vinvalid type in variable assignment.", &err);
    }
    struct SpaceCombatConfig *val = (struct SpaceCombatConfig *)sub_11F20(state, 2, 0);
    self->f_10fd4 = *val;
    return 0;
}
