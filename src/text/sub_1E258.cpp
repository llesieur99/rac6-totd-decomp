/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1E258`
 * Address  : 0x0001E258
 * Extent   : 0x0001E258 .. 0x0001E3C0 (360 bytes, 90 instructions)
 * Callee   : `sub_178E0`, at 0x000178E0 (disc)
 * Callee   : `sub_11E00`, at 0x00011E00 (disc)
 * Callee   : `sub_115D0`, at 0x000115D0 (disc)
 * Callee   : `sub_11A70`, at 0x00011A70 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008882F4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1E258.cpp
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

struct sub_1E258_global {
    char pad_0[0xB4];
    float f_b4;
};

struct sub_1E258_node {
    unsigned long long handle;
    char pad_8[4];
    float f_c;
    int f_10;
    unsigned char f_14;
    unsigned char f_15;
};

struct sub_1E258_moby {
    char pad_0[0x48];
    unsigned long long handle;
    char pad_50[0x80];
    float scale;
};

struct sub_1E258_owner {
    char pad_0[0x14];
    struct sub_1E258_moby *moby;
};

struct sub_1E258_vtable {
    char pad_0[0x24];
    char *(*f_24)(void *, int);
};

struct sub_1E258_unit {
    const struct sub_1E258_vtable *vtable;
};

struct sub_1E258_timer {
    unsigned int state;
    float time;
    unsigned char active;
};

struct sub_1E258_obj {
    char pad_0[0x10];
    struct sub_1E258_unit *unit;
    struct sub_1E258_timer timer;
    struct sub_1E258_owner *owner;
};

extern struct sub_1E258_global g_10731D00[];

extern "C" void sub_178E0(struct sub_1E258_obj *);
extern "C" void sub_11E00(struct sub_1E258_moby *, int);
extern "C" unsigned char sub_115D0(char *, unsigned long long *);
extern "C" struct sub_1E258_node *sub_11A70(char *);

extern "C" void sub_1E258(struct sub_1E258_obj *p0)
{
    unsigned long long l0;
    struct sub_1E258_unit *u;
    char *r0;
    char *q0;

    sub_178E0(p0);
    sub_11E00(p0->owner->moby, 0);
    p0->owner->moby->scale = 0.001f;

    u = p0->unit;
    r0 = u->vtable->f_24(u, 0x422);
    q0 = r0 + 0x2C;
    if (r0 != 0) {
        l0 = p0->owner->moby->handle;
        if (!sub_115D0(q0, &l0)) {
            struct sub_1E258_node *node = sub_11A70(q0);
            if (node != 0) {
                node->handle = l0;
                node->f_10 = 0;
                node->f_14 = 2;
                node->f_15 = 0;
                node->f_c = 0.0f;
            }
        }
    }
    {
        char *q1 = (char *)p0 + 0x14;
        *(unsigned int *)q1 = 0;
        *(unsigned char *)(q1 + 0x8) = 1;
        *(float *)(q1 + 0x4) = g_10731D00->f_b4;
    }
}
