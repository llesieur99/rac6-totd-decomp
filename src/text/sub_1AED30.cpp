/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 2 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1AED30`
 * Address  : 0x001AED30 (disc)
 * Extent   : 0x001AED30 .. 0x001AF0C0 (912 bytes, 228 instructions)
 * Callee   : `sub_BFE70`, at 0x000BFE70 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_10675320`, at 0x10675320 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008944D8, 0x008944E8, 0x008944F0, 0x0089450C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

struct __attribute__((aligned(16))) Vec { float x, y, z, w; };
typedef float Row __attribute__((vector_size(16)));
struct Matrix { Row row0, row1, row2, row3; };
extern "C" Matrix g_10675320;

static inline Vec zero()
{
    Vec v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

struct Element {
    Matrix matrix;
    Vec a, b;
    int type, id, owner, count;
    bool active;
    void set(int t, int i) { type = t; id = i; }
    void init()
    {
        type = 0;
        id = -1;
        owner = -1;
        count = 0;
        active = true;
        matrix = g_10675320;
        a = zero();
        b = zero();
    }
};
struct List {
    char pad_0[8];
    int count;
    char pad_c[4];
    Element items[4];
    Element *add()
    {
        count++;
        Element *e = &items[count - 1];
        e->init();
        return e;
    }
    Element *first() { return count ? &items[0] : 0; }
};
struct State { char pad_0[0x28]; unsigned flags; void mark(unsigned m) { flags |= m; } };
struct ModelData { char pad_0[0x40]; char *bones; };
struct Moby { char pad_0[0x54]; ModelData *model; };
struct Self {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x10];
    int mode;
    char pad_2c[4];
    unsigned flags;
    char pad_34[0x1ac];
    State state;
    char pad_20c[0x94];
    int phase;
    char pad_2a4[0xc];
    List list;
};

extern "C" {
void sub_BFE70(Self *);
void sub_11230(Moby *, void *, float, float, float);
}

extern "C"
void sub_1AED30(Self *self)
{
    sub_BFE70(self);
    self->flags |= 8;
    self->state.mark(29);
    self->phase = 3;
    Element *e = self->list.first();
    if (e) {
        e->set(2, 1);
    } else {
        e = self->list.add();
        e->set(2, 1);
    }
    self->list.add()->set(2, 7);
    self->list.add()->set(2, 5);
    self->mode = 19;
    Moby *m = self->moby;
    sub_11230(m, m->model->bones + 64, 0.0f, 1.0f, 0.05f);
}
