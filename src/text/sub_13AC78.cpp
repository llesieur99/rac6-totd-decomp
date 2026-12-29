/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_13AC78`
 * Address  : 0x0013AC78 (disc)
 * Extent   : 0x0013AC78 .. 0x0013AEF8 (640 bytes, 160 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089222C, 0x00892238, 0x0089223C, 0x00892240, 0x00892244,
 *            0x00892248, 0x0089224C, 0x00892250, 0x00892254, 0x00892258,
 *            0x0089225C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_13AC78.cpp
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

struct sub_13AC78_phase {
    unsigned int index;
    float start;
    unsigned char fresh;
};
struct sub_13AC78_clock {
    char pad_0[0xB4];
    float now;
};
struct sub_13AC78_model {
    char pad_0[0x40];
    char *clips;
};
struct sub_13AC78_entry {
    char pad_0[0x54];
    struct sub_13AC78_model *model;
};
struct sub_13AC78_unit {
    char pad_0[0x14];
    struct sub_13AC78_entry *entry;
};
struct sub_13AC78_s0 {
    char pad_0[0x10];
    struct sub_13AC78_unit *unit;
    char pad_14[0x70 - 0x14];
    struct sub_13AC78_phase phase;
    float timer;
};

extern unsigned int g_106755B0;
extern struct sub_13AC78_clock g_10731D00;
extern char g_10731DA0[];
extern "C" void sub_11230(struct sub_13AC78_entry *, char *, float, float, float);
extern "C" unsigned char sub_14000(char *, float *, float);

static inline float rand_range(float lo, float hi)
{
    unsigned int next = g_106755B0 * 0x343FD + 0x269EC3;
    g_106755B0 = next >> 1;
    return (float)(next >> 8) * 5.9604645e-08f * (hi - lo) + lo;
}

extern "C" void sub_13AC78(struct sub_13AC78_s0 *p0)
{
    struct sub_13AC78_phase *ph = &p0->phase;
    unsigned char fresh = ph->fresh;
    ph->fresh = 0;
    if (fresh) {
        if (rand_range(0.0f, 1.0f) < 0.7f) {
            struct sub_13AC78_entry *e = p0->unit->entry;
            sub_11230(e, e->model->clips + 0x20, 0.0f, 1.0f, 0.1f);
        } else {
            struct sub_13AC78_entry *e = p0->unit->entry;
            sub_11230(e, e->model->clips + 0x40, 0.0f, 1.0f, 0.1f);
        }
        p0->timer = rand_range(0.4f, 0.5f);
    }
    if (sub_14000(g_10731DA0, &p0->timer, 1.0f)) {
        if (rand_range(0.0f, 1.0f) < 0.2f) {
            ph->index = 1;
            ph->fresh = 1;
            ph->start = g_10731D00.now;
        } else {
            ph->index = 0;
            ph->fresh = 1;
            ph->start = g_10731D00.now;
        }
    }
}
