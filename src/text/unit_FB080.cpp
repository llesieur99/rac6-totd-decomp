/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_FB080`: a routine of two calls and two branches.
 * * `sub_FB138`: a routine of two calls and two branches.
 * * `sub_FB278`: a routine of eight calls and eight branches.
 * * `sub_FB3C8`: a routine of three calls and two branches.
 * * `sub_FB480`: a routine of four calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_FB080`
 * Address  : 0x000FB080
 * Extent   : 0x000FB080 .. 0x000FB138 (184 bytes, 46 instructions)
 * Symbol   : `sub_FB138`
 * Address  : 0x000FB138
 * Extent   : 0x000FB138 .. 0x000FB1F0 (184 bytes, 46 instructions)
 * Symbol   : `sub_FB278`
 * Address  : 0x000FB278 (disc)
 * Extent   : 0x000FB278 .. 0x000FB3C8 (336 bytes, 84 instructions)
 * Symbol   : `sub_FB3C8`
 * Address  : 0x000FB3C8
 * Extent   : 0x000FB3C8 .. 0x000FB480 (184 bytes, 46 instructions)
 * Symbol   : `sub_FB480`
 * Address  : 0x000FB480 (disc)
 * Extent   : 0x000FB480 .. 0x000FB518 (152 bytes, 38 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_CA748`, at 0x000CA748 (disc)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_10AA0`, at 0x00010AA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890F6C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_FB080.cpp
 *
 * The source of `sub_FB278` and `sub_FB480` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct HandleRef {
    unsigned long long v;
};

struct Actor;

struct ActorTable {
    char pad_0[0x58];
    int (*choose)(Actor *, int);
};

struct Actor {
    const ActorTable *table;
    char pad_4[0x50];
    int phases[5];
    char pad_68[0x1F0];
    HandleRef target;
    char pad_260[0x2D8];
    unsigned int f_538;
};

struct Phase {
    char pad_0[0x10];
    Actor *actor;
    int state;
    char pad_18[8];
    unsigned int flags;
    char pad_24[0xCC];
    float distance, value;
    char pad_f8[4];
    float near, middle;
    char pad_104[8];
    float near_value, middle_value;
};

extern "C" bool sub_BEE48(Actor *, int, int);

extern "C" bool sub_FB080(Phase *p)
{
    if (p->distance <= p->middle * p->middle && p->value > p->middle_value) {
        int next = p->actor->table->choose(p->actor, 15);
        return sub_BEE48(p->actor, next, 1);
    }
    return false;
}

extern "C" bool sub_FB138(Phase *p)
{
    if (p->distance <= p->near * p->near && p->value > p->near_value) {
        int next = p->actor->table->choose(p->actor, 12);
        return sub_BEE48(p->actor, next, 1);
    }
    return false;
}

struct Found {
    char pad_0[0x40];
    void *f_40;
};

extern "C" bool sub_11190(const HandleRef *);
extern "C" Found *sub_12830(unsigned int);
extern "C" bool sub_CA748(void *, Actor *);
extern "C" Phase *sub_10550(int *);
extern "C" int sub_113F0(unsigned long long);
extern "C" bool sub_10AA0(int, int);

static inline bool names(const HandleRef *ref)
{
    return ref && sub_11190(ref);
}

extern "C" bool sub_FB278(Phase *p)
{
    Found *found;
    bool done = false;

    if (names(&p->actor->target)
        && (found = sub_12830(p->actor->f_538)) != 0
        && found->f_40
        && !sub_CA748(found->f_40, p->actor)
        && p->distance < 36.0f) {
        int next = p->actor->table->choose(p->actor, 17);
        Actor *actor = p->actor;
        if (sub_BEE48(actor, next, 1)) {
            unsigned int id = (unsigned int)sub_10550(actor->phases);
            Phase *phase = (Phase *)id;
            done = true;
            if (sub_10AA0(sub_113F0(id), 416))
                phase->flags = (phase->flags | 1) & ~2;
        }
    }
    return done;
}

extern "C" bool sub_FB3C8(Phase *p)
{
    HandleRef *target = &p->actor->target;
    if (target && sub_11190(target))
        return false;
    int next = p->actor->table->choose(p->actor, 20);
    return sub_BEE48(p->actor, next, 1);
}

extern "C" bool sub_FB480(Phase *p)
{
    bool done = false;
    if (p->state != 2) {
        if (sub_FB278(p))
            done = true;
        else if (sub_FB138(p))
            done = true;
        else if (sub_FB080(p))
            done = true;
        else
            done = sub_FB3C8(p);
    }
    return done;
}
