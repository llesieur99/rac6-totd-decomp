/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_19EA8`: a routine of three calls and three branches.
 * * `sub_19FA8`: a routine of five calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_19EA8`
 * Address  : 0x00019EA8
 * Extent   : 0x00019EA8 .. 0x00019FA8 (256 bytes, 64 instructions)
 * Symbol   : `sub_19FA8`
 * Address  : 0x00019FA8
 * Extent   : 0x00019FA8 .. 0x0001A0C0 (280 bytes, 70 instructions)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888144, 0x0088814C, 0x00888150, 0x00888168 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_19EA8.cpp
 *
 * The source of `sub_19EA8` and `sub_19FA8` is by cadelass, who wrote it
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

struct Entry {
    char data[32];
};

struct Anim {
    char pad_0[0x40];
    struct Entry *f_40;
};

struct Actor {
    char pad_0[0x54];
    struct Anim *f_54;
};

struct Owner {
    char pad_0[0x14];
    struct Actor *f_14;
};

struct Timer {
    int state;
    float time;
    unsigned char flag;
};

struct Object {
    char pad_0[0x10];
    struct Owner *f_10;
    struct Timer timer;
    int f_20;
    char pad_24[0x70 - 0x24];
    float f_70;
};

extern struct Clock g_10731D00;

extern "C" int sub_14A48(struct Owner *, int);

extern "C" void sub_11230(struct Actor *, struct Entry *, float, float, float);

extern "C" void sub_103E0(int *, int);

extern "C" void sub_19EA8(struct Object *p0)
{
    struct Timer *t = &p0->timer;

    switch (t->state) {
    case 0: {
        float rem = p0->f_70 - (g_10731D00.f_b4 - t->time);
        if (rem < 1.0f) {
            struct Owner *o = p0->f_10;
            int idx = sub_14A48(o, 1);
            if (idx != -1)
                sub_11230(o->f_14, &o->f_14->f_54->f_40[idx], 0.0f, 1.0f, rem);
            t->flag = t->state = 1;
            t->time = g_10731D00.f_b4;
            sub_103E0(&p0->f_20, 0);
        }
        break;
    }
    }
}

struct Object_19FA8 {
    char pad_0[0x10];
    struct Owner *f_10;
    struct Timer timer;
    unsigned int f_20;
};

struct Key {
    unsigned int f_0;
    char pad_4[12];
};

struct Request {
    struct Actor *f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f;
};

extern "C" void sub_137E0(struct Request *, int);

extern "C" void sub_11070(struct Key *, struct Request *);

extern "C" void sub_19FA8(struct Object_19FA8 *p0)
{
    struct Timer *t;

    sub_19EA8((struct Object *)p0);
    t = &p0->timer;
    if (t->state == 0) {
        unsigned char old = t->flag;
        t->flag = 0;
        if (old) {
            struct Owner *o = p0->f_10;
            int idx = sub_14A48(o, 58);
            struct Key res;
            struct Request req;
            struct Owner *q;

            if (idx != -1)
                sub_11230(o->f_14, &o->f_14->f_54->f_40[idx], 0.0f, 1.0f, 0.05f);
            q = p0->f_10;
            sub_137E0(&req, 62);
            req.f_7e = 1;
            req.f_0 = q->f_14;
            req.f_64 = 1;
            sub_11070(&res, &req);
            p0->f_20 = res.f_0;
        }
    }
}
