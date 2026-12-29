/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_1F9D8`: a routine of three calls and five branches.
 * * `sub_1FE38`: a routine of 12 calls and 11 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1F9D8`
 * Address  : 0x0001F9D8
 * Extent   : 0x0001F9D8 .. 0x0001FB18 (320 bytes, 80 instructions)
 * Symbol   : `sub_1FE38`
 * Address  : 0x0001FE38
 * Extent   : 0x0001FE38 .. 0x00020228 (1008 bytes, 252 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_D0A28`, at 0x000D0A28 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_D2848`, at 0x000D2848 (disc)
 * Callee   : `sub_D0AE0`, at 0x000D0AE0 (disc)
 * Callee   : `sub_D0430`, at 0x000D0430 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888370, 0x0088837C, 0x00888388, 0x0088838C, 0x00888390,
 *            0x0088839C, 0x008883A0, 0x008883A4, 0x008883A8, 0x008883AC,
 *            0x008883B0, 0x008883B4, 0x008883B8, 0x008883BC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_1F9D8.cpp
 *
 * The source of `sub_1F9D8` and `sub_1FE38` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Clock {
    char pad_0[0xb4];
    float f_b4;
};

struct Timer {
    int state;
    float time;
    unsigned char flag;
};

struct Body {
    char pad_0[0x200];
    float f_200;
};

struct Owner {
    char pad_0[0x388];
    struct Body *f_388;
};

struct Object {
    char pad_0[4];
    void *f_4;
    char pad_8[8];
    struct Owner *f_10;
    char pad_14[0x90];
    struct Timer timer;
};

extern struct Clock g_10731D00;

extern "C" unsigned char sub_11330(void *);

extern "C" unsigned char sub_CFB48(char *);

static inline void change(struct Timer *t, int state)
{
    t->state = state;
    t->flag = 1;
    t->time = g_10731D00.f_b4;
}

extern "C" void sub_1F9D8(struct Object *p0)
{
    struct Timer *t = &p0->timer;

    switch (t->state) {
    case 0:
        change(t, 1);
        break;
    case 1:
        if (sub_11330(p0->f_4))
            change(t, 2);
        break;
    case 2:
        if (sub_CFB48((char *)p0 + 0x20))
            change(t, 3);
        break;
    case 3:
        if (p0->f_10->f_388->f_200 > 0.0f)
            change(t, 4);
        break;
    case 4:
        if (sub_11330(p0->f_4))
            change(t, 5);
        break;
    }
}

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;

typedef struct { float x, y, z; } Triple;

typedef struct { char data[32]; } Clip;

typedef struct {
    char pad_0[0x40];
    Clip *clips;
} Model;

typedef struct {
    Vec row[4];
    char pad_40[0x14];
    Model *model;
} Entry;

typedef struct {
    char pad_0[0x1c4];
    Triple f_1c4;
    float f_1d0;
    char pad_1d4[0x40];
    float f_214;
    float f_218;
} Body_1FE38;

typedef struct {
    char pad_0[0x14];
    Entry *moby;
    char pad_18[0x370];
    Body_1FE38 *f_388;
} Owner_1FE38;

typedef struct {
    char pad_0[0x40];
    int f_40;
} Part;

typedef struct {
    unsigned state;
    float time;
    unsigned char flag;
} Timer_1FE38;

typedef struct {
    char pad_0[4];
    Entry *f_4;
    char pad_8[8];
    Owner_1FE38 *f_10;
    char pad_14[0xc];
    Part part;
    char pad_64[0x3c];
    unsigned f_a0;
    Timer_1FE38 timer;
    Vec f_b0;
    int f_c0;
    int f_c4;
    float f_c8;
    float f_cc;
    float f_d0;
} Object_1FE38;

typedef struct {
    Entry *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x16];
    unsigned char f_7e;
    unsigned char f_7f;
} Effect;

typedef struct { unsigned value; } EffectKey;

extern "C" void sub_103E0(unsigned *, int);

extern "C" void sub_D0A28(Part *);

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" float sub_12B60(Entry *);

extern "C" void sub_D2848(Body_1FE38 *, Vec *, const Vec *, int);

extern "C" void sub_D0AE0(Part *, Body_1FE38 *, float, float, float);

extern "C" void sub_D0430(Part *);

extern "C" void sub_137E0(Effect *, int);

extern "C" void sub_11070(EffectKey *, Effect *);

static inline Vec scale_add(Vec a, float s, const Vec *b)
{
    Vec r;
    r.x = s * a.x + b->x;
    r.y = s * a.y + b->y;
    r.z = s * a.z + b->z;
    r.w = s * a.w + b->w;
    return r;
}

extern "C" void sub_1FE38(Object_1FE38 *p0)
{
    sub_1F9D8((struct Object *)p0);

    Timer_1FE38 *t = &p0->timer;
    Effect req;
    Vec tmp;
    EffectKey res;

    switch (t->state) {
    case 1: {
        int flag = t->flag;
        t->flag = 0;
        if (flag) {
            sub_11230(p0->f_4, &p0->f_4->model->clips[6], 0.0f, 1.0f, 0.2f);
            Body_1FE38 *body = p0->f_10->f_388;
            body->f_214 = 0.0f;
            body->f_218 = 0.0f;
            Triple *to = &body->f_1c4;
            to->x = 15.0f;
            to->y = 20.0f;
            to->z = 10.0f;
            p0->f_b0 = scale_add(p0->f_4->row[1], 0.25f, &p0->f_4->row[3]);
            Owner_1FE38 *owner = p0->f_10;
            sub_137E0(&req, 62);
            req.f_7e = 1;
            req.moby = owner->moby;
            req.f_64 = 1;
            sub_11070(&res, &req);
            p0->f_a0 = res.value;
        }
        float v = sub_12B60(p0->f_4);
        if (v > 13.0f && v < 18.0f) {
            Body_1FE38 *body = p0->f_10->f_388;
            tmp = p0->f_4->row[2];
            sub_D2848(body, &p0->f_b0, &tmp, 0);
        }
        break;
    }
    case 2: {
        int flag = t->flag;
        t->flag = 0;
        if (flag) {
            Part *part = &p0->part;
            sub_11230(p0->f_4, &p0->f_4->model->clips[5], 0.0f, 1.0f, 0.5f);
            Body_1FE38 *body = p0->f_10->f_388;
            body->f_214 = 0.0f;
            body->f_218 = 0.0f;
            Triple *to = &body->f_1c4;
            float x = p0->f_cc, y = p0->f_d0, z = p0->f_c8;
            to->x = x;
            to->y = y;
            to->z = z;
            body->f_1d0 = 0.0f;
            sub_D0AE0(part, p0->f_10->f_388, 0.0f, 1.0f, 0.05f);
            part->f_40 = p0->f_c0;
            sub_D0430(part);
        }
        sub_D0A28(&p0->part);
        break;
    }
    case 3: {
        int flag = t->flag;
        t->flag = 0;
        if (flag) {
            Body_1FE38 *body = p0->f_10->f_388;
            body->f_214 = -40.0f;
            body->f_218 = -40.0f;
            sub_11230(p0->f_4, &p0->f_4->model->clips[7], 0.0f, 1.0f, 0.25f);
        }
        break;
    }
    case 4: {
        int flag = t->flag;
        t->flag = 0;
        if (flag)
            sub_103E0(&p0->f_a0, 0);
        break;
    }
    }
}
