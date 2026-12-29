/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_2093A8`: a routine of one call.
 * * `sub_209758`: a routine of three calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_2093A8`
 * Address  : 0x002093A8
 * Extent   : 0x002093A8 .. 0x00209448 (160 bytes, 40 instructions)
 * Symbol   : `sub_209758`
 * Address  : 0x00209758
 * Extent   : 0x00209758 .. 0x00209868 (272 bytes, 68 instructions)
 * Callee   : `sub_12CB0`, at 0x00012CB0 (disc)
 * Callee   : `sub_2419F0`, at 0x002419F0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008962D0, 0x008962D4, 0x008962D8, 0x008962DC, 0x008962E0,
 *            0x008962E4, 0x008962E8, 0x0089632C, 0x00896330,
 *            0x00896334 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_2093A8.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_2093A8_s0;

struct sub_2093A8_s1;

struct sub_2093A8_s2;

struct sub_2093A8_s3;

struct sub_2093A8_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};

struct sub_2093A8_s1 {
    char pad_0[0xB4];
    float f_b4;
};

struct sub_2093A8_s2 {
    char pad_0[0x34];
    char *f_34;
};

struct sub_2093A8_s3 {
    struct sub_2093A8_s2 *f_0;
    char pad_4[0x48];
    float f_4c;
    float f_50;
    char pad_54[0x6];
    unsigned char f_5a;
    char pad_5b[0x11];
    unsigned char f_6c;
};

extern struct sub_2093A8_s1 g_10731D00[];

extern "C" void sub_2093A8(struct sub_2093A8_s3 *p0)
{
    struct sub_2093A8_s0 *q0 = (struct sub_2093A8_s0 *)((char *)p0 + 0x14);
    p0->f_6c = (p0->f_6c + 0x1);
    q0->f_0 = 1;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
    p0->f_5a = 0;
    char *v1 = ((struct sub_2093A8_s2 *)p0->f_0)->f_34;
    ((void (*)(void *, float, float, float, float))v1)(p0,
     -35.0f,
     1.3f,
     2.0f,
     1.0f);
    p0->f_4c = 38.0f;
    p0->f_50 = 54.0f;
}

struct sub_209758_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_209758_table {
    struct sub_209758_item *f_0;
    char pad_4[0xc];
    unsigned int f_10;
};

struct sub_209758_s0;

struct sub_209758_s1;

struct sub_209758_s2;

struct sub_209758_s3;

struct sub_209758_s4;

struct sub_209758_s0 {
    unsigned int f_0;
    float f_4;
};

struct sub_209758_s1 {
    char pad_0[0xb4];
    float f_b4;
};

struct sub_209758_s2 {
    char pad_0[0x40];
    unsigned int f_40;
};

struct sub_209758_s3 {
    char pad_0[0x21b0];
    unsigned int f_21b0;
};

struct sub_209758_s4 {
    char pad_0[0x64];
    struct sub_209758_s3 *f_64;
    char pad_68[0x4];
    unsigned char f_6c;
};

extern struct sub_209758_table g_1064FC80[];

extern "C" void sub_12CB0(unsigned int);

extern "C" void sub_2419F0(void *);

static inline char *sub_209758_find(unsigned int h)
{
    unsigned int i = h & 0xffff;
    struct sub_209758_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_209758(struct sub_209758_s4 *p0)
{
    if (p0->f_6c == 1) {
        struct sub_209758_s0 *q0 = (struct sub_209758_s0 *)((char *)p0 + 0x14);
        switch (q0->f_0) {
        case 1:
            if ((((struct sub_209758_s1 *)g_10731D00)->f_b4 - q0->f_4) > 0.4f) {
                struct sub_209758_s3 *v0 = p0->f_64;
                struct sub_209758_s2 *v1 = (struct sub_209758_s2 *)(sub_209758_find(v0->f_21b0));
                if (v1 != 0) {
                    sub_12CB0(v1->f_40);
                }
            }
            break;
        case 2:
            if ((((struct sub_209758_s1 *)g_10731D00)->f_b4 - q0->f_4) > 0.33f) {
                sub_2093A8((struct sub_2093A8_s3 *)p0);
            }
            break;
        }
    }
    sub_2419F0(p0);
}
