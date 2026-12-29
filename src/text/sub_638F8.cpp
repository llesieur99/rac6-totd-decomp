/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN5Actor12method_638F8Ev`
 * Address  : 0x000638F8 (disc)
 * Extent   : 0x000638F8 .. 0x00063BA0 (680 bytes, 170 instructions)
 * Callee   : `sub_61D78`, at 0x00061D78 (disc)
 * Callee   : `sub_10910`, at 0x00010910 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_13870`, at 0x00013870 (disc)
 * Global   : `g_10675320`, at 0x10675320 (disc)
 * Global   : `g_100292B4`, at 0x100292B4 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A758 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_638F8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

typedef vector unsigned int Quad;
struct Transform {
    Quad row[4];
};

struct Part {
    char pad_0[0x79];
    unsigned char f_79;
};

struct Entry {
    Vec row0, row1, row2, pos;
    char pad_40[0x10];
    unsigned short f_50;
    char pad_52[0x2E];
    Part *f_80;
    char pad_84[4];
    Part *f_88;
    char pad_8c[0x3C];
    void *f_c8;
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
        p->type = 0;
        p->f_64 = -1;
        p->f_68 = -1;
        p->f_6c = 0;
        p->enabled = true;
        return p;
    }
};

struct Actor {
    char pad_0[0x14];
    Entry *moby;
    char pad_18[0x128];
    Parts parts;
    float f_360;

    void method_638F8();
};

extern "C" {
extern Transform g_10675320;
extern unsigned int g_100292B4[];
extern unsigned int g_106755B0;
extern void sub_61D78(Actor *);
extern void sub_10910(Parts *, int, int);
extern void sub_10350(Part *, Part *);
extern void sub_13870(void *, unsigned int, int);
}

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

static inline void set_vec(Vec &d, float x, float y, float z, float w)
{
    d.x = x;
    d.y = y;
    d.z = z;
    d.w = w;
}

void Actor::method_638F8()
{
    sub_61D78(this);
    Parts *p = (Parts *)((char *)this + 0x140);
    sub_10910(p, 64, 0);
    ActorPart *part = p->add_slot();
    part->setup(g_10675320);
    part->type = 3;

    f_360 = moby->pos.y - 20.0f;

    if (moby->f_50 != 0xFFFF) {
        Part *a = moby->f_80;
        Part *b = moby->f_88;
        sub_10350(a, b);
        if (a)
            a->f_79 &= ~8;
        if (b)
            b->f_79 &= ~8;
    }

    if (moby->f_c8)
        sub_13870(moby->f_c8, g_100292B4[0], 0);

    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    if ((g_106755B0 >> 15) & 1) {
        Entry *m = moby;
        Vec r2 = m->row2;
        Vec r0 = m->row0;
        m->row2.x = r0.x;
        m->row2.y = r0.y;
        m->row2.z = r0.z;
        m->row2.w = r0.w;
        set_vec(moby->row0, -r2.x, -r2.y, -r2.z, -r2.w);
    }
}
