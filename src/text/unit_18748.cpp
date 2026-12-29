/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one file.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18748`
 * Address  : 0x00018748
 * Extent   : 0x00018748 .. 0x00018848 (256 bytes, 64 instructions)
 * Symbol   : `sub_18848`
 * Address  : 0x00018848
 * Extent   : 0x00018848 .. 0x000189A0 (344 bytes, 86 instructions)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008880DC, 0x008880E0, 0x008880E8, 0x008880EC, 0x008880F0,
 *            0x008880F4, 0x008880F8, 0x008880FC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only unit_18748.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_18748_time {
    char pad_0[0xB4];
    float f_b4;
};

struct sub_18748_rng {
    unsigned int f_0;
};

struct sub_18748_state {
    int f_0;
    float f_4;
    unsigned char f_8;
};

struct sub_18748_self {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    char *f_10;
    struct sub_18748_state f_14;
    float f_20;
};

extern struct sub_18748_time g_10731D00[];
extern char g_10731DA0[];
extern struct sub_18748_rng g_106755B0[];

extern "C" int sub_14A48(char *, int);
extern "C" unsigned char sub_14000(char *, float *, float);
extern "C" unsigned char sub_11330(unsigned int);
extern "C" void sub_11230(char *, char *, float, float, float);

extern "C" void sub_18748(struct sub_18748_self *p0)
{
    struct sub_18748_state *q = &p0->f_14;
    switch (q->f_0) {
    case 0:
        if (sub_14A48(p0->f_10, 65) != -1) {
            if (sub_14000(g_10731DA0, &p0->f_20, 1.0f) != 0) {
                q->f_0 = 1;
                q->f_8 = 1;
                q->f_4 = g_10731D00->f_b4;
            }
        }
        break;
    case 1:
        if (sub_11330(p0->f_4) != 0) {
            q->f_8 = 1;
            q->f_0 = 0;
            q->f_4 = g_10731D00->f_b4;
        }
        break;
    }
}

extern "C" void sub_18848(struct sub_18748_self *p0)
{
    sub_18748(p0);
    struct sub_18748_state *q = &p0->f_14;
    switch (q->f_0) {
    case 0: {
        unsigned char dirty = q->f_8;
        q->f_8 = 0;
        if (dirty != 0) {
            unsigned int seed = g_106755B0->f_0;
            unsigned int next = seed * 0x343FDu + 0x269EC3u;
            g_106755B0->f_0 = next >> 1;
            p0->f_20 = ((float)(next >> 8)) * (1.0f / 16777216.0f) * 3.0f + 3.0f;
            char *v0 = p0->f_10;
            int r0 = sub_14A48(v0, 64);
            if (r0 != -1) {
                char *v1 = *(char *const *)(v0 + 0x14);
                char *v2 = *(char *const *)(v1 + 0x54);
                sub_11230(v1,
                          (char *)((r0 << 5) + *(const unsigned int *)(v2 + 0x40)),
                          0.0f,
                          1.0f,
                          0.25f);
            }
        }
        break;
    }
    case 1: {
        unsigned char dirty = q->f_8;
        q->f_8 = 0;
        if (dirty != 0) {
            char *v0 = p0->f_10;
            int r0 = sub_14A48(v0, 65);
            if (r0 != -1) {
                char *v1 = *(char *const *)(v0 + 0x14);
                char *v2 = *(char *const *)(v1 + 0x54);
                sub_11230(v1,
                          (char *)((r0 << 5) + *(const unsigned int *)(v2 + 0x40)),
                          0.0f,
                          1.0f,
                          0.25f);
            }
        }
        break;
    }
    }
}
