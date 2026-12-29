/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 5 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1CFBC8`
 * Address  : 0x001CFBC8 (disc)
 * Extent   : 0x001CFBC8 .. 0x001CFDF0 (552 bytes, 138 instructions)
 * Callee   : `sub_61D78`, at 0x00061D78 (disc)
 * Callee   : `sub_10910`, at 0x00010910 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_116D0`, at 0x000116D0 (disc)
 * Global   : `g_10675320`, at 0x10675320 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00894EBC, 0x00894EC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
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

struct Model { char pad_0[0x68]; unsigned int count; };

struct Entry {
    char pad_0[0x50];
    unsigned short key;
    char pad_52[2];
    Model *model;
    char pad_58[0x28];
    Part *f_80;
    char pad_84[4];
    Part *f_88;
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
    char pad_18[0x4C];
    float f_64;
    char pad_68[0x2C];
    unsigned flags;
    char pad_98[0x248];
    Parts parts;
    char pad_500[0x520 - 0x500];
    float f_520;
    int f_524;
};

extern "C" {
extern Transform g_10675320;
extern void sub_61D78(Actor *);
extern void sub_10910(Parts *, int, int);
extern void sub_116A0(Entry *, int);
extern void sub_10350(Part *, Part *);
extern void sub_116D0(Entry *, unsigned int, unsigned int);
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

static inline void release(Entry *entry)
{
    if (entry->key != 0xFFFF) {
        Part *first = entry->f_80;
        Part *second = entry->f_88;
        sub_10350(first, second);
        if (first)
            first->f_79 &= ~8;
        if (second)
            second->f_79 &= ~8;
    }
}

extern "C" void sub_1CFBC8(Actor *self);
void sub_1CFBC8(Actor *self)
{
    sub_61D78(self);
    self->f_64 = 100.0f;
    self->f_520 = 0.0f;
    self->f_524 = 1;
    Parts *p = &self->parts;
    sub_10910(p, 16, 0);
    ActorPart *part = p->add_slot();
    part->setup(g_10675320);
    part->type = 3;
    sub_116A0(self->moby, 0);
    release(self->moby);
    sub_116D0(self->moby, 0, self->moby->model->count - 1);
    self->flags |= 4;
}
