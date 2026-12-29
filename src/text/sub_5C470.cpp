/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5C470`
 * Address  : 0x0005C470 (disc)
 * Extent   : 0x0005C470 .. 0x0005C4F0 (128 bytes, 32 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A4A0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_5C470.cpp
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

struct sub_5C470_state {
    int active;
    float time;
    unsigned char first;
};

struct Owner { char pad[20]; void *obj; };
struct sub_5C470_s0 {
    char pad[16]; struct Owner *owner;
    struct sub_5C470_state state;
};

struct sub_5C470_tuning {
    char pad_0[0xB4];
    float f_b4;
};

extern struct sub_5C470_tuning g_10731D00[];
extern "C" bool sub_11330(void *);

extern "C" void sub_5C470(struct sub_5C470_s0 *p0)
{
    struct sub_5C470_state *state = &p0->state;
    if (!state->active) {
        if (sub_11330(p0->owner->obj)) {
            state->active = 1;
            state->first = 1;
            state->time = g_10731D00->f_b4;
        }
    }
}
