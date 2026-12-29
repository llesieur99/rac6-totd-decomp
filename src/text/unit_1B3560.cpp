/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_1B3560`: a routine of four calls.
 * * `sub_1B3620`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1B3560`
 * Address  : 0x001B3560
 * Extent   : 0x001B3560 .. 0x001B3620 (192 bytes, 48 instructions)
 * Symbol   : `sub_1B3620`
 * Address  : 0x001B3620
 * Extent   : 0x001B3620 .. 0x001B3654 (52 bytes, 13 instructions)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_C1158`, at 0x000C1158 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_1B3560.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Moby;

struct Effect {
    Moby *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x16];
    bool f_7e;
    char pad_7f;
} __attribute__((aligned(16)));

struct EffectKey {
    unsigned int value;
    ~EffectKey() {}
};

struct Unit {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x7F8];
    unsigned int f_810, f_814;
};

extern "C" EffectKey sub_11070(Effect *);
extern "C" void sub_137E0(Effect *, int);

extern "C" void sub_1B3560(Unit *unit)
{
    Effect a, b;
    sub_137E0(&a, 1);
    a.f_7e = true;
    a.moby = unit->moby;
    a.f_64 = 1;
    unit->f_810 = sub_11070(&a).value;
    sub_137E0(&b, 46);
    b.f_7e = true;
    b.moby = unit->moby;
    b.f_64 = 1;
    unit->f_814 = sub_11070(&b).value;
}

extern "C" void sub_C1158(Unit *);

extern "C" void sub_1B3620(Unit *unit)
{
    sub_C1158(unit);
    sub_1B3560(unit);
}
