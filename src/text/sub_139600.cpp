/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_139600`
 * Address  : 0x00139600 (disc)
 * Extent   : 0x00139600 .. 0x00139768 (360 bytes, 90 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089219C, 0x008921AC, 0x008921B0, 0x008921B4, 0x008921B8,
 *            0x008921BC, 0x008921C0, 0x008921C4, 0x008921C8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_139600.cpp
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

struct sub_139600_phase {
    unsigned int index;
    float start;
    unsigned char fresh;
};
struct sub_139600_rng {
    unsigned int f_0;
};
struct sub_139600_clock {
    char pad_0[0xB4];
    float now;
};
struct sub_139600_model {
    char pad_0[0x40];
    char *clips;
};
struct sub_139600_entry {
    char pad_0[0x54];
    struct sub_139600_model *model;
};
struct sub_139600_unit {
    char pad_0[0x14];
    struct sub_139600_entry *entry;
};
struct sub_139600_s0 {
    char pad_0[0x10];
    struct sub_139600_unit *unit;
    char pad_14[0x24 - 0x14];
    struct sub_139600_phase phase;
    float f_30;
    unsigned char f_34;
};

extern struct sub_139600_rng g_106755B0[];
extern struct sub_139600_clock g_10731D00[];
extern char g_10731DA0[];
extern "C" void sub_11230(struct sub_139600_entry *, char *, float, float, float);
extern "C" unsigned char sub_14000(char *, float *, float);

extern "C" void sub_139600(struct sub_139600_s0 *p0)
{
    struct sub_139600_phase *q0 = &p0->phase;
    float *q1 = &p0->f_30;
    unsigned char v0 = q0->fresh;
    q0->fresh = 0;
    if (v0 != 0) {
        struct sub_139600_entry *v2 = p0->unit->entry;
        sub_11230(v2, v2->model->clips + 0x80, 0.0f, 1.0f, 0.1f);
        p0->f_30 = 0.25f;
    } else {
        if (sub_14000(g_10731DA0, q1, 1.0f)) {
            unsigned int v5 = g_106755B0->f_0;
            unsigned int next = (v5 * 0x343FD) + 0x269EC3;
            g_106755B0->f_0 = next >> 1;
            if (!p0->f_34 && ((float)(next >> 8) * 5.9604645e-08f + 0.0f) < 0.45f) {
                q0->index = 1;
                q0->fresh = 1;
                q0->start = g_10731D00->now;
            } else {
                q0->index = 2;
                q0->fresh = 1;
                q0->start = g_10731D00->now;
            }
        }
    }
}
