/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_1E8548`: a leaf routine.
 * * `sub_1E8E60`: a routine of four calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1E8548`
 * Address  : 0x001E8548
 * Extent   : 0x001E8548 .. 0x001E8574 (44 bytes, 11 instructions)
 * Symbol   : `sub_1E8E60`
 * Address  : 0x001E8E60
 * Extent   : 0x001E8E60 .. 0x001E8F40 (224 bytes, 56 instructions)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_1E1FE8`, at 0x001E1FE8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_1E8548.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Source {
    char pad_0[0x64];
    unsigned int f_64;
};

struct Trail {
    char pad_0[0x60];
    unsigned int f_60;
    char pad_64[0x10];
    float f_74;
    char pad_78[0xC];
    float f_84;
    char pad_88[0xA];
    unsigned char flags;
};

extern "C" void sub_1E8548(Trail *trail, Source *source, float a, float b)
{
    if (source) {
        trail->f_60 = source->f_64;
        trail->f_74 = a;
        trail->f_84 = b;
        trail->flags &= ~2;
    }
}

struct Part {
    char pad_0[0x210];
    bool enabled;
};

struct Weapon {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual Part *part(int);
};

struct Actor {
    char pad_0[0x1FC0];
    Trail trail;
};

struct Owner {
    char pad_0[0x40];
    Actor *actor;
};

extern "C" bool sub_13C10(Actor *, int);
extern "C" Weapon *sub_1E1FE8();

extern "C" void sub_1E8E60(Owner *owner, Source *source, float a, float b)
{
    if (owner->actor && sub_13C10(owner->actor, 529)) {
        Trail *trail = &owner->actor->trail;
        if (trail) {
            sub_1E8548(trail, source, a, b);
            Weapon *weapon = sub_1E1FE8();
            if (weapon)
                weapon->part(111)->enabled = true;
        }
    }
}
