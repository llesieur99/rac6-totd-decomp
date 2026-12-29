/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_DE538`: a routine of two calls and two branches.
 * * `sub_DE5F0`: a routine of two calls and two branches.
 * * `sub_DE6E8`: a routine of four calls and two branches.
 * * `sub_DE860`: a routine of three calls and two branches.
 * * `sub_DE918`: a routine of four calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_DE538`
 * Address  : 0x000DE538
 * Extent   : 0x000DE538 .. 0x000DE5F0 (184 bytes, 46 instructions)
 * Symbol   : `sub_DE5F0`
 * Address  : 0x000DE5F0
 * Extent   : 0x000DE5F0 .. 0x000DE6A8 (184 bytes, 46 instructions)
 * Symbol   : `sub_DE6E8`
 * Address  : 0x000DE6E8 (disc)
 * Extent   : 0x000DE6E8 .. 0x000DE860 (376 bytes, 94 instructions)
 * Symbol   : `sub_DE860`
 * Address  : 0x000DE860
 * Extent   : 0x000DE860 .. 0x000DE918 (184 bytes, 46 instructions)
 * Symbol   : `sub_DE918`
 * Address  : 0x000DE918 (disc)
 * Extent   : 0x000DE918 .. 0x000DE9A8 (144 bytes, 36 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_C9A38`, at 0x000C9A38 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008908D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_DE538.cpp
 *
 * The source of `sub_DE6E8` and `sub_DE918` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Node {
    char pad_0[0x30];
    Vec pos;
};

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
    char pad_4[0x254];
    HandleRef target;
    char pad_260[0x2E0];
    char f_540[4];
};

struct Phase {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Actor *actor;
    char pad_14[0x4C];
    float distance, value;
    char pad_68[4];
    float near, middle;
    char pad_74[8];
    float near_value, middle_value;
};

extern "C" bool sub_BEE48(Actor *, int, int);

extern "C" bool sub_DE538(Phase *p)
{
    if (p->distance <= p->middle * p->middle && p->value > p->middle_value) {
        int next = p->actor->table->choose(p->actor, 15);
        return sub_BEE48(p->actor, next, 1);
    }
    return false;
}

extern "C" bool sub_DE5F0(Phase *p)
{
    if (p->distance <= p->near * p->near && p->value > p->near_value) {
        int next = p->actor->table->choose(p->actor, 12);
        return sub_BEE48(p->actor, next, 1);
    }
    return false;
}

extern "C" Vec sub_13310(const HandleRef *);
extern "C" bool sub_C9A38(char *, Actor *);

extern "C" bool sub_DE6E8(Phase *p)
{
    Vec target = sub_13310(&p->actor->target);
    const Vec *pos = &p->node->pos;
    float px = pos->x, py = pos->y, pz = pos->z;
    if (sub_C9A38(p->actor->f_540, p->actor))
        return false;
    float x = target.x - px;
    float y = target.y - py;
    float z = target.z - pz;
    if (x*x + y*y + z*z < 100.0f) {
        int next = p->actor->table->choose(p->actor, 17);
        return sub_BEE48(p->actor, next, 1);
    }
    return false;
}

extern "C" bool sub_11190(const HandleRef *);

extern "C" bool sub_DE860(Phase *p)
{
    HandleRef *target = &p->actor->target;
    if (target && sub_11190(target))
        return false;
    int next = p->actor->table->choose(p->actor, 20);
    return sub_BEE48(p->actor, next, 1);
}

extern "C" bool sub_DE918(Phase *p)
{
    if (sub_DE6E8(p))
        return true;
    if (sub_DE5F0(p))
        return true;
    if (sub_DE538(p))
        return true;
    return sub_DE860(p);
}
