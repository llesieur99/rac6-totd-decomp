/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_161FD8`: a leaf routine and one branch.
 * * `sub_162000`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_161FD8`
 * Address  : 0x00161FD8
 * Extent   : 0x00161FD8 .. 0x00162000 (40 bytes, 10 instructions)
 * Symbol   : `sub_162000`
 * Address  : 0x00162000 (disc)
 * Extent   : 0x00162000 .. 0x00162098 (152 bytes, 38 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892B10 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_161FD8.cpp
 *
 * The source of `sub_162000` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern "C" void *sub_161FD8(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 1397)
        return *(void *const *)entry;
    return 0;
}

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    unsigned int index;
    float start;
    unsigned char fresh;
} Phase;

struct Config {
    Vec4 f_0;
    unsigned int f_10;
    unsigned int f_14;
    int f_18;
};

struct Clock {
    char pad_0[0xb4];
    float now;
};

struct Action {
    char pad_0[0x14];
    Phase phase;
    Vec4 f_20;
    unsigned int f_30;
    unsigned int f_34;
    int f_38;
};

extern struct Clock g_10731D00[];

static inline void change(Phase *p, unsigned int index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00->now;
}

extern "C" void sub_162000(struct Action *p0)
{
    struct Config *r0 = ((struct Config *)sub_161FD8((const char *)p0));
    Phase *q = &p0->phase;
    p0->f_30 = r0->f_10;
    p0->f_34 = r0->f_14;
    p0->f_20 = r0->f_0;
    p0->f_38 = r0->f_18;
    bool none = !p0->f_38;
    change(q, none);
}
