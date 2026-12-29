/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1ADF80`
 * Address  : 0x001ADF80 (disc)
 * Extent   : 0x001ADF80 .. 0x001ADF90 (16 bytes, 4 instructions)
 * Symbol   : `sub_1AE8C0`
 * Address  : 0x001AE8C0 (disc)
 * Extent   : 0x001AE8C0 .. 0x001AEA88 (456 bytes, 114 instructions)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_11950`, at 0x00011950 (disc)
 * Callee   : `sub_13100`, at 0x00013100 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_101BA314`, at 0x101BA314 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008944BC, 0x00894504 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections -frename-registers -fno-strict-aliasing -fno-rtti
 *
 * `sub_1AE8C0` was matched on the European disc, BCES00052 v01.00, and has
 * the disc's address here.  `sub_1ADF80` matched the disc in a file of its
 * own; the two were matched together on the European disc, and the gate
 * has not been run on this file on the US disc.
 * The names, the types and the layouts are inferences.
 */

struct __attribute__((aligned(16))) Vec { float x, y, z, w; };
struct Body {
    char pad_0[0x79];
    unsigned char b;
};
struct ModelData {
    char pad_0[0x68];
    int parts;
};
struct Moby {
    char pad_0[0x20];
    Vec forward;
    char pad_30[0x20];
    unsigned short kind;
    char pad_52[2];
    ModelData *model;
    char pad_58[0x28];
    Body *body;
    int f_84;
    Body *shadow;
    char pad_8c[0x54];
    float f_e0;
    float heading;
    char pad_e8[0x30];
    unsigned long long mask;
};

struct Self {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void reset(void *);
    char pad_4[0x10];
    Moby *moby;
    char pad_18[0x110];
    float f_128;
    char pad_12c[0x544];
    int f_670;
    float f_674;
    char pad_678[8];
    float f_680;
    char pad_684[4];
    int f_688;
    char pad_68c[4];
    int f_690;
    char pad_694[5];
    unsigned char f_699;
    bool active;
};

extern "C" float sub_1ADF80(Self *self)
{
    return (self->f_128 * 0.03125f);
}


extern "C" {
extern char g_101BA314[];
void sub_116A0(Moby *, int);
void sub_10350(Body *, Body *);
float sub_13100(float, float);
void sub_11950(Moby *, float *);
void sub_13960(Moby *);
}

extern "C"
void sub_1AE8C0(Self *self)
{
    self->reset(g_101BA314);
    self->f_670 = 0;
    self->f_674 = 0.0f;
    self->f_688 = 0;
    if (self->active) {
        sub_116A0(self->moby, 0);
        Moby *m = self->moby;
        if (m->kind != 0xffff) {
            Body *body = m->body;
            Body *shadow = m->shadow;
            sub_10350(body, shadow);
            if (body)
                body->b &= ~8;
            if (shadow)
                shadow->b &= ~8;
        }
    }
    Vec forward = self->moby->forward;
    self->moby->heading = sub_13100(forward.x, forward.z);
    sub_11950(self->moby, &self->moby->f_e0);
    sub_13960(self->moby);
    float elapsed = sub_1ADF80(self);
    self->f_699 = 31;
    self->f_690 = 0;
    self->f_680 = self->f_128 - elapsed;
    Moby *m = self->moby;
    unsigned long long bits = ((1ULL << m->model->parts) - 1) << 1;
    m->mask |= bits;
}
