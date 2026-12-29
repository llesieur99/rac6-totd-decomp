/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_189E8`: a routine of two calls and five branches.
 * * `sub_18BC0`: a routine of five calls and six branches.
 * * `sub_18D38`: a routine of four calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_189E8`
 * Address  : 0x000189E8
 * Extent   : 0x000189E8 .. 0x00018AB8 (208 bytes, 52 instructions)
 * Symbol   : `sub_18BC0`
 * Address  : 0x00018BC0
 * Extent   : 0x00018BC0 .. 0x00018D38 (376 bytes, 94 instructions)
 * Symbol   : `sub_18D38`
 * Address  : 0x00018D38
 * Extent   : 0x00018D38 .. 0x00018E68 (304 bytes, 76 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_119A0`, at 0x000119A0 (disc)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00888104, 0x00888108, 0x0088810C, 0x00888110,
 *            0x00888114, 0x00888118, 0x0088811C, 0x00888120,
 *            0x00888124 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_189E8.cpp
 *
 * The source of `sub_18BC0` and `sub_18D38` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Clip {
    char data[32];
};

struct Model {
    char pad_0[0x40];
    Clip *clips;
};

struct Moby {
    char pad_0[0x54];
    Model *model;
};

struct Actor {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x374];
    unsigned int mode;
};

struct Clock {
    char pad_0[0xB4];
    float now;
};

extern Clock g_10731D00;
extern char g_10731DA0[];
extern unsigned int g_106755B0;

/* The state a phase is in, since when, and whether it has just begun. */
struct State {
    unsigned int state;
    float time;
    bool entered;

    inline bool take()
    {
        bool old = entered;
        entered = false;
        return old;
    }
    inline void set(unsigned int next)
    {
        state = next;
        entered = true;
        time = g_10731D00.now;
    }
};

struct Phase {
    char pad_0[4];
    Moby *moby;
    char pad_8[8];
    Actor *actor;
    State state;
    unsigned int mode;
    float delay;
};

extern "C" bool sub_11330(Moby *);
extern "C" bool sub_14000(char *, float *, float);

extern "C" void sub_189E8(Phase *p)
{
    State *state = &p->state;
    switch (state->state) {
    case 0:
        if (p->actor->mode == 1 && sub_14000(g_10731DA0, &p->delay, 1.0f))
            state->set(1);
        break;
    case 1:
        if (sub_11330(p->moby))
            state->set(0);
        break;
    }
}

extern "C" int sub_119A0(Moby *);
extern "C" int sub_14A48(Actor *, int);
extern "C" void sub_11230(Moby *, const Clip *, float, float, float);

extern "C" void sub_18BC0(Phase *p, unsigned int mode)
{
    unsigned int next = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = next >> 1;
    p->delay = (float)(next >> 8) * (1.0f / 16777216.0f) * 3.0f + 3.0f;
    switch (mode) {
    case 0:
        if (sub_119A0(p->moby) != 1) {
            Actor *actor = p->actor;
            int clip = sub_14A48(actor, 1);
            if (clip != -1)
                sub_11230(actor->moby, &actor->moby->model->clips[clip], 0.0f, 1.0f, 0.25f);
        }
        break;
    case 1:
        if (sub_119A0(p->moby) != 28) {
            Actor *actor = p->actor;
            int clip = sub_14A48(actor, 28);
            if (clip == -1)
                sub_18BC0(p, 0);
            else
                sub_11230(actor->moby, &actor->moby->model->clips[clip], 0.0f, 1.0f, 0.25f);
        }
        break;
    }
}

extern "C" void sub_18D38(Phase *p)
{
    sub_189E8(p);
    State *state = &p->state;
    switch (state->state) {
    case 0: {
        if (state->take())
            sub_18BC0(p, p->mode);
        unsigned int mode = p->actor->mode;
        if (p->mode != mode) {
            p->mode = mode;
            sub_18BC0(p, mode);
        }
        break;
    }
    case 1:
        if (state->take()) {
            Actor *actor = p->actor;
            int clip = sub_14A48(actor, 63);
            if (clip != -1)
                sub_11230(actor->moby, &actor->moby->model->clips[clip], 0.0f, 1.0f, 0.2f);
        }
        break;
    }
}
