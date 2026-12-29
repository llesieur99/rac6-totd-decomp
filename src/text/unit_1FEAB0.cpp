/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_1FEAB0`: a routine of one call and four branches.
 * * `sub_1FEB78`: a routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1FEAB0`
 * Address  : 0x001FEAB0
 * Extent   : 0x001FEAB0 .. 0x001FEB78 (200 bytes, 50 instructions)
 * Symbol   : `sub_1FEB78`
 * Address  : 0x001FEB78
 * Extent   : 0x001FEB78 .. 0x001FEBC4 (76 bytes, 19 instructions)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_3DDD8`, at 0x0003DDD8 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00895DAC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_1FEAB0.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_1FEAB0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_1FEAB0_table {
    struct sub_1FEAB0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_1FEAB0_s0;

struct sub_1FEAB0_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};

extern struct sub_1FEAB0_table g_1064FC80[];

extern "C" unsigned char sub_13C10(void *, int);

static inline char *sub_1FEAB0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_1FEAB0_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" unsigned int sub_1FEAB0(unsigned int p0)
{
    struct sub_1FEAB0_s0 *v0 = (struct sub_1FEAB0_s0 *)(sub_1FEAB0_find(p0));
    if (v0 != 0 && v0->f_40 != 0) {
        unsigned char r0 = sub_13C10((void *)v0->f_40, 0x3BF);
        if (r0 != 0) {
            return v0->f_40;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

struct sub_1FEB78_s0;

struct sub_1FEB78_s0 {
    char pad_0[0x74];
    unsigned int f_74;
    char pad_78[0xc];
    unsigned int f_84;
};

extern "C" void sub_3DDD8(void *);

extern "C" void sub_1FEB78(struct sub_1FEB78_s0 *p0, int p1)
{
    p0->f_74 = (p0->f_74 + p1);
    char *r0 = ((char *)sub_1FEAB0(p0->f_84));
    if (r0 != 0) {
        sub_3DDD8(r0);
    }
}
