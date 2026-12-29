/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 4 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_193B40`
 * Address  : 0x00193B40 (disc)
 * Extent   : 0x00193B40 .. 0x00193CD0 (400 bytes, 100 instructions)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `_ZN12QueryContextC1Eiii`, at 0x00011690 (disc)
 * Callee   : `_ZN12QueryContextD1Ev`, at 0x00011960 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893B20, 0x00893B24, 0x00893B78, 0x00893B7C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

struct Vec { float x, y, z, w; } __attribute__((aligned(16)));
struct Matrix { Vec row0, row1, row2, row3; };

struct Moby {
    char pad_0[0x20];
    Vec forward;
    Vec position;
    char pad_40[8];
    unsigned long long handle;
    char pad_50[0x40];
    unsigned int id;
};

struct Reaction {
    unsigned long long f_0;
    int f_8[4];
    float f_18;
    int f_1c;
    int f_20;
    unsigned int f_24;
    int f_28;
};

struct QueryContext {
    QueryContext(int, int, int);
    ~QueryContext();
    char pad_0[16];
    Moby *entry;
    unsigned int id;
    char pad_18[16];
};

struct Source {
    char pad_0[4];
    float damage;
};
struct Self {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x14];
    Source *source;
};

extern "C" {
void sub_BBAE8(Reaction *);
void sub_B9DF8(const Vec *, float, QueryContext *, const Reaction *);
}

static inline Vec ahead(const Vec &v, float k, const Vec &p)
{
    Vec r;
    r.x = v.x * k + p.x;
    r.y = v.y * k + p.y;
    r.z = v.z * k + p.z;
    r.w = v.w * k + p.w;
    return r;
}

extern "C"
void sub_193B40(Self *self, float time)
{
    if (time > 7.0f && time < 15.0f) {
        Vec position = ahead(self->moby->forward, 1.5f, self->moby->position);
        Reaction reaction;
        sub_BBAE8(&reaction);
        reaction.f_18 = self->source->damage;
        reaction.f_1c = 1;
        reaction.f_0 = self->moby->handle;
        reaction.f_24 |= 10;
        QueryContext context(0, 0, 0);
        context.id = self->moby->id;
        context.entry = self->moby;
        sub_B9DF8(&position, 0.5f, &context, &reaction);
    }
}
