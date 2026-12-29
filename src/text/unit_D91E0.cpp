/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_D91E0`: a routine of two calls.
 * * `sub_D9250`: a routine of three calls and two branches.
 * * `sub_D9420`: a routine of seven calls and ten branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D91E0`
 * Address  : 0x000D91E0
 * Extent   : 0x000D91E0 .. 0x000D924C (108 bytes, 27 instructions)
 * Symbol   : `sub_D9250`
 * Address  : 0x000D9250
 * Extent   : 0x000D9250 .. 0x000D9308 (184 bytes, 46 instructions)
 * Symbol   : `sub_D9420`
 * Address  : 0x000D9420 (disc)
 * Extent   : 0x000D9420 .. 0x000D95D0 (432 bytes, 108 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_C9A38`, at 0x000C9A38 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890784, 0x00890788 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_D91E0.cpp
 *
 * The source of `sub_D9420` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Moby {
    char pad_0[0x30];
    Vec pos;
};

struct Actor;

struct ActorTable {
    char pad_0[0x58];
    int (*choose)(Actor *, int);
};

struct HandleRef {
    unsigned long long v;
};

struct Actor {
    const ActorTable *table;
    char pad_4[0x254];
    HandleRef target;
    char pad_260[0x2E0];
    char f_540[4];
};

struct Phase {
    char pad_0[4];
    Moby *moby;
    char pad_8[8];
    Actor *actor;
    int state;
    char pad_18[8];
    unsigned int flags;
    char pad_24[0x20];
    float delay, range;
};

extern "C" bool sub_BEE48(Actor *, int, int);
extern "C" bool sub_11190(const HandleRef *);

extern "C" bool sub_D91E0(Phase *p)
{
    int next = p->actor->table->choose(p->actor, 8);
    return sub_BEE48(p->actor, next, 1);
}

extern "C" bool sub_D9250(Phase *p)
{
    HandleRef *target = &p->actor->target;
    if (target && sub_11190(target))
        return false;
    int next = p->actor->table->choose(p->actor, 3);
    return sub_BEE48(p->actor, next, 1);
}

extern char g_10731DA0[];

extern "C" bool sub_C9A38(char *, Actor *);
extern "C" Vec sub_13310(const HandleRef *);
extern "C" bool sub_14000(char *, float *, float);

extern "C" bool sub_D9420(Phase *p)
{
    if (p->state)
        return false;
    if (sub_D9250(p))
        return true;
    if (p->flags & 1) {
        char *field = p->actor->f_540;
        bool near = field && sub_C9A38(field, p->actor);
        if (near && sub_D91E0(p))
            return true;
        Vec target = sub_13310(&p->actor->target);
        const Vec *pos = &p->moby->pos;
        float x = target.x - pos->x, y = target.y - pos->y, z = target.z - pos->z;
        if (x*x + y*y + z*z > p->range)
            if (sub_D91E0(p))
                return true;
    }
    if ((p->flags & 2) && sub_14000(g_10731DA0, &p->delay, 1.0f))
        return sub_D91E0(p);
    return false;
}
