/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * 11 functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_BE298`: a leaf routine and seven branches.
 * * `sub_BE418`: a routine of two calls.
 * * `sub_BE4A0`: a leaf routine.
 * * `sub_BEA20`: a routine of five calls and two branches.
 * * `sub_BEB28`: a routine of one call and two branches.
 * * `sub_BECB0`: a routine of four calls and four branches.
 * * `sub_BEE48`: a routine of seven calls and three branches.
 * * `sub_BF230`: a routine of 16 calls and 11 branches.
 * * `sub_BF7A8`: a routine of 22 calls and 29 branches.
 * * `sub_BFC58`: a routine of nine calls and 12 branches.
 * * `sub_BFE70`: a routine of 14 calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_BE298`
 * Address  : 0x000BE298
 * Extent   : 0x000BE298 .. 0x000BE418 (384 bytes, 96 instructions)
 * Symbol   : `sub_BE418`
 * Address  : 0x000BE418
 * Extent   : 0x000BE418 .. 0x000BE4A0 (136 bytes, 34 instructions)
 * Symbol   : `sub_BE4A0`
 * Address  : 0x000BE4A0
 * Extent   : 0x000BE4A0 .. 0x000BE4B4 (20 bytes, 5 instructions)
 * Symbol   : `sub_BEA20`
 * Address  : 0x000BEA20
 * Extent   : 0x000BEA20 .. 0x000BEB28 (264 bytes, 66 instructions)
 * Symbol   : `sub_BEB28`
 * Address  : 0x000BEB28
 * Extent   : 0x000BEB28 .. 0x000BEB88 (96 bytes, 24 instructions)
 * Symbol   : `sub_BECB0`
 * Address  : 0x000BECB0
 * Extent   : 0x000BECB0 .. 0x000BEDB0 (256 bytes, 64 instructions)
 * Symbol   : `sub_BEE48`
 * Address  : 0x000BEE48
 * Extent   : 0x000BEE48 .. 0x000BEFD0 (392 bytes, 98 instructions)
 * Symbol   : `_ZN5Actor12method_BF230Ev`
 * Address  : 0x000BF230
 * Extent   : 0x000BF230 .. 0x000BF548 (792 bytes, 198 instructions)
 * Symbol   : `_ZN5Actor12method_BF7A8Ev`
 * Address  : 0x000BF7A8
 * Extent   : 0x000BF7A8 .. 0x000BFC58 (1200 bytes, 300 instructions)
 * Symbol   : `_ZN5Actor12method_BFC58Ev`
 * Address  : 0x000BFC58
 * Extent   : 0x000BFC58 .. 0x000BFE70 (536 bytes, 134 instructions)
 * Symbol   : `_ZN5Actor12method_BFE70Ev`
 * Address  : 0x000BFE70
 * Extent   : 0x000BFE70 .. 0x000C0240 (976 bytes, 244 instructions)
 * Callee   : `sub_10370`, at 0x00010370 (disc)
 * Callee   : `sub_10570`, at 0x00010570 (disc)
 * Callee   : `sub_10A60`, at 0x00010A60 (disc)
 * Callee   : `sub_10B60`, at 0x00010B60 (disc)
 * Callee   : `sub_1E0EB0`, at 0x001E0EB0 (disc)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_13450`, at 0x00013450 (disc)
 * Callee   : `sub_13AE0`, at 0x00013AE0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_142B0`, at 0x000142B0 (disc)
 * Callee   : `sub_10700`, at 0x00010700 (disc)
 * Callee   : `sub_11150`, at 0x00011150 (disc)
 * Callee   : `sub_D20B0`, at 0x000D20B0 (disc)
 * Callee   : `sub_13550`, at 0x00013550 (disc)
 * Callee   : `sub_1EA880`, at 0x001EA880 (disc)
 * Callee   : `sub_1EA798`, at 0x001EA798 (disc)
 * Callee   : `sub_1EAC00`, at 0x001EAC00 (disc)
 * Callee   : `sub_1EACE0`, at 0x001EACE0 (disc)
 * Callee   : `sub_1EAB20`, at 0x001EAB20 (disc)
 * Callee   : `sub_13910`, at 0x00013910 (disc)
 * Callee   : `sub_10EF0`, at 0x00010EF0 (disc)
 * Callee   : `sub_10910`, at 0x00010910 (disc)
 * Callee   : `sub_10B50`, at 0x00010B50 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_C4528`, at 0x000C4528 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_112E0`, at 0x000112E0 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_10675320`, at 0x10675320 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890144, 0x00890148, 0x00890150, 0x00890154,
 *            0x00890158, 0x0089015C, 0x00890184, 0x00890188,
 *            0x0089018C, 0x00890190, 0x00890194 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_BE298.cpp
 *
 * The source of `sub_BE298`, `sub_BE418`, `sub_BE4A0`, `sub_BECB0`,
 * `sub_BF230`, `sub_BF7A8`, `sub_BFC58` and `sub_BFE70` is by cadelass,
 * who wrote it from the European build, BCES00052 v01.00, and matched it
 * there.  Here it has the disc's addresses, and callers and callees stand
 * in one file and share their types.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef vector unsigned int Quad;

struct Triple {
    float x, y, z;
};

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Point {
    float x, y, z, w;
};

struct Matrix3 {
    Vec row[3];
};

struct Matrix4 {
    Vec row[4];

    inline Matrix4(const Matrix3 &m)
    {
        float x0 = m.row[0].x, y0 = m.row[0].y, z0 = m.row[0].z;
        float x1 = m.row[1].x, y1 = m.row[1].y, z1 = m.row[1].z;
        float x2 = m.row[2].x, y2 = m.row[2].y, z2 = m.row[2].z;
        row[0].x = x0; row[0].y = y0; row[0].z = z0; row[0].w = 0.0f;
        row[1].x = x1; row[1].y = y1; row[1].z = z1; row[1].w = 0.0f;
        row[2].x = x2; row[2].y = y2; row[2].z = z2; row[2].w = 0.0f;
        row[3].x = 0.0f; row[3].y = 0.0f; row[3].z = 0.0f; row[3].w = 1.0f;
    }

    inline void set_position(const Vec &p)
    {
        float x = p.x, y = p.y, z = p.z, w = p.w;
        row[3].x = x; row[3].y = y; row[3].z = z; row[3].w = w;
    }
};

struct Transform {
    Quad row[4];
};

struct Moby {
    Matrix3 rot;
    Vec pos;
    char pad_40[0x20];
    float f_60;
    char pad_64[0xAC];
    float f_110;
};

/* The places of a level: points, groups of points, and boxes. */
struct Box {
    char data[144];
};

struct Group {
    Point *points;
    unsigned int count;
    char pad_8[8];
};

struct Count {
    int count;
};

/* Where an actor belongs: a point, a group or a box, or a radius around
 * the place it starts from. */
struct Place {
    int box, point, group;
    float radius;
};

struct Area {
    int type;
    union {
        void *ptr;
        Triple pos;
    } data;
    float radius;
};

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

struct ActorState {
    Area area[2];
    char pad_28[0x4C];
    unsigned int f_74;
    unsigned int flags;
    char pad_7c[4];
    int f_80;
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

struct Bounds {
    Triple a, b;
};

struct Target {
    char pad_0[0x74];
    unsigned char f_74;
    char pad_75[0x78];
    unsigned char f_ed;
    char pad_ee[0xD6];
    Triple f_1c4;
    char pad_1d0[4];
    Triple f_1d4;
    char pad_1e0[0x20];
    float f_200;
};

struct ActorTable {
    char pad_0[0x3C];
    bool (*f_3c)(Actor *);
    char pad_40[8];
    void (*f_48)(Actor *);
    char pad_4c[4];
    bool (*f_50)(Actor *);
    void (*f_54)(Actor *, int, int);
    int (*choose)(Actor *, int);
    void (*f_5c)(Actor *, int);
    char pad_60[8];
    bool (*f_68)(Actor *);
    char pad_6c[8];
    void (*f_74)(Actor *, int);
    char pad_78[0x2C];
    void (*f_a4)(Actor *);
    void (*f_a8)(Actor *);
    void (*f_ac)(Actor *);
};

struct Object {
    const ActorTable *table;
    char pad_4[16];
    Moby *moby;
};

struct Actor : Object {
    char pad_18[12];
    unsigned int f_24;
    int f_28;
    char pad_2c[0x28];
    int phases[5];
    Buffer buffer;
    char f_74[64];
    unsigned int flags;
    char pad_b8[8];
    char f_c0[0x64];
    float f_124;
    char pad_128[8];
    float f_130;
    char pad_134[0xB0];
    float f_1e4, f_1e8, f_1ec, f_1f0;
    char pad_1f4[0x34];
    ActorState state;
    char pad_2ac[4];
    Parts parts;
    Place place[2];
    char pad_4f0[0x20];
    Vec f_510;
    char pad_520[0x18];
    int f_538;
    char pad_53c[0x14];
    Target *target;
    int box;
    char pad_558[0xC];
    int f_564;
    char pad_568[8];
    Vec home;
    Bounds bounds;
    char pad_598[0x18];
    int f_5b0;
    char pad_5b4[4];
    int f_5b8;
    unsigned char f_5bc, f_5bd;

    void method_BF230();
    int method_BF7A8();
    int method_BFC58();
    void method_BFE70();
};

extern Box *g_10723AC0;
extern Count g_10723AC4;
extern Group *g_10723AC8;
extern Point *g_10723AD4;

extern "C" void sub_BE298(Actor *actor, Area *out, Place *in)
{
    if (in->point != -1) {
        Point *point = &g_10723AD4[in->point];
        out->type = 1;
        out->data.ptr = point;
    } else if (in->group != -1) {
        int i = in->group;
        Group *g = i >= 0 && i < g_10723AC4.count ? &g_10723AC8[i] : 0;
        out->data.ptr = g;
        out->type = 2;
        Vec sum = { 0, 0, 0 };
        unsigned int j;
        for (j = 0; j < g->count; ++j) {
            Point *v = &g->points[j];
            sum.x += v->x;
            sum.y += v->y;
            sum.z += v->z;
        }
        float scale = 1.0f / g->count;
        g->points[0].w = scale * sum.x;
        g->points[1].w = scale * sum.y;
        g->points[2].w = scale * sum.z;
    } else if (in->box != -1) {
        Box *box = &g_10723AC0[in->box];
        out->type = 0;
        out->data.ptr = box;
    } else {
        Vec pos = actor->moby->pos;
        float r = in->radius;
        out->type = 3;
        out->data.pos.x = pos.x;
        out->data.pos.y = pos.y;
        out->data.pos.z = pos.z;
        out->radius = r;
    }
}

extern "C" void sub_BE418(Actor *actor)
{
    sub_BE298(actor, &actor->state.area[0], &actor->place[0]);
    sub_BE298(actor, &actor->state.area[1], &actor->place[1]);
    actor->f_510 = actor->moby->pos;
    actor->home = actor->moby->pos;
}

extern "C" void sub_BE4A0(Actor *actor, float a, float b)
{
    actor->place[0].radius = a;
    actor->place[1].radius = b;
    sub_BE418(actor);
}

struct Iterator {
    unsigned int words[4];
};

extern "C" void sub_10370(Iterator *);
extern "C" unsigned char sub_10570(Iterator *);
extern "C" void sub_10A60(Iterator *);
extern "C" int sub_10B60(const Vec *, const Box *);
extern "C" Actor *sub_1E0EB0(Iterator *);

extern "C" unsigned char sub_BEA20(Actor *, int index)
{
    Iterator it;
    for (sub_10370(&it); sub_10570(&it); sub_10A60(&it)) {
        Vec pos = sub_1E0EB0(&it)->moby->pos;
        if (sub_10B60(&pos, &g_10723AC0[index]))
            return 1;
    }
    return 0;
}

extern "C" bool sub_BEB28(Actor *actor)
{
    if (actor->box != -1)
        if (sub_BEA20(actor, actor->box))
            return true;
    return false;
}

extern "C" Phase *sub_10550(int *);

extern "C" void sub_BECB0(Actor *actor)
{
    bool a = (actor->flags & 8) && actor->table->f_68(actor);
    if (a)
        return;
    bool b = (actor->flags & 1) && actor->table->f_50(actor);
    if (b)
        return;
    Phase *phase = sub_10550(actor->phases);
    phase->table->f_1c(phase);
}

extern "C" int sub_113F0(Phase *);
extern "C" void sub_13450(int *, int);

extern "C" bool sub_BEE48(Actor *actor, int next, int again)
{
    if (next == -1)
        return false;
    int now = sub_113F0(sub_10550(actor->phases));
    if (again == 0 && next == now)
        return false;
    sub_13450(actor->phases, next);
    actor->table->f_54(actor, now, next);
    actor->table->f_5c(actor, next);
    Phase *phase = sub_10550(actor->phases);
    phase->table->start(phase);
    actor->buffer.last = -1;
    return true;
}

extern char g_10731DA0[];

extern "C" int sub_14000(char *, float *, float);
extern "C" void sub_13AE0(Actor *);
extern "C" void sub_142B0(Parts *, Moby *);
extern "C" void sub_10700(Moby *);
extern "C" void sub_11150(ActorState *, Moby *, Matrix4 *);
extern "C" void sub_D20B0(Target *);

void Actor::method_BF230()
{
    if (f_5bd != 0) {
        f_5bd--;
        if (f_5bd == 0)
            sub_13AE0(this);
        return;
    }
    sub_14000(g_10731DA0, &f_130, 1.0f);
    Parts *q = &parts;
    if (q->f_210 != 0 && f_124 > 0.0f) {
        sub_142B0(q, moby);
        sub_10700(moby);
    }
    table->f_a4(this);

    Moby *m = moby;
    Matrix4 t(m->rot);
    t.set_position(m->pos);
    sub_11150(&state, m, &t);

    table->f_a8(this);
    table->f_ac(this);
    if (f_5b8 != 3 || table->f_3c(this))
        sub_BECB0(this);
    Phase *phase = sub_10550(phases);
    phase->table->update(phase);
    if (target != 0 && target->f_74 == 0)
        sub_D20B0(target);
    bool ready = false;
    if (f_564 == 0 && state.f_74 <= 1)
        ready = true;
    if (ready && sub_BEB28(this)) {
        f_564 = 1;
        sub_BEE48(this, table->choose(this, 4), 1);
    }
}

struct Info {
    unsigned char pad_0, kind;
};

extern "C" Info *sub_13550(unsigned int);
extern "C" bool sub_1EA880(const Vec *);
extern "C" void *sub_1EA798(const Vec *);
extern "C" bool sub_1EAC00(const Vec *);
extern "C" bool sub_1EACE0(const Vec *);
extern "C" bool sub_1EAB20(const Vec *);

static inline bool activate(Actor *actor, int id)
{
    int next = actor->table->choose(actor, id);
    return sub_BEE48(actor, next, 0);
}

static inline float distance_sq(const Vec *a, const Vec *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return x*x + y*y + z*z;
}

int Actor::method_BF7A8()
{
    if (distance_sq(&moby->pos, &home) > 250000.0f)
        if (activate(this, 21))
            return 1;

    if ((flags & 0x200) && sub_1EA880(&moby->pos))
        if (activate(this, 21))
            return 1;
    if ((flags & 0x100) && sub_1EA798(&moby->pos))
        if (activate(this, 21))
            return 1;
    if ((flags & 0x800) && sub_1EAC00(&moby->pos))
        if (activate(this, 21))
            return 1;
    if ((flags & 0x400) && sub_1EACE0(&moby->pos))
        if (activate(this, 21))
            return 1;
    if ((flags & 0x2000) && sub_1EAB20(&moby->pos))
        if (activate(this, 21))
            return 1;

    if (target) {
        float value = target->f_200;
        Info *info = sub_13550(target->f_ed);
        if (value > 0.0f && info) {
            unsigned char kind = info->kind;
            if ((flags & 0x1000) && kind == 2)
                if (activate(this, 21))
                    return 1;
            bool c = (flags & 0x4000) && kind == 1;
            if (c)
                return activate(this, 21);
        }
    }
    return 0;
}

int Actor::method_BFC58()
{
    if (table->f_3c(this))
        return 0;

    bool check_1ec = (flags & 0x20) && f_1ec > 0.0f;
    if (check_1ec)
        if (activate(this, 23))
            return 1;

    bool check_1e8 = (flags & 0x40) && f_1e8 > 0.0f;
    if (check_1e8)
        if (activate(this, 26))
            return 1;

    bool check_1e4 = (flags & 0x10) && f_1e4 > 0.0f;
    if (check_1e4)
        if (activate(this, 9))
            return 1;

    bool check_1f0 = (flags & 0x80) && f_1f0 > 0.0f;
    if (check_1f0)
        return activate(this, 24);
    return 0;
}

struct Effect {
    Moby *moby;
    char pad_4[12];
    Vec position, x, y, z;
    char pad_50[4];
    unsigned char has_source;
    char pad_55[3];
    Moby *source;
    char pad_5c[8];
    int f_64;
    char pad_68[16];
    unsigned short f_78;
    char pad_7a[2];
    unsigned char f_7c, f_7d;
    bool f_7e;
    unsigned char f_7f;
};

struct EffectKey {
    unsigned int value;
};

extern Transform g_10675320;

extern "C" void sub_13910(Object *);
extern "C" void sub_10EF0(int *, Moby *, int);
extern "C" void sub_10910(Parts *, int, int);
extern "C" void sub_10B50(ActorState *);
extern "C" void sub_137E0(Effect *, int);
extern "C" void sub_11070(EffectKey *, Effect *);
extern "C" void sub_C4528(char *);
extern "C" void sub_116A0(Moby *, int);
extern "C" void sub_112E0(Moby *, int);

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

void Actor::method_BFE70()
{
    Object *owner = this;
    sub_13910(owner);
    f_28 = -1;
    if (moby->f_60 == 64.0f && moby->f_110 == 4096.0f) {
        moby->f_60 = 64.0f;
        moby->f_110 = 64.0f;
    }
    sub_10EF0(phases, moby, 0);
    Buffer *b = &buffer;
    b->data = f_74;
    b->size = 64;
    b->last = -1;
    flags |= 0x7FFF;
    Parts *p = &parts;
    sub_10910(p, 16, 0);
    ActorPart *part = p->add_slot();
    part->setup(g_10675320);
    part->type = 3;

    ActorState *st = &state;
    sub_10B50(st);
    st->flags = 4099;
    if (f_538)
        st->f_80 = 1;
    sub_BE418(this);
    f_5b0 = 0;
    if (target) {
        Bounds *values = &bounds;
        Triple *to = &target->f_1c4;
        float x = values->a.x, y = values->a.y, z = values->a.z;
        to->x = x;
        to->y = y;
        to->z = z;
        to = &target->f_1d4;
        x = values->b.x;
        y = values->b.y;
        z = values->b.z;
        to->x = x;
        to->y = y;
        to->z = z;
    }
    table->f_74(this, 0);
    Effect effect;
    EffectKey key;
    sub_137E0(&effect, 5);
    effect.f_7e = true;
    effect.moby = owner->moby;
    effect.f_64 = 1;
    sub_11070(&key, &effect);
    f_24 = key.value;
    table->f_48(this);
    sub_BEE48(this, table->choose(this, 1), 1);
    if (f_5b8 == 3)
        st->flags &= ~3u;
    else if (f_5b8 == 1)
        sub_112E0(moby, 0);
    else if (f_5b8 == 4)
        sub_116A0(moby, 0);
    sub_C4528(f_c0);
}
