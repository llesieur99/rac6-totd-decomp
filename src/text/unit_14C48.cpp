/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_14C48`: a routine of six calls and three branches.
 * * `sub_14D88`: a routine of seven calls and eight branches.
 * * `sub_14F28`: a routine of three calls and one branch.
 * * `sub_15078`: a routine of ten calls and four branches.
 * * `sub_151C0`: a routine of seven calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_14C48`
 * Address  : 0x00014C48
 * Extent   : 0x00014C48 .. 0x00014D88 (320 bytes, 80 instructions)
 * Symbol   : `sub_14D88`
 * Address  : 0x00014D88
 * Extent   : 0x00014D88 .. 0x00014F28 (416 bytes, 104 instructions)
 * Symbol   : `sub_14F28`
 * Address  : 0x00014F28
 * Extent   : 0x00014F28 .. 0x00014F9C (116 bytes, 29 instructions)
 * Symbol   : `sub_15078`
 * Address  : 0x00015078
 * Extent   : 0x00015078 .. 0x000151C0 (328 bytes, 82 instructions)
 * Symbol   : `_ZN5Actor12method_151C0Ev`
 * Address  : 0x000151C0
 * Extent   : 0x000151C0 .. 0x000153F4 (564 bytes, 141 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_13450`, at 0x00013450 (disc)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_114B0`, at 0x000114B0 (disc)
 * Callee   : `sub_142B0`, at 0x000142B0 (disc)
 * Callee   : `sub_10700`, at 0x00010700 (disc)
 * Callee   : `sub_15EE8`, at 0x00015EE8 (disc)
 * Callee   : `sub_C6E38`, at 0x000C6E38 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_D20B0`, at 0x000D20B0 (disc)
 * Callee   : `sub_13910`, at 0x00013910 (disc)
 * Callee   : `sub_10910`, at 0x00010910 (disc)
 * Callee   : `sub_15F28`, at 0x00015F28 (disc)
 * Callee   : `sub_10EF0`, at 0x00010EF0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10675320`, at 0x10675320 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00887F8C, 0x00887F9C, 0x00887FA0, 0x00887FA8,
 *            0x00887FAC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_14C48.cpp
 *
 * The source of `sub_14D88`, `sub_14F28`, `sub_15078` and `sub_151C0` is
 * by cadelass, who wrote it from the European build, BCES00052 v01.00, and
 * matched it there.  Here it has the disc's addresses, and callers and
 * callees stand in one file and share their types.  The names, the types
 * and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef vector unsigned int Quad;

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Transform {
    Quad row[4];
};

struct Moby;

struct Actor;

struct Phase;

struct PhaseTable {
    char pad_0[0xC];
    void (*start)(Phase *);
    void (*update)(Phase *);
    char pad_14[8];
    void (*f_1c)(Phase *);
};

struct Phase {
    const PhaseTable *table;
};

struct ActorPart {
    Transform transform;
    Vec a, b;
    int type, f_64, f_68, f_6c;
    bool enabled;

    inline void setup(const Transform &t);
};

struct Parts {
    int f_0, f_4, count;
    ActorPart slots[4];
    unsigned char f_210;

    inline ActorPart *add_slot()
    {
        count++;
        ActorPart *p = &slots[count - 1];
        p->f_64 = -1;
        p->f_68 = -1;
        p->type = 0;
        p->f_6c = 0;
        p->enabled = true;
        return p;
    }
};

struct Buffer {
    char *data;
    int size, last;
};

struct Target {
    char pad_0[0x74];
    unsigned char f_74;
};

struct ActorTable {
    char pad_0[0x48];
    void (*f_48)(Actor *);
    int (*choose)(Actor *, int);
    void (*f_50)(Actor *, int);
};

struct Object {
    const ActorTable *table;
    char pad_4[4];
    char queue[12];
    Moby *moby;
};

struct Actor : Object {
    char pad_18[0x58];
    char f_70[0x28];
    int phases[5];
    Buffer buffer;
    char f_b8[64];
    unsigned int flags;
    char pad_fc[0x18];
    char f_114[4];
    float f_118;
    char pad_11c[0x34];
    Parts parts;
    char f_370[4];
    int f_374;
    char pad_378[8];
    void *f_380;
    char pad_384[4];
    Target *target;
    int f_38c;
    float f_390;
    bool f_394;

    void method_151C0();
};

extern "C" Phase *sub_10550(int *);
extern "C" int sub_113F0(Phase *);
extern "C" void sub_13450(int *, int);

extern "C" bool sub_14C48(Actor *actor, int next, int again)
{
    if (next == -1)
        return false;
    int now = sub_113F0(sub_10550(actor->phases));
    if (again == 0 && next == now)
        return false;
    sub_13450(actor->phases, next);
    actor->table->f_50(actor, next);
    Phase *phase = sub_10550(actor->phases);
    phase->table->start(phase);
    actor->buffer.last = -1;
    return true;
}

struct Effect {
    Moby *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x18];
} __attribute__((aligned(16)));

struct EffectKey {
    unsigned int value;
};

extern "C" void *sub_12960(char *, int);
extern "C" void sub_137E0(Effect *, int);
extern "C" void sub_11070(EffectKey *, Effect *);

extern "C" bool sub_14D88(Actor *actor)
{
    bool changed = false;

    bool hit = (actor->flags & 4) && actor->f_118 > 0.0f;
    if (hit)
        hit = sub_14C48(actor, actor->table->choose(actor, 9), 0);
    if (hit) {
        changed = true;
    } else if (actor->flags & 2) {
        if (sub_12960(actor->queue, 105) != 0) {
            Effect effect;
            EffectKey key;
            sub_137E0(&effect, 71);
            effect.moby = actor->moby;
            effect.f_64 = 1;
            sub_11070(&key, &effect);
            if (actor->f_390 == 0.0f) {
                changed = sub_14C48(actor, actor->table->choose(actor, 10), 0);
                if (changed)
                    actor->f_390 = 5.0f;
            }
        }
    }
    return changed;
}

extern "C" void sub_14F28(Actor *actor)
{
    if (!sub_14D88(actor)) {
        Phase *phase = sub_10550(actor->phases);
        phase->table->f_1c(phase);
    }
}

extern char g_10731DA0[];

extern "C" void sub_114B0(char *, char *);
extern "C" void sub_142B0(Parts *, Moby *);
extern "C" void sub_10700(Moby *);
extern "C" void sub_15EE8(char *, Moby *);
extern "C" void sub_C6E38(char *, Moby *);
extern "C" void sub_14000(char *, float *, float);
extern "C" void sub_D20B0(Target *);

extern "C" void sub_15078(Actor *actor)
{
    if (actor->f_380 == 0)
        sub_114B0(actor->f_370, (char *)actor->moby + 0x30);
    Parts *parts = &actor->parts;
    if (parts->f_210 != 0) {
        sub_142B0(parts, actor->moby);
        sub_10700(actor->moby);
    }
    sub_15EE8(actor->f_70, actor->moby);
    sub_C6E38(actor->f_114, actor->moby);
    sub_14000(g_10731DA0, &actor->f_390, 1.0f);
    sub_14F28(actor);
    Phase *phase = sub_10550(actor->phases);
    phase->table->update(phase);
    Target *target = actor->target;
    if (target && target->f_74 == 0)
        sub_D20B0(target);
}

extern Transform g_10675320;

extern "C" void sub_13910(Object *);
extern "C" void sub_10EF0(int *, Moby *, int);
extern "C" void sub_10910(Parts *, int, int);
extern "C" void sub_15F28(char *, int);

static inline Vec zero()
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

inline void ActorPart::setup(const Transform &t)
{
    transform = t;
    a = zero();
    b = zero();
}

void Actor::method_151C0()
{
    sub_13910(this);
    table->f_48(this);
    flags |= 7;
    Parts *p = &parts;
    sub_10910(p, 2, 0);
    ActorPart *part = p->add_slot();
    part->setup(g_10675320);
    part->type = 3;
    sub_15F28(f_70, 32);
    f_38c = 0;
    f_394 = true;
    sub_10EF0(phases, moby, 0);
    Buffer *b = &buffer;
    b->data = f_b8;
    b->size = 64;
    b->last = -1;
    sub_14C48(this, table->choose(this, 1), 1);
    f_374 = 4;
}
