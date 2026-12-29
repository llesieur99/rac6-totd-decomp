/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_13D108`
 * Address  : 0x0013D108 (disc)
 * Extent   : 0x0013D108 .. 0x0013D260 (344 bytes, 86 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008922D4, 0x008922E0, 0x008922E8, 0x008922EC, 0x008922F8,
 *            0x00892300, 0x00892304, 0x00892308 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_13D108.cpp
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

typedef struct {
    int kind;
    float time;
    bool armed;
} Mode;

typedef struct {
    char pad_0[0x70];
    Mode mode;
    float timer;
} Action;

extern unsigned int g_106755B0;
extern struct Clock {
    char pad_0[0xB4];
    float now;
} g_10731D00;
extern char g_10731DA0[];
extern "C" unsigned char sub_14000(void *, float *, float);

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

extern "C" void sub_13D108(Action *a)
{
    Mode *m = &a->mode;
    bool armed = m->armed;
    m->armed = 0;
    if (armed)
        a->timer = mix(0.25f, 0.35f, random_unit());
    if (sub_14000(g_10731DA0, &a->timer, 1.0f)) {
        if (mix(0.0f, 1.0f, random_unit()) < 0.2f) {
            m->kind = 1;
            m->armed = 1;
            m->time = g_10731D00.now;
        } else {
            m->kind = 0;
            m->armed = 1;
            m->time = g_10731D00.now;
        }
    }
}
