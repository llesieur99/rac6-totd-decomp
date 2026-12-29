/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_13F2A8`
 * Address  : 0x0013F2A8 (disc)
 * Extent   : 0x0013F2A8 .. 0x0013F3E8 (320 bytes, 80 instructions)
 * Callee   : `sub_1B05A0`, at 0x001B05A0 (disc)
 * Callee   : `sub_111F0`, at 0x000111F0 (disc)
 * Callee   : `sub_1B0400`, at 0x001B0400 (disc)
 * Callee   : `sub_1B2388`, at 0x001B2388 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008923A4, 0x008923A8, 0x008923AC, 0x008923B0, 0x008923B4,
 *            0x008923B8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_13F2A8.cpp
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

typedef struct Unit Unit;

typedef struct {
    char pad_0[0x10];
    Unit *unit;
    char pad_14[0x14];
    bool started;
} Action;

extern unsigned int g_106755B0;
extern struct Settings {
    char pad_0[0x430];
    float volume;
} g_101B9EE8;
extern "C" void sub_1B05A0(Unit *);
extern "C" float sub_111F0(Action *);
extern "C" void sub_1B0400(Unit *, int *);
extern "C" void sub_1B2388(Unit *, float, float, int);

/* The next random number, from 0 up to 1. */
static inline float random_unit(void)
{
    unsigned int v = g_106755B0 * 0x343FD + 0x269EC3;
    g_106755B0 = v >> 1;
    return (float)(v >> 8) * 5.9604645e-08f;
}

static inline float mix(float low, float high, float t)
{
    return t * (high - low) + low;
}

extern "C" void sub_13F2A8(Action *a)
{
    Unit *u = a->unit;
    if (u)
        sub_1B05A0(u);
    if (!a->started && sub_111F0(a) > 0.0f) {
        if (u) {
            int id = 0;
            float t = random_unit();
            sub_1B0400(u, &id);
            sub_1B2388(u, mix(13.0f, 10.0f, t), g_101B9EE8.volume, id);
        }
        a->started = 1;
    }
}
