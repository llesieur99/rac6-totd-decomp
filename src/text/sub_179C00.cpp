/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_179C00`
 * Address  : 0x00179C00 (disc)
 * Extent   : 0x00179C00 .. 0x00179D78 (376 bytes, 94 instructions)
 * Callee   : `sub_11B00`, at 0x00011B00 (disc)
 * Callee   : `sub_12170`, at 0x00012170 (disc)
 * Callee   : `sub_13F10`, at 0x00013F10 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089312C, 0x00893130, 0x00893134 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_179C00.cpp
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
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

typedef struct {
    Vec *points;
    unsigned int count;
    char pad8[8];
} Path;

typedef struct {
    int count;
} PathCount;

typedef struct {
    char pad0[0x14];
    void *entry;
    char pad18[0x5A8];
    Vec points[9];
    char pad650[0x420];
    unsigned int flags;
} Object;

extern PathCount g_10723AC4;
extern Path *g_10723AC8;

extern "C" float sub_11B00(Path *, int);
extern "C" Vec sub_12170(Path *, float);
extern "C" float sub_13F10(Path *, Vec *, unsigned char, int);
extern "C" void sub_13960(void *);

static inline Path *path_at(int i)
{
    return i >= 0 && i < g_10723AC4.count ? &g_10723AC8[i] : 0;
}

extern "C" void sub_179C00(Object *self, int index, float along)
{
    Path *path = path_at(index);
    if (path) {
        float length = sub_11B00(path, 0);
        int i;
        self->points[0] = sub_12170(path, along);
        for (i = 1; i < 9; ++i) {
            float d = sub_13F10(path, &self->points[i], 0, 0);
            if (d > 0.0f && d < length)
                self->points[i] = sub_12170(path, d);
        }
        self->flags |= 0x10;
        sub_13960(self->entry);
    }
}
