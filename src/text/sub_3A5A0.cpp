/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN5Actor12method_3A5A0Ev`
 * Address  : 0x0003A5A0 (disc)
 * Extent   : 0x0003A5A0 .. 0x0003A70C (364 bytes, 91 instructions)
 * Callee   : `sub_10910`, at 0x00010910 (disc)
 * Callee   : `sub_13910`, at 0x00013910 (disc)
 * Global   : `g_10675320`, at 0x10675320 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00889E38 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_3A5A0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

/* Strict aliasing saves r25 at +8 instead of r29. Function sections isolate the method. Exceptions otherwise require __gxx_personality_v0. */
struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

typedef vector unsigned int Quad;
struct Transform {
    Quad row[4];
};

struct Entry;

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

struct Flags { char pad[40]; unsigned bits; };
struct Actor {
    char pad[272];
    Parts parts;
    Flags flags;
    char pad35c[4];
    int value;
    void method_3A5A0();
};

extern "C" {
extern Transform g_10675320;
extern void sub_13910(Actor *);
extern void sub_10910(Parts *, int, int);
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

void Actor::method_3A5A0()
{
    sub_13910(this);
    value = 0;
    Parts *p = &parts;
    sub_10910(p, 16, 0);
    ActorPart *part = p->add_slot();
    part->setup(g_10675320);
    part->type = 3;
    Flags *f = &flags;
    f->bits |= 29;
}
