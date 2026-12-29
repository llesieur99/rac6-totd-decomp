/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1ED20`
 * Address  : 0x0001ED20
 * Extent   : 0x0001ED20 .. 0x0001EED8 (440 bytes, 110 instructions)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Callee   : `sub_10630`, at 0x00010630 (disc)
 * Callee   : `sub_16188`, at 0x00016188 (disc)
 * Callee   : `sub_115D0`, at 0x000115D0 (disc)
 * Callee   : `sub_11A70`, at 0x00011A70 (disc)
 * Global   : `g_106752F0`, at 0x106752F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888350 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1ED20.cpp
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

struct sub_1ED20_handle {
    unsigned long long v;
};

struct sub_1ED20_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_1ED20_node {
    unsigned long long handle;
    char pad_8[4];
    float f_c;
    int f_10;
    unsigned char f_14;
    unsigned char f_15;
};

struct sub_1ED20_model {
    char pad_0[0x48];
    unsigned int f_48;
    unsigned int f_4c;
};

struct sub_1ED20_entry {
    char pad_0[0x30];
    struct sub_1ED20_vec4 pos;
    void *unit;
    char pad_44[4];
    struct sub_1ED20_handle handle;
    unsigned short f_50;
    char pad_52[2];
    struct sub_1ED20_model *model;
    char pad_58[0x28];
    unsigned int f_80;
    unsigned int f_84;
    unsigned int f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float scale;
};

struct sub_1ED20_unit {
    char pad_0[0x388];
    char *f_388;
};

struct sub_1ED20_obj {
    char pad_0[0x10];
    struct sub_1ED20_unit *unit;
};

extern char g_106752F0[];

extern "C" struct sub_1ED20_entry *sub_11B70(int, int, struct sub_1ED20_vec4 *,
                                         void *, float);
extern "C" void sub_10770(unsigned int, unsigned int, unsigned int);
extern "C" void sub_12980(unsigned int, unsigned int, unsigned int, unsigned int,
                      struct sub_1ED20_entry *, void *, float, unsigned int);
extern "C" void sub_10630(struct sub_1ED20_entry *, int);
extern "C" void sub_16188(void *);
extern "C" unsigned char sub_115D0(char *, struct sub_1ED20_handle *);
extern "C" struct sub_1ED20_node *sub_11A70(char *);

static inline struct sub_1ED20_vec4 sub_1ED20_zero(void)
{
    struct sub_1ED20_vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 0.0f;
    return v;
}

extern "C" struct sub_1ED20_handle sub_1ED20(struct sub_1ED20_obj *p0)
{
    struct sub_1ED20_handle l0;
    struct sub_1ED20_vec4 pos = sub_1ED20_zero();
    struct sub_1ED20_entry *e = sub_11B70(0xC4, 0x6BB, &pos, g_106752F0, 1.0f);
    char *r0;
    char *q0;

    if (e->f_50 != 0xFFFF) {
        struct sub_1ED20_model *m;
        sub_10770(e->f_80, e->f_84, e->f_88);
        m = e->model;
        sub_12980(e->f_80, m->f_48, e->f_88, m->f_4c, e, &e->pos, e->scale,
                  e->f_98);
    }
    sub_10630(e, 0);
    sub_16188(e->unit);

    r0 = p0->unit->f_388;
    q0 = r0 + 0x2C;
    if (r0 != 0) {
        l0 = e->handle;
        if (!sub_115D0(q0, &l0)) {
            struct sub_1ED20_node *node = sub_11A70(q0);
            if (node != 0) {
                node->handle = l0.v;
                node->f_10 = 0;
                node->f_14 = 2;
                node->f_15 = 0;
                node->f_c = 0.0f;
            }
        }
    }
    return e->handle;
}
