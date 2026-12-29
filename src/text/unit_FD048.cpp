/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_FD048`: a routine of two calls.
 * * `sub_FD0C8`: a routine of ten calls and nine branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_FD048`
 * Address  : 0x000FD048
 * Extent   : 0x000FD048 .. 0x000FD0C4 (124 bytes, 31 instructions)
 * Symbol   : `sub_FD0C8`
 * Address  : 0x000FD0C8 (disc)
 * Extent   : 0x000FD0C8 .. 0x000FD350 (648 bytes, 162 instructions)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_133E0`, at 0x000133E0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_10BC0`, at 0x00010BC0 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891010, 0x00891014, 0x00891018 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_FD048.cpp
 *
 * The source of `sub_FD0C8` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Moby {
    char pad_0[0x10];
    Vec turn;
};

struct Effect {
    Moby *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[16];
    unsigned short f_78;
    char pad_7a[6];
} __attribute__((aligned(16)));

struct EffectKey {
    unsigned int value;
};

struct Body {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void leave(float);
    char pad_4[0x10];
    Moby *moby;
};

struct Phase {
    char pad_0[0x10];
    Body *body;
    int state;
    int last;
    float delay;
    unsigned int count;
};

extern char g_10731DA0[];

extern "C" void sub_11070(EffectKey *, Effect *);
extern "C" void sub_137E0(Effect *, int);

extern "C" void sub_FD048(Phase *p, unsigned int n)
{
    Effect effect;
    EffectKey key;
    sub_137E0(&effect, 22);
    effect.f_78 = n;
    effect.moby = p->body->moby;
    effect.f_64 = 1;
    sub_11070(&key, &effect);
}

extern "C" void sub_133E0(Phase *);
extern "C" bool sub_14000(char *, float *, float);
extern "C" void sub_10BC0(void *, Vec *, float);
extern "C" int sub_10DC0(Moby *);
extern "C" bool sub_11330(Moby *);

extern "C" void sub_FD0C8(Phase *p)
{
    Effect effect;
    EffectKey key;
    sub_133E0(p);
    switch (p->state) {
    case 1:
        if (sub_10DC0(p->body->moby) != p->last || sub_11330(p->body->moby)) {
            unsigned int n = p->count;
            p->delay = 1.0f;
            p->state = 2;
            p->count = n + 1;
            sub_FD048(p, n);
            sub_137E0(&effect, 22);
            effect.moby = p->body->moby;
            effect.f_64 = 1;
            sub_11070(&key, &effect);
        }
        break;
    case 2: {
        if (sub_14000(g_10731DA0, &p->delay, 1.0f)) {
            unsigned int n = p->count;
            p->count = n + 1;
            sub_FD048(p, n);
            if (p->count <= 2)
                p->delay = 1.0f;
            else
                p->state = 3;
        }
        for (unsigned int i = 0; i < p->count; i++) {
            Vec turn = p->body->moby->turn;
            sub_10BC0(&effect, &turn, i * 2.0943952f);
        }
        break;
    }
    case 3:
        p->body->leave(1.0f);
        break;
    }
}
