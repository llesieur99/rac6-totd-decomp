/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_EBD98`: a routine of three calls and four branches.
 * * `sub_EBE58`: a routine of three calls and two branches.
 * * `sub_EBF30`: a routine of five calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_EBD98`
 * Address  : 0x000EBD98 (disc)
 * Extent   : 0x000EBD98 .. 0x000EBE58 (192 bytes, 48 instructions)
 * Symbol   : `sub_EBE58`
 * Address  : 0x000EBE58 (disc)
 * Extent   : 0x000EBE58 .. 0x000EBF30 (216 bytes, 54 instructions)
 * Symbol   : `sub_EBF30`
 * Address  : 0x000EBF30 (disc)
 * Extent   : 0x000EBF30 .. 0x000EC000 (208 bytes, 52 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_179770`, at 0x00179770 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_DE6E8`, at 0x000DE6E8 (disc)
 * Callee   : `sub_DE5F0`, at 0x000DE5F0 (disc)
 * Callee   : `sub_DE860`, at 0x000DE860 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890BD4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_EBD98.cpp
 *
 * The source of `sub_EBD98`, `sub_EBE58` and `sub_EBF30` is by cadelass,
 * who wrote it from the European build, BCES00052 v01.00, and matched it
 * there.  Here it has the disc's addresses, and callers and callees stand
 * in one file and share their types.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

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
};

struct Phase {
    char pad_0[0x10];
    Actor *actor;
    char pad_14[0x4C];
    float distance, value;
    char pad_68[8];
    float radius;
    char pad_74[0xC];
    float limit;
    char pad_84[8];
    unsigned short mode;
    float delay;
    bool waits;
};

extern "C" bool sub_11190(const HandleRef *);
extern "C" bool sub_BEE48(Actor *, int, int);
extern "C" int sub_179770(Actor *, int);

static inline bool names(const HandleRef *ref)
{
    return ref && sub_11190(ref);
}

extern "C" bool sub_EBD98(Phase *p)
{
    bool lost = !names(&p->actor->target)
        || (p->distance <= p->radius * p->radius && p->value > p->limit);
    if (lost) {
        Actor *actor = p->actor;
        return sub_BEE48(actor, sub_179770(actor, 995), 1);
    }
    return false;
}

extern "C" bool sub_EBE58(Phase *p)
{
    if (p->delay <= 0.0f) {
        if (p->mode == 0) {
            int next = p->actor->table->choose(p->actor, 13);
            return sub_BEE48(p->actor, next, 1);
        }
        return sub_EBD98(p);
    }
    return false;
}

extern "C" bool sub_DE6E8(Phase *);
extern "C" bool sub_DE5F0(Phase *);
extern "C" bool sub_DE860(Phase *);

extern "C" bool sub_EBF30(Phase *p)
{
    if (sub_DE6E8(p))
        return true;
    if (sub_DE5F0(p))
        return true;
    if (!p->waits) {
        if (sub_EBD98(p))
            return true;
    } else {
        if (sub_EBE58(p))
            return true;
    }
    return sub_DE860(p);
}
