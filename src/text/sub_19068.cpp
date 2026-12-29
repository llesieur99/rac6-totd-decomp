/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and eight branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_19068`
 * Address  : 0x00019068
 * Extent   : 0x00019068 .. 0x00019208 (416 bytes, 104 instructions)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00888138 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_19068.cpp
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

struct Vec3 {
    float x, y, z;
};
struct Entry {
    char pad_0[0x30];
    struct Vec3 pos;
    char pad_3c[0x90 - 0x3c];
};
struct Ref {
    char pad_0[0x30];
    struct Vec3 pos;
};
struct Path {
    char pad_0[4];
    unsigned short *f_4;
    char pad_8[2];
    unsigned short count;
};
struct Object {
    char pad_0[4];
    struct Ref *f_4;
    char pad_8[0x1c];
    struct Path *f_24;
};

extern struct Entry *g_10723AC0;

static inline struct Entry *lookup(int idx)
{
    return (idx != -1) ? &g_10723AC0[idx] : 0;
}

static inline double distance(float rx, float ry, float rz, const struct Vec3 *e)
{
    float dx = rx - e->x;
    float dy = ry - e->y;
    float dz = rz - e->z;
    return __builtin_sqrt((double)(dx * dx + dy * dy + dz * dz));
}

extern "C" void sub_19068(struct Object *p0, struct Path *path)
{
    if (path != 0) {
        unsigned int n;
        unsigned char i, j;

        p0->f_24 = path;
        n = path->count;
        for (i = 0; i < n - 1; i++) {
            for (j = 1; j < n; j++) {
                unsigned short *arr = p0->f_24->f_4;
                int a = arr[j];
                struct Entry *ea = lookup(a);
                unsigned short b = arr[j - 1];
                const struct Vec3 *rp = &p0->f_4->pos;
                float rx = rp->x;
                float ry = rp->y;
                float rz = rp->z;
                double da = distance(rx, ry, rz, &ea->pos);
                struct Entry *eb = lookup(b);
                double db = distance(rx, ry, rz, &eb->pos);
                if (da < db) {
                    arr[j] = b;
                    p0->f_24->f_4[j - 1] = a;
                }
            }
        }
    }
}
