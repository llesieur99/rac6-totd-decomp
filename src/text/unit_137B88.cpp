/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_137B88`: a routine of ten calls and eight branches.
 * * `sub_137F68`: a routine of three calls and three branches.
 * * `sub_138868`: a routine of five calls and four branches.
 * * `sub_138960`: a routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_137B88`
 * Address  : 0x00137B88 (disc)
 * Extent   : 0x00137B88 .. 0x00137E58 (720 bytes, 180 instructions)
 * Symbol   : `sub_137F68`
 * Address  : 0x00137F68
 * Extent   : 0x00137F68 .. 0x00138028 (192 bytes, 48 instructions)
 * Symbol   : `sub_138868`
 * Address  : 0x00138868 (disc)
 * Extent   : 0x00138868 .. 0x00138960 (248 bytes, 62 instructions)
 * Symbol   : `sub_138960`
 * Address  : 0x00138960 (disc)
 * Extent   : 0x00138960 .. 0x001389AC (76 bytes, 19 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11CD0`, at 0x00011CD0 (disc)
 * Callee   : `sub_12E20`, at 0x00012E20 (disc)
 * Callee   : `sub_14220`, at 0x00014220 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_10710`, at 0x00010710 (disc)
 * Callee   : `sub_11870`, at 0x00011870 (disc)
 * Callee   : `sub_13DC0`, at 0x00013DC0 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089213C, 0x00892140, 0x00892144, 0x00892148,
 *            0x0089214C, 0x0089215C, 0x00892164, 0x00892170 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_137B88.cpp
 *
 * The source of `sub_137B88`, `sub_138868` and `sub_138960` is by
 * cadelass, who wrote it from the European build, BCES00052 v01.00, and
 * matched it there.  Here it has the disc's addresses, and callers and
 * callees stand in one file and share their types.  The names, the types
 * and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef unsigned int Word;

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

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
    char pad_4[4];
    char queue[12];
    char pad_14[0x244];
    HandleRef target;
    char pad_260[0x48];
    Word flags;
};

struct Msg {
    char pad_0[0x10];
    float delay;
};

struct Iter {
    char data[16];
};

struct Node {
    char pad_0[0x30];
    Vec pos;
    Actor *actor;
    char pad_44[0x4C];
    Word f_90;
};

struct Phase {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Actor *actor;
    char pad_14[0xC0];
    float delay;
};

extern Word g_106755B0;

extern "C" Msg *sub_12960(char *, int);

extern "C" Vec sub_13310(const HandleRef *);

extern "C" void sub_11CD0(Iter *);

extern "C" void sub_12E20(Iter *, Vec, float, Word);

extern "C" Node *sub_14220(Iter *);

extern "C" bool sub_13C10(Actor *, int);

extern "C" Msg *sub_10710(int);

extern "C" Node *sub_11870(Iter *);

extern "C" void sub_13DC0(Iter *);

static inline float random_delay()
{
    Word v = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = v >> 1;
    return (v >> 8) * (1.0f / 16777216.0f) + 0.5f;
}

static inline float dist_sq(const Vec *a, const Vec *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return dx * dx + dy * dy + dz * dz;
}

extern "C" void sub_137B88(Phase *p)
{
    Msg *m = sub_12960(p->actor->queue, 1425);
    if (m != 0) {
        p->delay = m->delay;
        return;
    }
    Vec target = sub_13310(&p->actor->target);
    Iter iter;
    sub_11CD0(&iter);
    sub_12E20(&iter, p->node->pos, 20.0f, p->node->f_90);
    Node *best = 0;
    float best_d2 = 0x1p64f;
    Node *cur = sub_14220(&iter);
    while (cur != 0) {
        if (cur->actor != 0 && sub_13C10(cur->actor, 638)) {
            float d2 = dist_sq(&target, &cur->pos);
            if (best_d2 > d2) {
                Node *prev = best;
                best = cur;
                best_d2 = d2;
                if (prev != 0) {
                    float delay = random_delay();
                    Msg *msg = sub_10710(1425);
                    msg->delay = delay;
                }
            } else {
                float delay = random_delay();
                Msg *msg = sub_10710(1425);
                msg->delay = delay;
            }
        }
        cur = sub_11870(&iter);
    }
    if (p->node != best) {
        p->delay = random_delay();
        Msg *msg = sub_10710(1425);
        msg->delay = 0.0f;
    } else {
        p->delay = 0.0f;
    }
    sub_13DC0(&iter);
}

extern "C" bool sub_11190(const HandleRef *);
extern "C" bool sub_BEE48(Actor *, int, int);

extern "C" bool sub_137F68(Phase *p)
{
    Actor *actor = p->actor;
    HandleRef *target = &actor->target;
    if (target && sub_11190(target) && (actor->flags & 8)) {
        int next = p->actor->table->choose(p->actor, 8);
        return sub_BEE48(p->actor, next, 1);
    }
    return false;
}

extern char g_10731DA0[];

extern "C" bool sub_14000(char *, float *, float);

static inline bool names(const HandleRef *ref)
{
    return ref && sub_11190(ref);
}

extern "C" bool sub_138868(Phase *p)
{
    if (!names(&p->actor->target))
        return false;
    if (p->delay == -1.0f)
        sub_137B88(p);
    if (!sub_14000(g_10731DA0, &p->delay, 1.0f))
        return false;
    int next = p->actor->table->choose(p->actor, 7);
    return sub_BEE48(p->actor, next, 1);
}

extern "C" bool sub_138960(Phase *p)
{
    if (sub_137F68(p))
        return true;
    return sub_138868(p);
}
