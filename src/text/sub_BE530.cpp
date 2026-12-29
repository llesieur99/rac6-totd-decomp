/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and eight branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_BE530`
 * Address  : 0x000BE530
 * Extent   : 0x000BE530 .. 0x000BE7E8 (696 bytes, 174 instructions)
 * Callee   : `sub_11C50`, at 0x00011C50 (disc)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_12820`, at 0x00012820 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_13D60`, at 0x00013D60 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890148, 0x00890168, 0x0089016C, 0x00890170 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_BE530.cpp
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

#include "parts.h"

struct vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct matrix {
    struct vec4 row[4];
} __attribute__((aligned(16)));

struct moby {
    char pad_0[0x54];
    struct Model *f_54;
    char pad_58[0x40];
    struct matrix *f_98;
    char pad_9c[0x34];
    float f_d0;
};

struct owner {
    char pad_0[0x14];
    struct moby *f_14;
};

struct globals {
    char pad_0[0x86FB];
    unsigned char f_86fb;
    char pad_86fc[0xC];
    unsigned int f_8708;
};

extern struct globals g_101EFB20[];

extern "C" unsigned int sub_11C50(int);
extern "C" void sub_14250(struct moby *);
extern "C" void sub_12820(struct matrix *, struct matrix *);
extern "C" void sub_13F70(struct matrix *, struct matrix *, struct matrix *);
extern "C" void sub_13D60(struct matrix *, struct moby *, struct Part *,
                      struct Table *, int, unsigned int);

extern "C" void sub_BE530(struct owner *p0, int p1)
{
    unsigned int frame, limit;
    unsigned char mode;
    float scale;
    struct moby *m;
    struct Part *part;
    struct Table *table;
    struct matrix *src;
    struct matrix world, inv, local;
    float s;

    frame = g_101EFB20->f_8708;
    limit = sub_11C50(3);
    mode = g_101EFB20->f_86fb;
    if (frame < limit || mode == 0 || p1 < 0) {
        return;
    }
    scale = mode == 2 ? 0.5f : 2.5f;

    m = p0->f_14;
    table = m->f_54->table;
    part = GET_PART(table, p1);
    sub_14250(m);
    /* Both lookups use the index unconditionally, even after a miss. */
    src = &m->f_98[part->index];
    s = m->f_d0;
    {
        struct matrix t = *src;

        m = p0->f_14;
        table = m->f_54->table;
        part = GET_PART(table, p1);

        t.row[3].x *= s;
        t.row[3].y *= s;
        t.row[3].z *= s;
        t.row[0].x *= scale;
        t.row[0].y *= scale;
        t.row[0].z *= scale;
        t.row[1].x *= scale;
        t.row[1].y *= scale;
        t.row[1].z *= scale;
        t.row[2].x *= scale;
        t.row[2].y *= scale;
        t.row[2].z *= scale;
        world = t;
        world.row[0].w = world.row[1].w = world.row[2].w = 0.0f;
        world.row[3].w = 1.0f;
    }
    s = 1.0f / m->f_d0;
    world.row[3].x *= s;
    world.row[3].y *= s;
    world.row[3].z *= s;
    sub_14250(m);
    {
        struct matrix *d = &m->f_98[part->index];
        d->row[0].w = 0.0f;
        d->row[1].w = 0.0f;
        d->row[2].w = 0.0f;
        d->row[3].w = 1.0f;
    }
    sub_12820(&inv, &m->f_98[part->index]);
    sub_13F70(&local, &inv, &world);
    local.row[0].w = 0.0f;
    local.row[1].w = 0.0f;
    local.row[2].w = 0.0f;
    local.row[3].w = 1.0f;
    sub_13D60(&local, m, part, table, 1, -1);
}
