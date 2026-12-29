/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and eight branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_F7108`
 * Address  : 0x000F7108 (disc)
 * Extent   : 0x000F7108 .. 0x000F7230 (296 bytes, 74 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890E6C (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_F7108.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_F7108_state {
    unsigned int step;
    float time;
    unsigned char first;
};

struct sub_F7108_body {
    char pad_0[0x258];
    char handle[4];
};

struct sub_F7108_s0 {
    char pad_0[4];
    void *f_4;
    char pad_8[8];
    struct sub_F7108_body *body;
    struct sub_F7108_state state;
};

struct sub_F7108_tuning {
    char pad_0[0xB4];
    float f_b4;
};

extern struct sub_F7108_tuning g_10731D00[];
extern "C" int sub_10DC0(void *);
extern "C" bool sub_11330(void *);
extern "C" bool sub_11190(void *);

static inline void enter(struct sub_F7108_state *state, int step)
{
    state->step = step;
    state->first = 1;
    state->time = g_10731D00->f_b4;
}

static inline int busy(void *handle)
{
    return handle && sub_11190(handle);
}

extern "C" void sub_F7108(struct sub_F7108_s0 *p0)
{
    struct sub_F7108_state *state = &p0->state;
    switch (state->step) {
    case 0:
        if (sub_10DC0(p0->f_4) == 3 && sub_11330(p0->f_4))
            enter(state, 1);
        break;
    case 1:
        if (!busy(p0->body->handle))
            enter(state, 2);
        break;
    case 2:
        if (sub_11330(p0->f_4))
            enter(state, 3);
        break;
    }
}
