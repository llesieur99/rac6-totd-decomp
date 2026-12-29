/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_ECEB8`: a routine of five calls and four branches.
 * * `sub_ED078`: a routine of five calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_ECEB8`
 * Address  : 0x000ECEB8 (disc)
 * Extent   : 0x000ECEB8 .. 0x000ED078 (448 bytes, 112 instructions)
 * Symbol   : `sub_ED078`
 * Address  : 0x000ED078 (disc)
 * Extent   : 0x000ED078 .. 0x000ED188 (272 bytes, 68 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890C0C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_ECEB8.cpp
 *
 * The source of `sub_ECEB8` and `sub_ED078` is by cadelass, who wrote it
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
    char pad_0[0x10];
    Vec turn;
    char pad_20[0x10];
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
};

struct Phase {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Actor *actor;
    char pad_14[0x6C];
    Vec goal;
    char pad_90[0xC];
    bool f_9c;
    char pad_9d[0x55];
    bool f_f2, f_f3;
};

extern "C" Vec sub_11AC0(const Vec *, const Vec *);
extern "C" bool sub_11190(const HandleRef *);
extern "C" bool sub_BEE48(Actor *, int, int);

static inline Vec subtract(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}

static inline bool activate(Phase *p, int id)
{
    int next = p->actor->table->choose(p->actor, id);
    return sub_BEE48(p->actor, next, 1);
}

static inline bool names(const HandleRef *ref)
{
    return ref && sub_11190(ref);
}

extern "C" bool sub_ECEB8(Phase *p)
{
    Vec turn, d;
    bool changed = false;
    d = subtract(&p->goal, &p->node->pos);
    turn = p->node->turn;
    d = sub_11AC0(&d, &turn);
    float square = d.x * d.x + d.y * d.y + d.z * d.z;
    if (!p->f_f2 && square < 0.15f) {
        if (names(&p->actor->target))
            changed = activate(p, 13);
        else
            changed = sub_BEE48(p->actor, 995, 1);
    }
    return changed;
}

extern "C" bool sub_ED078(Phase *p)
{
    if (p->f_f3)
        if (activate(p, 2))
            return true;
    if (p->f_9c)
        if (activate(p, 19))
            return true;
    return sub_ECEB8(p);
}
