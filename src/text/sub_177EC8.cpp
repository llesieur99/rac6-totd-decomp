/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and eight branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_177EC8`
 * Address  : 0x00177EC8 (disc)
 * Extent   : 0x00177EC8 .. 0x00178050 (392 bytes, 98 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_CF588`, at 0x000CF588 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893030, 0x00893034, 0x00893038, 0x0089303C, 0x00893040,
 *            0x00893044, 0x00893048 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_177EC8.cpp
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
    unsigned int index;
    float start;
    unsigned char fresh;
} Phase;

typedef struct {
    char pad0[0xB4];
    float now;
} Clock;

typedef struct {
    char pad0[4];
    void *entry;
    char pad8[0x18];
    char flight[0x84];
    Phase phase;
} Shot;

extern Clock g_10731D00;
extern "C" float sub_12B60(void *);
extern "C" unsigned char sub_CF588(void *);

static inline void change(Phase *p, unsigned int index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

extern "C" void sub_177EC8(Shot *s)
{
    Phase *p = &s->phase;
    switch (p->index) {
    case 0:
        break;
    case 1:
        if (sub_12B60(s->entry) > 74.0f)
            change(p, 5);
        break;
    case 5:
        if (sub_CF588(s->flight))
            change(p, 6);
        break;
    case 6:
        if (sub_12B60(s->entry) > 200.0f)
            change(p, 7);
        break;
    case 7:
        if (sub_12B60(s->entry) > 199.0f)
            change(p, 8);
        break;
    case 2:
        if (sub_12B60(s->entry) > 199.0f)
            change(p, 9);
        break;
    case 3:
        if (sub_12B60(s->entry) > 141.0f)
            change(p, 10);
        break;
    case 4:
        if (sub_12B60(s->entry) > 170.0f)
            change(p, 11);
        break;
    }
}
