/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_BE298`
 * Address  : 0x000BE298
 * Extent   : 0x000BE298 .. 0x000BE418 (384 bytes, 96 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890144, 0x00890148, 0x00890150, 0x00890154, 0x00890158,
 *            0x0089015C (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_BE298.cpp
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

typedef struct __attribute__((aligned(16))) { float x, y, z; } Vec3;
typedef struct __attribute__((aligned(16))) { float x, y, z, w; } Vec4;
typedef struct { float x, y, z, w; } Point;
struct Group {
    Point *points;
    unsigned count;
    char pad[8];
};
struct Entry { char data[144]; };
struct Owner { char pad[48]; Vec4 pos; };
struct Object { char pad[20]; struct Owner *owner; };
struct Input { int entry, point, group; float value; };
struct Output {
    int type;
    union {
        void *ptr;
        struct { float x, y, z; } pos;
    } data;
    float value;
};

struct GroupCount { int count; };

extern struct Entry *g_10723AC0;
extern struct GroupCount g_10723AC4;
extern struct Group *g_10723AC8;
extern Point *g_10723AD4;

extern "C" void sub_BE298(struct Object *p, struct Output *out, struct Input *in)
{
    if (in->point != -1) {
        Point *point = &g_10723AD4[in->point];
        out->type = 1;
        out->data.ptr = point;
    } else if (in->group != -1) {
        int i = in->group;
        struct Group *g = i >= 0 && i < g_10723AC4.count ? &g_10723AC8[i] : 0;
        out->data.ptr = g;
        out->type = 2;
        Vec3 sum = { 0, 0, 0 };
        unsigned j;
        for (j = 0; j < g->count; ++j) {
            Point *v = &g->points[j];
            sum.x += v->x;
            sum.y += v->y;
            sum.z += v->z;
        }
        float scale = 1.0f / g->count;
        g->points[0].w = scale * sum.x;
        g->points[1].w = scale * sum.y;
        g->points[2].w = scale * sum.z;
    } else if (in->entry != -1) {
        struct Entry *entry = &g_10723AC0[in->entry];
        out->type = 0;
        out->data.ptr = entry;
    } else {
        Vec4 pos = p->owner->pos;
        float r = in->value;
        out->type = 3;
        out->data.pos.x = pos.x;
        out->data.pos.y = pos.y;
        out->data.pos.z = pos.z;
        out->value = r;
    }
}
