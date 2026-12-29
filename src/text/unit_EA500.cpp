/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_EA500`: a leaf routine and one branch.
 * * `sub_EA650`: a routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_EA500`
 * Address  : 0x000EA500
 * Extent   : 0x000EA500 .. 0x000EA528 (40 bytes, 10 instructions)
 * Symbol   : `sub_EA650`
 * Address  : 0x000EA650 (disc)
 * Extent   : 0x000EA650 .. 0x000EA754 (260 bytes, 65 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890B50, 0x00890B54, 0x00890B58 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_EA500.cpp
 *
 * The source of `sub_EA650` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Triple {
    float x, y, z;
};

struct Bounds {
    Triple a, b;
};

struct Target {
    char pad_0[0x1C4];
    Triple f_1c4;
    char pad_1d0[4];
    Triple f_1d4;
};

struct Clip {
    char data[32];
};

struct Model {
    char pad_0[0x40];
    Clip *clips;
};

struct Node {
    char pad_0[0x54];
    Model *model;
};

struct Actor;

struct ActorTable {
    char pad_0[0x74];
    void (*f_74)(Actor *, int);
};

/* What an actor got from the others: here, a point where to go. */
struct Goal {
    char pad_0[0x10];
    int value;
    unsigned int *clip;
};

struct Slot {
    Goal *goal;
    int f_4;
    int id;
};

struct Actor {
    const ActorTable *table;
    char pad_4[0x64];
    Slot slot;
    char pad_74[0x4DC];
    Target *target;
    char pad_554[0x44];
    Bounds bounds;
    int f_5b0;
};

struct Phase {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Actor *actor;
    int value;
};

extern "C" Goal *sub_EA500(const Phase *p)
{
    const Slot *slot = &p->actor->slot;
    if (slot->id == 761)
        return slot->goal;
    return 0;
}

extern "C" void sub_11230(Node *, const Clip *, float, float, float);

static inline void set(Triple *to, float x, float y, float z)
{
    to->x = x;
    to->y = y;
    to->z = z;
}

static inline void start(Actor *actor)
{
    actor->f_5b0 = 1;
    if (actor->target) {
        Bounds *b = &actor->bounds;
        set(&actor->target->f_1c4, b->a.x, b->a.y, b->a.z);
        set(&actor->target->f_1d4, b->b.x, b->b.y, b->b.z);
    }
    actor->table->f_74(actor, 1);
}

extern "C" void sub_EA650(Phase *p)
{
    start(p->actor);
    Goal *goal = sub_EA500(p);
    unsigned int *clip = goal->clip;
    p->value = goal->value;
    sub_11230(p->node, &p->node->model->clips[*clip], 0.0f, 1.0f, 0.05f);
}
