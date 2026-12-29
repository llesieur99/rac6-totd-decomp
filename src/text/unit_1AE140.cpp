/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1AE140`
 * Address  : 0x001AE140 (disc)
 * Extent   : 0x001AE140 .. 0x001AE1BC (124 bytes, 31 instructions)
 * Symbol   : `sub_1AE1C0`
 * Address  : 0x001AE1C0 (disc)
 * Extent   : 0x001AE1C0 .. 0x001AE350 (400 bytes, 100 instructions)
 * Callee   : `sub_10630`, at 0x00010630 (disc)
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_11D00`, at 0x00011D00 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Callee   : `sub_13DE0`, at 0x00013DE0 (disc)
 * Global   : `g_10675410`, at 0x10675410 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008944DC, 0x008944E0, 0x008944E4, 0x008944E8, 0x008944EC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The two were matched on the European disc, BCES00052 v01.00, and have
 * the disc's addresses here; the gate has not been run on them on the
 * US disc.
 * The names, the types and the layouts are inferences.
 */

struct __attribute__((aligned(16))) Vec { float x, y, z, w; };
struct ModelData {
    char pad_0[0x48];
    unsigned int f_48, f_4c;
    char pad_50[0x18];
    unsigned int count;
};
struct Moby {
    char pad_0[0x30];
    Vec position;
    char pad_40[0x10];
    unsigned short kind;
    char pad_52[2];
    ModelData *model;
    char pad_58[0x28];
    unsigned int f_80, f_84, f_88;
    char pad_8c[0xc];
    unsigned int f_98;
    char pad_9c[0x34];
    float scale;
};
struct Event { char pad_0[8]; int owner; };
struct Request {
    Vec unused;
    int f_10;
    float f_14;
    int f_18;
    int f_1c;
    int f_20;
    int f_24;
    int f_28;
    float f_2c, f_30, f_34, f_38, f_3c;
};
struct Self {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x50];
    Event event;
    char pad_74[0x626];
    bool armed;
};

extern Vec g_10675410;
extern "C" int sub_11D00(Moby *,Vec,float,Vec,unsigned,unsigned,int,unsigned,bool,float,int);
extern "C"
void sub_1AE140(Self *p)
{
    Vec v = g_10675410;
    v.y = 10.0f;
    sub_11D00(p->moby,v,10.0f,p->moby->position,32,p->moby->model->count,-1,0,true,-1.0f,0);
}


extern "C" {
void sub_13DE0(Event *, Request *, int);
void sub_10630(Moby *, int);
void sub_10770(unsigned int, unsigned int, unsigned int);
void sub_12980(unsigned int, unsigned int, unsigned int, unsigned int,
               Moby *, Vec *, float, unsigned int);
void sub_13960(Moby *);
}

static inline void refresh(Moby *m)
{
    if (m->kind != 0xffff) {
        sub_10770(m->f_80, m->f_84, m->f_88);
        ModelData *model = m->model;
        sub_12980(m->f_80, model->f_48, m->f_88, model->f_4c, m, &m->position,
                  m->scale, m->f_98);
    }
}

static inline void post(Event *e, Request *r)
{
    e->owner = -1;
    sub_13DE0(e, r, 758);
}

extern "C"
void sub_1AE1C0(Self *self, int id)
{
    switch (id) {
    case 481:
    case 709:
        if (self->armed) {
            Request r;
            r.f_10 = 1;
            r.f_14 = 0.0f;
            r.f_18 = 0;
            r.f_1c = 0;
            r.f_20 = -1;
            r.f_24 = -1;
            r.f_2c = 1.0f;
            r.f_30 = 1.0f;
            r.f_34 = 1.0f;
            r.f_38 = 10.0f;
            r.f_3c = 5.0f;
            post(&self->event, &r);
            self->armed = false;
            sub_10630(self->moby, 0);
            refresh(self->moby);
            sub_13960(self->moby);
        }
        break;
    case 408:
        sub_1AE140(self);
        break;
    }
}
