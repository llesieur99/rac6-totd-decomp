/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 22 calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_4E4C8`
 * Address  : 0x0004E4C8 (disc)
 * Extent   : 0x0004E4C8 .. 0x0004E8F0 (1064 bytes, 266 instructions)
 * Callee   : `sub_13C40`, at 0x00013C40 (disc)
 * Callee   : `sub_10A40`, at 0x00010A40 (disc)
 * Callee   : `sub_10500`, at 0x00010500 (disc)
 * Callee   : `sub_13850`, at 0x00013850 (disc)
 * Callee   : `sub_10340`, at 0x00010340 (disc)
 * Callee   : `sub_12F00`, at 0x00012F00 (disc)
 * Callee   : `sub_10DB0`, at 0x00010DB0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_106EE894`, at 0x106EE894 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A144, 0x0088A154, 0x0088A164, 0x0088A168, 0x0088A174,
 *            0x0088A188, 0x0088A18C, 0x0088A190, 0x0088A194, 0x0088A198,
 *            0x0088A19C, 0x0088A1A0, 0x0088A1A4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_4E4C8.cpp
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

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;

struct Unit {
    char pad_0[0x6A0];
    Vec f_6a0;
    Vec f_6b0;
};

struct Entry {
    char pad_0[0x40];
    struct Unit *unit;
    char pad_44[0x20];
    unsigned int id;
    char pad_68[0x118];
};

struct EntryPool {
    struct Entry *entries;
    char pad_4[12];
    unsigned int last;
};

struct GlobalState {
    char pad_0[0xA0];
    float f_a0;
};

extern struct EntryPool g_1064FC80;
extern struct GlobalState g_10731D00;
extern unsigned int g_106755B0;
extern int g_106EE894;

extern "C" void sub_13C40(void);
extern "C" void sub_10A40(int);
extern "C" void sub_10500(unsigned int);
extern "C" void *sub_13850(void *, int);
extern "C" void sub_10340(void *);
extern "C" void sub_12F00(const Vec *, const Vec *, float, float, int);
extern "C" void sub_10DB0(const Vec *, float, float, float);

static inline float rand_unit(float scale)
{
    unsigned int v = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = v >> 1;
    return scale * ((float)(v >> 8) * 5.9604644775390625e-8f);
}

static inline struct Entry *lookup(unsigned int id)
{
    unsigned int index = id & 0xFFFF;
    if (index <= g_1064FC80.last) {
        struct Entry *e = &g_1064FC80.entries[index];
        unsigned int v = e->id;
        int diff = (int)((v - id) | (id - v)) >> 31;
        return (struct Entry *)((unsigned int)e & ~diff);
    }
    return 0;
}

extern "C" void sub_4E4C8(unsigned int id)
{
    struct Entry *e = lookup(id);
    if (!e || !e->unit)
        return;
    struct Unit *u = e->unit;
    sub_13C40();
    sub_10A40(9);
    float scale = g_10731D00.f_a0;
    Vec a = u->f_6a0;
    Vec b = u->f_6b0;
    float s = rand_unit(scale) * 0.4f + 0.2f;
    sub_10500(0xFF6000FFu);
    sub_10340(sub_13850(&g_106EE894, 51));
    sub_12F00(&a, &b, s, s, 0);
    sub_10500(0xFFFFFFFFu);
    float s2 = rand_unit(scale) * 0.09f + 0.1f;
    sub_12F00(&a, &b, s2, s2, 0);
    float s3 = rand_unit(scale) * 0.4f + 0.2f;
    sub_10500(0xFF6000FFu);
    sub_10340(sub_13850(&g_106EE894, 65));
    sub_12F00(&a, &b, s3, s3, 0);
    sub_10500(0xFF6000FFu);
    sub_10340(sub_13850(&g_106EE894, 9));
    float s4 = s3 * 3.3f;
    sub_10DB0(&a, 0.0f, s4, s4);
    sub_10340(sub_13850(&g_106EE894, 41));
    float s5 = (rand_unit(scale) * 0.4f + 0.2f) * 3.3f;
    float a5 = rand_unit(scale) * 3.1415927410125732f;
    sub_10DB0(&a, a5, s5, s5);
    sub_10340(sub_13850(&g_106EE894, 21));
    float s6 = (rand_unit(scale) * 0.4f + 0.2f) * (3.3f * 3.3f);
    float a6 = rand_unit(scale) * 3.1415927410125732f;
    sub_10DB0(&a, a6, s6, s6);
}
